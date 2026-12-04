"""Print the reviewed site documentation bundle as a phone-size PDF."""

import argparse
import base64
import html
import json
import mimetypes
import posixpath
import re
import subprocess
from collections import defaultdict
from pathlib import Path
from tempfile import TemporaryDirectory
from urllib.parse import quote, unquote, urlsplit

from markdown_it import MarkdownIt
from playwright.sync_api import sync_playwright
from pypdf import PdfReader


REPO = Path(__file__).resolve().parents[2]
URL = "https://github.com/Ding-Ding-Projects/BambuStudio"
TITLE = "Bambu Studio documentation"
WIDTH, HEIGHT = 288, 512  # PDF points, corresponding to 384 × 683 CSS pixels.

STYLE = """
@page { size: 4in 7.111111in; margin: 0.23in 0.25in 0.29in; }
* { box-sizing: border-box; }
body { margin: 0; font: 13px/1.46 "Segoe UI", "Microsoft JhengHei", sans-serif;
       color: #142624; overflow-wrap: anywhere; }
h1, h2, h3, h4, h5, h6 { line-height: 1.2; break-after: avoid; }
h1 { margin: 0 0 10px; font-size: 26px; }
h2 { font-size: 20px; }
a { color: #005f58; text-decoration: underline; }
p, li { orphans: 2; widows: 2; }
nav ul { list-style: none; padding: 0; }
nav li { margin: 0 0 2px; break-inside: avoid; }
nav li a { display: block; padding: 5px 6px; background: #eff6f3; }
article { break-before: page; }
.meta { font-size: 11px; color: #3e5552; }
pre { white-space: pre-wrap; padding: 8px; background: #eff6f3; }
code { font-size: 0.92em; }
table { width: 100%; border-collapse: collapse; table-layout: fixed; }
td, th { padding: 3px; border: 1px solid #b6c9c5; vertical-align: top; }
th { background: #eff6f3; }
blockquote { margin-inline: 0; padding-inline-start: 9px; border-left: 2px solid #81aaa2; }
img { max-width: 100%; max-height: 4.5in; object-fit: contain; }
"""


def git_sha(root):
    return subprocess.check_output(
        ["git", "-C", str(root), "rev-parse", "HEAD"], text=True
    ).strip()


def read_bundle(scratch, wiki):
    output = scratch / "docs.data.js"
    subprocess.run(
        ["node", str(REPO / "ui-md3/scripts/build-docs-data.mjs"), str(output), str(wiki)],
        check=True,
    )
    bundle = json.loads(output.read_text(encoding="utf-8").split("window.BAMBU_DOCS = ", 1)[1].strip().removesuffix(";"))
    expected = {item.name for item in wiki.glob("*.md")}
    bundled = {posixpath.basename(item["path"]) for item in bundle["articles"] if item["area"] == "wiki"}
    if not expected or expected != bundled or not bundle["articleCount"]:
        raise ValueError("Documentation bundle must contain the article inventory and every wiki page.")
    return bundle


def source_path(article, language):
    if language == "yue":
        return article["path"].removesuffix(".md") + ".yue_HK.md"
    return article["path"]


def wiki_shorthand(text, wiki_pages):
    """Resolve Gollum shorthand in inline Markdown without touching code spans."""
    return re.sub(
        r"(`+[^`]+`+)|\[\[([^\]\n]+)\]\]",
        lambda match: match[0] if match[1] else wiki_link(match[2], wiki_pages),
        text,
    )


def wiki_link(content, wiki_pages):
    label, separator, target = content.rpartition("|")
    target = target.strip()
    name, fragment, heading = target.partition("#")
    key = name.replace(" ", "-").casefold()
    if key not in wiki_pages:
        return f"[[{content}]]"
    link = quote(posixpath.basename(wiki_pages[key]))
    if fragment:
        link += "#" + quote(heading)
    return f"[{label.strip() if separator else target}]({link})"


def heading_slug(text):
    return re.sub(r"[^\w -]", "", text.lower()).replace(" ", "-")


def resolve_target(href, entry, paths, wiki_pages, source):
    link = urlsplit(href)
    location = unquote(link.path)
    if link.scheme:
        if href.startswith(URL + "/wiki/"):
            target = wiki_pages.get(location.rsplit("/", 1)[-1].casefold())
        else:
            github_path = re.match(r"/Ding-Ding-Projects/BambuStudio/blob/[^/]+/(.+)", location)
            target = github_path[1] if link.netloc == "github.com" and github_path else None
    elif not location:
        target = entry["path"]
    else:
        target = posixpath.normpath(posixpath.join(posixpath.dirname(entry["path"]), location))
        if entry["area"] == "wiki" and target not in paths:
            target = wiki_pages.get(posixpath.basename(target).removesuffix(".md").casefold(), target)
    if target in paths:
        destination = paths[target]
        anchor = destination["anchors"].get(unquote(link.fragment))
        if not link.fragment or anchor:
            return "#" + (anchor or destination["id"])
    if link.scheme or link.netloc:
        return href
    if entry["area"] == "wiki":
        page = posixpath.basename(target or entry["path"]).removesuffix(".md")
        fallback = f"{URL}/wiki/{quote(page)}"
    else:
        fallback = f"{URL}/blob/{source}/{quote(target or entry['path'])}"
    return fallback + ("#" + link.fragment if link.fragment else "")


def prepare_entries(bundle, markdown):
    wiki_pages = {
        posixpath.basename(item["path"]).removesuffix(".md").casefold(): item["path"]
        for item in bundle["articles"] if item["area"] == "wiki"
    }
    entries = []
    for article in bundle["articles"]:
        for language in ("en", "yue"):
            if not article[language]:
                continue
            content = re.sub(r"<summary>([^\n]+)</summary>", r"**\1**", article[language])
            content = re.sub(r"</?details>", "", content)
            tokens = markdown.parse(content)
            if article["area"] == "wiki":
                for index, token in enumerate(tokens):
                    if token.type == "inline":
                        tokens[index].children = markdown.parseInline(
                            wiki_shorthand(token.content, wiki_pages)
                        )[0].children
            entry = {
                "id": article["id"] + ("-yue" if language == "yue" else ""),
                "path": source_path(article, language),
                "area": article["area"],
                "title": article["titleYue"] if language == "yue" else article["title"],
                "language": language,
                "tokens": tokens,
                "anchors": {},
            }
            used_slugs = defaultdict(int)
            for index, token in enumerate(tokens):
                if token.type == "heading_open":
                    slug = heading_slug(tokens[index + 1].content)
                    offset = used_slugs[slug]
                    used_slugs[slug] += 1
                    slug += f"-{offset}" if offset else ""
                    anchor = f"{entry['id']}--{slug}"
                    entry["anchors"][slug] = anchor
                    token.attrSet("id", anchor)
                    token.tag = "h" + str(min(6, int(token.tag[1]) + 1))
                    tokens[index + 2].tag = token.tag
            entries.append(entry)
    if len({entry["id"] for entry in entries}) != len(entries):
        raise ValueError("Documentation entries contain duplicate PDF destinations.")
    return entries, wiki_pages


def render_image(child, entry, wiki, paths, wiki_pages, source):
    href = child.attrGet("src")
    link = urlsplit(href)
    target = resolve_target(href, entry, paths, wiki_pages, source)
    caption = html.escape(child.content or "Open image", quote=True)
    escaped_url = html.escape(target, quote=True)
    if link.scheme or link.netloc:
        return f'<a href="{escaped_url}">{caption}</a>'
    directory = wiki if entry["area"] == "wiki" else REPO
    parent = directory if entry["area"] == "wiki" else (REPO / entry["path"]).parent
    asset = (parent / unquote(link.path)).resolve()
    content_type = mimetypes.guess_type(asset)[0]
    if (asset.is_relative_to(directory.resolve()) and asset.is_file()
            and content_type in {"image/png", "image/jpeg", "image/gif", "image/webp"}):
        encoded = base64.b64encode(asset.read_bytes()).decode("ascii")
        return f'<a href="{escaped_url}"><img src="data:{content_type};base64,{encoded}" alt="{caption}"></a>'
    return f'<a href="{escaped_url}">{caption}</a>'


def render_html(bundle, source, wiki_sha, wiki):
    markdown = MarkdownIt().enable("table")
    entries, wiki_pages = prepare_entries(bundle, markdown)
    paths = {entry["path"]: entry for entry in entries}
    groups = defaultdict(list)
    sections = []
    for entry in entries:
        entry_id = entry["id"]
        title = html.escape(entry["title"] or entry["path"])
        language = "zh-HK" if entry["language"] == "yue" else "en"
        contents_label, back_label = ("目錄", "返回目錄") if language == "zh-HK" else (
            "Table of contents", "Back to contents"
        )
        groups[entry["area"]].append(f'<li><a href="#{entry_id}" lang="{language}">{title}</a></li>')
        for token in entry["tokens"]:
            for child in token.children or []:
                if child.type == "link_open":
                    child.attrSet("href", resolve_target(child.attrGet("href"), entry, paths, wiki_pages, source))
                if child.type == "image":
                    child.content = render_image(child, entry, wiki, paths, wiki_pages, source)
                    child.type = "html_inline"
        body = markdown.renderer.render(entry["tokens"], markdown.options, {})
        sections.append(
            f'<article lang="{language}"><h1 id="{entry_id}">{title}</h1>'
            f'<p class="meta"><a href="#contents">{contents_label}</a></p>{body}'
            f'<p class="meta"><a href="#contents">{back_label}</a></p></article>'
        )
    contents = "".join(
        f"<h2>{html.escape(area.replace('-', ' ').title())}</h2><ul>{''.join(items)}</ul>"
        for area, items in groups.items()
    )
    edition = (
        f'<!doctype html><html lang="en"><meta charset="utf-8"><title>{TITLE}</title>'
        f'<style>{STYLE}</style><body><h1 id="contents">{TITLE}</h1>'
        f'<p>{bundle["articleCount"]} documentation articles, with Cantonese editions where available, '
        f'and {bundle["wikiCount"]} wiki pages.</p>'
        f'<p class="meta">Documentation revision {source}<br>Wiki revision {wiki_sha}</p>'
        f'<nav aria-label="Table of contents"><h2>Table of contents</h2>{contents}</nav>'
        + "".join(sections) + "</body></html>"
    )
    return edition, len(entries)


def verify_pdf(output, entry_count):
    pdf = PdfReader(output)
    if any(
        abs(float(page.mediabox.width) - WIDTH) > 1
        or abs(float(page.mediabox.height) - HEIGHT) > 1
        for page in pdf.pages
    ):
        raise ValueError("PDF does not use phone-size pages throughout.")
    page_numbers = {page.indirect_reference.idnum: number for number, page in enumerate(pdf.pages)}
    links = []
    backlinks = set()
    for number, page in enumerate(pdf.pages):
        for annotation in page.get("/Annots", []):
            link = annotation.get_object()
            action = link.get("/A") or {}
            destination = link.get("/Dest") or action.get("/D")
            if destination is None:
                continue
            if isinstance(destination, str):
                target = pdf.get_destination_page_number(pdf.named_destinations[destination])
            else:
                target = page_numbers[destination[0].idnum]
            if target == 0:
                backlinks.add(number)
            links.append((number, target))
    first_article = min(backlinks, default=0)
    toc_targets = {target for number, target in links if number < first_article}
    if len(toc_targets & backlinks) != entry_count:
        raise ValueError(f"Expected {entry_count} linked contents entries, found {len(toc_targets & backlinks)}.")
    return len(pdf.pages)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wiki", type=Path, required=True, help="Checkout of BambuStudio.wiki")
    parser.add_argument("--output", type=Path, required=True)
    arguments = parser.parse_args()
    output = arguments.output.resolve()
    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(prefix="bambu-phone-pdf-") as directory:
        scratch = Path(directory)
        source = git_sha(REPO)
        wiki_sha = git_sha(arguments.wiki)
        bundle = read_bundle(scratch, arguments.wiki)
        edition, entry_count = render_html(bundle, source, wiki_sha, arguments.wiki)
        document = scratch / "documentation.html"
        document.write_text(edition, encoding="utf-8")
        candidate = scratch / "documentation.pdf"
        with sync_playwright() as playwright:
            browser = playwright.chromium.launch(channel="msedge", headless=True)
            page = browser.new_page(offline=True)
            page.goto(document.as_uri())
            page.pdf(path=candidate, prefer_css_page_size=True, print_background=True, outline=True, tagged=True,
                     display_header_footer=True, header_template="<span></span>",
                     footer_template='<div style="font-size:9px;text-align:center;width:100%"><span class="pageNumber"></span></div>')
            browser.close()
        page_count = verify_pdf(candidate, entry_count)
        output.write_bytes(candidate.read_bytes())
    print(f"Wrote {output.name}: {page_count} phone-size pages, {entry_count} linked entries. Wiki revision {wiki_sha}.")


if __name__ == "__main__":
    main()
