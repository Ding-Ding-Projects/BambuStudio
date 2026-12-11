#include "WebAppPlan.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <map>
#include <set>
#include <sstream>

namespace Slic3r { namespace GUI { namespace WebAppBuilder {

namespace {

std::string lower(std::string s)
{
    for (char &c : s) c = char(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

bool starts_with(const std::string &s, const std::string &prefix) { return s.compare(0, prefix.size(), prefix) == 0; }

std::string file_name(std::string path)
{
    std::replace(path.begin(), path.end(), '\\', '/');
    while (!path.empty() && path.back() == '/') path.pop_back();
    const std::size_t at = path.find_last_of('/');
    return at == std::string::npos ? path : path.substr(at + 1);
}

const char *engine_id(Engine e) { return e == Engine::Podman ? "podman" : "docker"; }
const char *engine_label(Engine e) { return e == Engine::Podman ? "Podman" : "Docker"; }

// ---------------------------------------------------------------- colour

struct Hsl
{
    double h = 0, s = 0, l = 0;
};

Hsl to_hsl(const std::string &hex)
{
    const auto part = [&](int at) { return std::stoi(hex.substr(std::size_t(at), 2), nullptr, 16) / 255.0; };
    const double r = part(1), g = part(3), b = part(5);
    const double mx = std::max({r, g, b}), mn = std::min({r, g, b}), d = mx - mn;
    Hsl          out;
    out.l = (mx + mn) / 2;
    if (d > 1e-9) {
        out.s = out.l > 0.5 ? d / (2 - mx - mn) : d / (mx + mn);
        if (mx == r)
            out.h = std::fmod((g - b) / d + (g < b ? 6 : 0), 6.0);
        else if (mx == g)
            out.h = (b - r) / d + 2;
        else
            out.h = (r - g) / d + 4;
        out.h *= 60;
    }
    return out;
}

std::string hsl_css(double h, double s, double l)
{
    char buf[64];
    std::snprintf(buf, sizeof buf, "hsl(%d %d%% %d%%)", int(std::lround(std::fmod(h + 360.0, 360.0))), int(std::lround(s * 100)), int(std::lround(l * 100)));
    return buf;
}

std::string hsla_css(double h, double s, double l, double a)
{
    char buf[80];
    std::snprintf(buf, sizeof buf, "hsl(%d %d%% %d%% / %.2f)", int(std::lround(std::fmod(h + 360.0, 360.0))), int(std::lround(s * 100)),
                  int(std::lround(l * 100)), a);
    return buf;
}

std::string link_target(const Project &p, const std::string &link)
{
    for (const Page &page : p.pages)
        if (page.slug == link) return page_file(page);
    return link;
}

bool external_link(const std::string &link)
{
    const std::string l = lower(link);
    return starts_with(l, "https://") || starts_with(l, "http://") || starts_with(l, "mailto:");
}

// Paragraphs split on blank lines; single line breaks stay as <br>.
std::string paragraphs(const std::string &text)
{
    std::ostringstream out;
    std::istringstream lines(text);
    std::string        line, para;
    const auto flush = [&]() {
        if (!para.empty()) out << "      <p>" << para << "</p>\n";
        para.clear();
    };
    while (std::getline(lines, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.find_first_not_of(" \t") == std::string::npos) {
            flush();
            continue;
        }
        para += (para.empty() ? "" : "<br>\n        ") + html_escape(line);
    }
    flush();
    return out.str();
}

std::string block_html(const Project &p, const Block &b, bool &first_heading)
{
    std::ostringstream out;
    switch (b.kind) {
    case BlockKind::Heading: {
        const char *tag = first_heading ? "h1" : "h2";
        first_heading   = false;
        out << "      <" << tag << ">" << html_escape(b.text) << "</" << tag << ">\n";
        break;
    }
    case BlockKind::Text: out << paragraphs(b.text); break;
    case BlockKind::Image:
        out << "      <figure><img src=\"" << html_escape(asset_name(b.image)) << "\" alt=\"" << html_escape(b.text) << "\" loading=\"lazy\">";
        if (!b.text.empty()) out << "<figcaption>" << html_escape(b.text) << "</figcaption>";
        out << "</figure>\n";
        break;
    case BlockKind::Button:
        out << "      <p><a class=\"button\" href=\"" << html_escape(link_target(p, b.link)) << "\"";
        if (external_link(b.link) && !starts_with(lower(b.link), "mailto:")) out << " rel=\"noopener\"";
        out << ">" << html_escape(b.text) << "</a></p>\n";
        break;
    case BlockKind::Divider: out << "      <hr>\n"; break;
    }
    return out.str();
}

std::string script_header(const Project &p)
{
    std::ostringstream s;
    s << "$ErrorActionPreference = 'Stop'\n";
    s << "$engine = '" << engine_id(p.deployment.engine) << "'\n";
    s << "$name = " << ps_quote(container_name(p)) << "\n";
    s << "$port = " << p.deployment.port << "\n";
    s << "function Run-Tool([string[]]$arguments) {\n";
    s << "  $ErrorActionPreference = 'Continue'\n";
    s << "  $log = & $engine @arguments 2>&1 | Out-String\n";
    s << "  $code = $LASTEXITCODE\n";
    s << "  $ErrorActionPreference = 'Stop'\n";
    s << "  if ($code -ne 0) { $tail = ($log -split \"`r?`n\" | Where-Object { $_ } | Select-Object -Last 25) -join \"`n\"; throw \"$engine $($arguments[0]) "
         "$($arguments[1]) stopped with exit code $code.`n$tail\" }\n";
    s << "  return $log\n";
    s << "}\n";
    return s.str();
}

} // namespace

// ---------------------------------------------------------------- names

const char *block_name(BlockKind kind)
{
    switch (kind) {
    case BlockKind::Heading: return "Heading";
    case BlockKind::Text: return "Text";
    case BlockKind::Image: return "Image";
    case BlockKind::Button: return "Button";
    case BlockKind::Divider: return "Divider";
    }
    return "Text";
}

const char *block_id(BlockKind kind)
{
    switch (kind) {
    case BlockKind::Heading: return "heading";
    case BlockKind::Text: return "text";
    case BlockKind::Image: return "image";
    case BlockKind::Button: return "button";
    case BlockKind::Divider: return "divider";
    }
    return "text";
}

bool parse_block(const std::string &id, BlockKind &out)
{
    for (BlockKind k : {BlockKind::Heading, BlockKind::Text, BlockKind::Image, BlockKind::Button, BlockKind::Divider})
        if (id == block_id(k)) {
            out = k;
            return true;
        }
    return false;
}

Project new_project()
{
    Project p;
    p.name = "My site";
    Page home;
    home.title = "Home";
    home.slug  = "index";
    home.blocks.push_back({BlockKind::Heading, "Welcome", "", ""});
    home.blocks.push_back({BlockKind::Text, "Write what this site is for.", "", ""});
    p.pages.push_back(home);
    return p;
}

std::string slugify(const std::string &title)
{
    std::string out;
    bool        dash = false;
    for (unsigned char c : title) {
        if (std::isalnum(c) && c < 128) {
            if (dash && !out.empty()) out += '-';
            out += char(std::tolower(c));
            dash = false;
        } else
            dash = true;
    }
    if (out.size() > 48) out.resize(48);
    while (!out.empty() && out.back() == '-') out.pop_back();
    return out.empty() ? "page" : out;
}

bool valid_slug(const std::string &slug)
{
    if (slug.empty() || slug.size() > 48 || slug.front() == '-' || slug.back() == '-') return false;
    for (unsigned char c : slug)
        if (!(std::islower(c) || std::isdigit(c) || c == '-')) return false;
    return slug.find("--") == std::string::npos;
}

bool valid_colour(const std::string &hex)
{
    if (hex.size() != 7 || hex[0] != '#') return false;
    for (std::size_t i = 1; i < 7; ++i)
        if (!std::isxdigit(static_cast<unsigned char>(hex[i]))) return false;
    return true;
}

std::string container_name(const Project &p)
{
    const std::string chosen = p.deployment.container.empty() ? p.name : p.deployment.container;
    std::string       s      = slugify(chosen);
    return s == "page" && chosen.empty() ? "web-app" : s;
}

std::string unique_slug(const Project &p, const std::string &title)
{
    const std::string base = slugify(title) == "index" ? "home" : slugify(title);
    std::string       slug = base;
    for (int n = 2;; ++n) {
        bool taken = false;
        for (const Page &page : p.pages) taken = taken || page.slug == slug;
        if (!taken) return slug;
        slug = base + "-" + std::to_string(n);
    }
}

Validation validate(const Project &p)
{
    Validation v;
    if (p.name.empty()) v.errors.push_back("Give the site a name.");
    if (p.pages.empty()) v.errors.push_back("Add at least one page.");
    else if (p.pages.front().slug != "index")
        v.errors.push_back("The first page is the home page; its address must be \"index\".");
    std::set<std::string> slugs;
    for (const Page &page : p.pages) {
        const std::string where = page.title.empty() ? page.slug : page.title;
        if (page.title.empty()) v.errors.push_back("Every page needs a title.");
        if (!valid_slug(page.slug))
            v.errors.push_back("The address of " + where + " can use only lower-case letters, digits and single dashes.");
        else if (!slugs.insert(page.slug).second)
            v.errors.push_back("Two pages use the address " + page.slug + ".");
        if (page.blocks.empty()) v.warnings.push_back(where + " has no blocks yet, so it shows only the menu.");
        for (const Block &b : page.blocks) {
            switch (b.kind) {
            case BlockKind::Heading:
            case BlockKind::Text:
                if (b.text.empty()) v.warnings.push_back(where + " has an empty " + lower(block_name(b.kind)) + " block.");
                break;
            case BlockKind::Image:
                if (b.image.empty()) v.errors.push_back(where + " has an image block with no picture chosen.");
                if (b.text.empty()) v.warnings.push_back(where + " has an image with no description for screen readers.");
                break;
            case BlockKind::Button:
                if (b.text.empty()) v.errors.push_back(where + " has a button with no label.");
                if (b.link.empty())
                    v.errors.push_back(where + " has a button that goes nowhere.");
                else if (!external_link(b.link)) {
                    bool found = false;
                    for (const Page &other : p.pages) found = found || other.slug == b.link;
                    if (!found) v.errors.push_back(where + ": the button " + b.text + " links to " + b.link + ", which is not a page or a web address.");
                }
                break;
            case BlockKind::Divider: break;
            }
        }
    }
    // Two different pictures that would land on one asset name.
    std::map<std::string, std::string> by_asset;
    for (const Page &page : p.pages)
        for (const Block &b : page.blocks)
            if (b.kind == BlockKind::Image && !b.image.empty()) {
                const std::string a = asset_name(b.image);
                auto              it = by_asset.find(a);
                if (it == by_asset.end())
                    by_asset[a] = b.image;
                else if (it->second != b.image)
                    v.errors.push_back("Two different pictures are both named " + file_name(b.image) + "; rename one of them.");
            }
    if (!valid_colour(p.theme.seed)) v.errors.push_back("The theme colour must look like #00696D.");
    if (p.deployment.port < 1 || p.deployment.port > 65535)
        v.errors.push_back("The port must be between 1 and 65535.");
    else if (p.deployment.port < 1024)
        v.warnings.push_back("Ports below 1024 may need administrator permission or already be in use.");
    if (!p.deployment.container.empty() && slugify(p.deployment.container) != lower(p.deployment.container))
        v.warnings.push_back("The container will be named " + container_name(p) + ".");
    if (p.deployment.image.empty() || p.deployment.image.find_first_of(" \t\"'`$;&|") != std::string::npos)
        v.errors.push_back("The web server image must be a name like nginx:1.27-alpine.");
    return v;
}

// ---------------------------------------------------------------- output

std::string html_escape(const std::string &text)
{
    std::string out;
    out.reserve(text.size());
    for (char c : text) {
        switch (c) {
        case '&': out += "&amp;"; break;
        case '<': out += "&lt;"; break;
        case '>': out += "&gt;"; break;
        case '"': out += "&quot;"; break;
        case '\'': out += "&#39;"; break;
        default: out += c;
        }
    }
    return out;
}

std::string asset_name(const std::string &image_path)
{
    std::string name = file_name(image_path), out;
    for (unsigned char c : name) out += (std::isalnum(c) && c < 128) || c == '.' || c == '-' || c == '_' ? char(c) : '-';
    if (out.empty() || out.front() == '.') out = "image" + out;
    return "assets/" + out;
}

std::string page_file(const Page &page) { return page.slug + ".html"; }

std::string page_html(const Project &p, std::size_t index)
{
    if (index >= p.pages.size()) return std::string();
    const Page        &page = p.pages[index];
    std::ostringstream out;
    out << "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n  <meta charset=\"utf-8\">\n";
    out << "  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n";
    out << "  <title>" << html_escape(index == 0 ? p.name : page.title + " | " + p.name) << "</title>\n";
    if (!p.description.empty()) out << "  <meta name=\"description\" content=\"" << html_escape(p.description) << "\">\n";
    out << "  <link rel=\"stylesheet\" href=\"styles.css\">\n</head>\n<body>\n";
    out << "  <header class=\"bar\">\n    <a class=\"brand\" href=\"index.html\">" << html_escape(p.name) << "</a>\n";
    if (p.pages.size() > 1) {
        out << "    <nav>\n";
        for (std::size_t i = 0; i < p.pages.size(); ++i)
            out << "      <a href=\"" << html_escape(page_file(p.pages[i])) << "\"" << (i == index ? " aria-current=\"page\"" : "") << ">"
                << html_escape(p.pages[i].title) << "</a>\n";
        out << "    </nav>\n";
    }
    out << "  </header>\n  <main class=\"card\">\n";
    bool first_heading = true;
    for (const Block &b : page.blocks) out << block_html(p, b, first_heading);
    out << "  </main>\n";
    if (!p.description.empty()) out << "  <footer>" << html_escape(p.description) << "</footer>\n";
    out << "</body>\n</html>\n";
    return out.str();
}

std::string stylesheet(const Theme &t)
{
    const Hsl   seed = to_hsl(valid_colour(t.seed) ? t.seed : "#00696D");
    const double h = seed.h, s = std::clamp(seed.s, 0.25, 0.9);
    const bool  d = t.dark;
    std::ostringstream out;
    out << ":root {\n";
    out << "  color-scheme: " << (d ? "dark" : "light") << ";\n";
    out << "  --primary: " << hsl_css(h, s, d ? 0.80 : 0.38) << ";\n";
    out << "  --on-primary: " << hsl_css(h, s, d ? 0.15 : 1.0) << ";\n";
    out << "  --primary-container: " << hsl_css(h, s, d ? 0.28 : 0.90) << ";\n";
    out << "  --on-primary-container: " << hsl_css(h, s, d ? 0.92 : 0.12) << ";\n";
    out << "  --tertiary-container: " << hsl_css(h + 60, s * 0.7, d ? 0.26 : 0.90) << ";\n";
    out << "  --surface: " << hsl_css(h, 0.12, d ? 0.07 : 0.98) << ";\n";
    out << "  --on-surface: " << hsl_css(h, 0.10, d ? 0.90 : 0.11) << ";\n";
    out << "  --on-surface-variant: " << hsl_css(h, 0.08, d ? 0.75 : 0.30) << ";\n";
    out << "  --outline: " << hsl_css(h, 0.08, d ? 0.40 : 0.75) << ";\n";
    if (t.glass) {
        out << "  --card: " << hsla_css(h, 0.20, d ? 0.14 : 1.0, d ? 0.55 : 0.60) << ";\n";
        out << "  --card-edge: " << (d ? "hsl(0 0% 100% / 0.12)" : "hsl(0 0% 100% / 0.70)") << ";\n";
    } else {
        out << "  --card: " << hsl_css(h, 0.12, d ? 0.11 : 1.0) << ";\n";
        out << "  --card-edge: var(--outline);\n";
    }
    out << "  font-family: system-ui, \"Segoe UI\", Roboto, sans-serif;\n}\n";
    out << "* { box-sizing: border-box; }\n";
    out << "body {\n  margin: 0;\n  min-height: 100vh;\n  color: var(--on-surface);\n  background: var(--surface);\n";
    if (t.glass)
        out << "  background-image: radial-gradient(60rem 40rem at 10% -10%, var(--primary-container), transparent 70%),\n"
               "    radial-gradient(50rem 36rem at 110% 20%, var(--tertiary-container), transparent 70%);\n  background-attachment: fixed;\n";
    out << "  line-height: 1.55;\n}\n";
    out << ".bar {\n  display: flex;\n  flex-wrap: wrap;\n  align-items: center;\n  gap: 0.5rem 1.5rem;\n  max-width: 60rem;\n  margin: 0 auto;\n  padding: 1.25rem 1.5rem;\n}\n";
    out << ".brand { font-weight: 650; font-size: 1.125rem; color: var(--on-surface); text-decoration: none; }\n";
    out << "nav { display: flex; flex-wrap: wrap; gap: 0.25rem; }\n";
    out << "nav a {\n  padding: 0.4rem 0.9rem;\n  border-radius: 999px;\n  color: var(--on-surface-variant);\n  text-decoration: none;\n}\n";
    out << "nav a:hover { background: color-mix(in srgb, var(--primary) 10%, transparent); }\n";
    out << "nav a[aria-current=\"page\"] { background: var(--primary-container); color: var(--on-primary-container); }\n";
    out << ".card {\n  max-width: 60rem;\n  margin: 0 auto 2rem;\n  padding: clamp(1.25rem, 4vw, 3rem);\n  border-radius: 28px;\n";
    out << "  background: var(--card);\n  border: 1px solid var(--card-edge);\n";
    if (t.glass) out << "  backdrop-filter: blur(24px) saturate(160%);\n  -webkit-backdrop-filter: blur(24px) saturate(160%);\n";
    out << "  box-shadow: 0 1px 3px hsl(0 0% 0% / 0.08), 0 12px 40px hsl(0 0% 0% / " << (d ? "0.35" : "0.08") << ");\n}\n";
    out << "h1 { font-size: clamp(2rem, 5vw, 3rem); line-height: 1.15; margin: 0 0 1rem; }\n";
    out << "h2 { font-size: 1.5rem; margin: 2rem 0 0.75rem; }\n";
    out << "p { margin: 0 0 1rem; color: var(--on-surface-variant); }\n";
    out << "figure { margin: 1.5rem 0; }\n";
    out << "img { display: block; max-width: 100%; height: auto; border-radius: 16px; }\n";
    out << "figcaption { margin-top: 0.5rem; font-size: 0.875rem; color: var(--on-surface-variant); }\n";
    out << ".button {\n  display: inline-block;\n  padding: 0.7rem 1.5rem;\n  border-radius: 999px;\n  background: var(--primary);\n  color: var(--on-primary);\n"
           "  font-weight: 600;\n  text-decoration: none;\n}\n";
    out << ".button:hover { filter: brightness(1.08); }\n";
    out << "a:focus-visible { outline: 3px solid var(--primary); outline-offset: 3px; }\n";
    out << "hr { border: 0; border-top: 1px solid var(--outline); margin: 2rem 0; }\n";
    out << "footer { max-width: 60rem; margin: 0 auto 2rem; padding: 0 1.5rem; font-size: 0.875rem; color: var(--on-surface-variant); }\n";
    out << "@media (prefers-reduced-transparency: reduce) { .card { backdrop-filter: none; background: var(--surface); } }\n";
    return out.str();
}

std::string dockerfile(const Project &p)
{
    std::ostringstream s;
    s << "FROM " << p.deployment.image << "\n";
    s << "COPY nginx.conf /etc/nginx/conf.d/default.conf\n";
    s << "COPY site/ /usr/share/nginx/html/\n";
    s << "EXPOSE 80\n";
    return s.str();
}

std::string nginx_conf()
{
    return "server {\n"
           "    listen 80;\n"
           "    server_name _;\n"
           "    root /usr/share/nginx/html;\n"
           "    index index.html;\n"
           "    add_header X-Content-Type-Options nosniff always;\n"
           "    add_header Referrer-Policy no-referrer always;\n"
           "    add_header Content-Security-Policy \"default-src 'self'; img-src 'self' data:; style-src 'self'\" always;\n"
           "    location / {\n"
           "        try_files $uri $uri.html $uri/ =404;\n"
           "    }\n"
           "}\n";
}

std::string compose_file(const Project &p)
{
    const std::string name = container_name(p);
    std::ostringstream s;
    s << "name: " << name << "\n";
    s << "services:\n";
    s << "  web:\n";
    s << "    build: .\n";
    s << "    image: " << name << ":latest\n";
    s << "    container_name: " << name << "\n";
    s << "    ports:\n";
    s << "      - \"" << p.deployment.port << ":80\"\n";
    s << "    restart: unless-stopped\n";
    return s.str();
}

std::vector<OutputFile> output_files(const Project &p)
{
    std::vector<OutputFile> out;
    for (std::size_t i = 0; i < p.pages.size(); ++i) out.push_back({"site/" + page_file(p.pages[i]), page_html(p, i), ""});
    out.push_back({"site/styles.css", stylesheet(p.theme), ""});
    std::set<std::string> copied;
    for (const Page &page : p.pages)
        for (const Block &b : page.blocks)
            if (b.kind == BlockKind::Image && !b.image.empty() && copied.insert(asset_name(b.image)).second)
                out.push_back({"site/" + asset_name(b.image), "", b.image});
    out.push_back({"Dockerfile", dockerfile(p), ""});
    out.push_back({"nginx.conf", nginx_conf(), ""});
    out.push_back({"compose.yaml", compose_file(p), ""});
    return out;
}

// ---------------------------------------------------------------- the project file

std::string to_json(const Project &p)
{
    nlohmann::json j;
    j["kind"]        = "bambu-studio-web-app-project";
    j["schema"]      = 1;
    j["name"]        = p.name;
    j["description"] = p.description;
    j["theme"]       = {{"seed", p.theme.seed}, {"dark", p.theme.dark}, {"glass", p.theme.glass}};
    j["deployment"]  = {{"engine", engine_id(p.deployment.engine)}, {"container", p.deployment.container}, {"port", p.deployment.port}, {"image", p.deployment.image}};
    nlohmann::json pages = nlohmann::json::array();
    for (const Page &page : p.pages) {
        nlohmann::json blocks = nlohmann::json::array();
        for (const Block &b : page.blocks) {
            nlohmann::json o = {{"kind", block_id(b.kind)}};
            if (!b.text.empty()) o["text"] = b.text;
            if (!b.link.empty()) o["link"] = b.link;
            if (!b.image.empty()) o["image"] = b.image;
            blocks.push_back(o);
        }
        pages.push_back({{"title", page.title}, {"slug", page.slug}, {"blocks", blocks}});
    }
    j["pages"] = pages;
    return j.dump(2) + "\n";
}

bool from_json(const std::string &text, Project &out, std::string &error)
{
    const nlohmann::json j = nlohmann::json::parse(text, nullptr, false);
    if (j.is_discarded() || !j.is_object()) {
        error = "This is not a project file.";
        return false;
    }
    if (j.value("kind", std::string()) != "bambu-studio-web-app-project") {
        error = "This JSON file is not a web app project.";
        return false;
    }
    if (j.value("schema", 0) > 1) {
        error = "This project was saved by a newer version.";
        return false;
    }
    const auto str = [](const nlohmann::json &o, const char *key) { return o.contains(key) && o[key].is_string() ? o[key].get<std::string>() : std::string(); };
    Project p;
    p.name        = str(j, "name");
    p.description = str(j, "description");
    if (j.contains("theme") && j["theme"].is_object()) {
        const auto &t = j["theme"];
        if (!str(t, "seed").empty()) p.theme.seed = str(t, "seed");
        p.theme.dark  = t.value("dark", false);
        p.theme.glass = t.value("glass", true);
    }
    if (j.contains("deployment") && j["deployment"].is_object()) {
        const auto &d       = j["deployment"];
        p.deployment.engine = str(d, "engine") == "podman" ? Engine::Podman : Engine::Docker;
        p.deployment.container = str(d, "container");
        if (d.contains("port") && d["port"].is_number_integer()) p.deployment.port = d["port"].get<int>();
        if (!str(d, "image").empty()) p.deployment.image = str(d, "image");
    }
    if (j.contains("pages") && j["pages"].is_array())
        for (const auto &pg : j["pages"]) {
            if (!pg.is_object()) continue;
            Page page;
            page.title = str(pg, "title");
            page.slug  = str(pg, "slug");
            if (pg.contains("blocks") && pg["blocks"].is_array())
                for (const auto &bj : pg["blocks"]) {
                    if (!bj.is_object()) continue;
                    Block b;
                    if (!parse_block(str(bj, "kind"), b.kind)) continue;
                    b.text  = str(bj, "text");
                    b.link  = str(bj, "link");
                    b.image = str(bj, "image");
                    page.blocks.push_back(b);
                }
            p.pages.push_back(page);
        }
    out = p;
    return true;
}

// ---------------------------------------------------------------- versions

std::vector<std::string> describe_changes(const Project &a, const Project &b)
{
    std::vector<std::string> out;
    if (a.name != b.name) out.push_back("Name changed to " + b.name);
    if (a.description != b.description) out.push_back("Description changed");
    if (a.theme.seed != b.theme.seed) out.push_back("Theme colour changed to " + b.theme.seed);
    if (a.theme.dark != b.theme.dark) out.push_back(b.theme.dark ? "Dark theme turned on" : "Dark theme turned off");
    if (a.theme.glass != b.theme.glass) out.push_back(b.theme.glass ? "Glass cards turned on" : "Glass cards turned off");
    if (a.deployment.port != b.deployment.port) out.push_back("Port changed to " + std::to_string(b.deployment.port));
    if (a.deployment.engine != b.deployment.engine) out.push_back(std::string("Deploys with ") + engine_label(b.deployment.engine));
    if (container_name(a) != container_name(b)) out.push_back("Container renamed to " + container_name(b));
    if (a.deployment.image != b.deployment.image) out.push_back("Web server image changed to " + b.deployment.image);
    std::map<std::string, const Page *> before;
    for (const Page &p : a.pages) before[p.slug] = &p;
    std::set<std::string> seen;
    for (const Page &p : b.pages) {
        seen.insert(p.slug);
        const auto it = before.find(p.slug);
        if (it == before.end()) {
            out.push_back("Page " + p.title + " added");
            continue;
        }
        const Page &old = *it->second;
        if (old.title != p.title) out.push_back("Page " + old.title + " renamed to " + p.title);
        const std::size_t n = std::min(old.blocks.size(), p.blocks.size());
        int               changed = 0;
        for (std::size_t i = 0; i < n; ++i) {
            const Block &x = old.blocks[i], &y = p.blocks[i];
            if (x.kind != y.kind || x.text != y.text || x.link != y.link || x.image != y.image) ++changed;
        }
        const auto count = [](std::size_t k, const char *what) { return std::to_string(k) + (k == 1 ? " block " : " blocks ") + what; };
        if (p.blocks.size() > old.blocks.size()) out.push_back(p.title + ": " + count(p.blocks.size() - old.blocks.size(), "added"));
        if (p.blocks.size() < old.blocks.size()) out.push_back(p.title + ": " + count(old.blocks.size() - p.blocks.size(), "removed"));
        if (changed > 0) out.push_back(p.title + ": " + count(std::size_t(changed), "changed"));
    }
    for (const Page &p : a.pages)
        if (!seen.count(p.slug)) out.push_back("Page " + p.title + " removed");
    std::vector<std::string> order_a, order_b;
    for (const Page &p : a.pages)
        if (seen.count(p.slug)) order_a.push_back(p.slug);
    for (const Page &p : b.pages)
        if (before.count(p.slug)) order_b.push_back(p.slug);
    if (order_a != order_b) out.push_back("Pages reordered");
    return out;
}

std::string version_file_name(int year, int month, int day, int hour, int minute, int second)
{
    char buf[48];
    std::snprintf(buf, sizeof buf, "%04d-%02d-%02d %02d-%02d-%02d.json", year, month, day, hour, minute, second);
    return buf;
}

// ---------------------------------------------------------------- scripts

std::string ps_quote(const std::string &text)
{
    std::string out = "'";
    for (char c : text) out += c == '\'' ? std::string("''") : std::string(1, c);
    return out + "'";
}

std::string deploy_script(const Project &p)
{
    std::ostringstream s;
    s << script_header(p);
    s << "if (-not (Get-Command $engine -ErrorAction SilentlyContinue)) { throw '" << engine_label(p.deployment.engine)
      << " is not installed or not on PATH. Install " << engine_label(p.deployment.engine) << " Desktop, start it, then deploy again.' }\n";
    s << "Write-Host 'Building and starting the container'\n";
    s << "Run-Tool @('compose', '-p', $name, '-f', 'compose.yaml', 'up', '-d', '--build', '--remove-orphans') | Out-Null\n";
    s << "$url = \"http://localhost:$port/\"\n";
    s << "Write-Host \"Waiting for $url\"\n";
    s << "$response = $null\n";
    s << "for ($i = 0; $i -lt 60 -and -not $response; $i++) {\n";
    s << "  try { $response = Invoke-WebRequest -UseBasicParsing -Uri $url -TimeoutSec 5 } catch { Start-Sleep -Seconds 1 }\n";
    s << "}\n";
    s << "if (-not $response) { throw \"The container started but $url did not answer within a minute.\" }\n";
    s << "Write-Host 'Checking the page that answers against the one that was built'\n";
    s << "$expected = (Get-FileHash -LiteralPath (Join-Path (Get-Location) 'site\\index.html') -Algorithm SHA256).Hash\n";
    s << "$sha = [System.Security.Cryptography.SHA256]::Create()\n";
    s << "$served = -join ($sha.ComputeHash($response.RawContentStream.ToArray()) | ForEach-Object { $_.ToString('X2') })\n";
    s << "if ($served -ne $expected) { throw \"The page at $url is not the one that was built. Another program may be using port $port.\" }\n";
    s << "Write-Output (@{ url = $url; sha256 = $served; verified = $true } | ConvertTo-Json -Compress)\n";
    return s.str();
}

std::string stop_script(const Project &p, bool remove)
{
    std::ostringstream s;
    s << script_header(p);
    s << "if (-not (Get-Command $engine -ErrorAction SilentlyContinue)) { throw '" << engine_label(p.deployment.engine) << " is not installed or not on PATH.' }\n";
    if (remove)
        s << "Run-Tool @('compose', '-p', $name, '-f', 'compose.yaml', 'down', '--rmi', 'all', '--remove-orphans') | Out-Null\n";
    else
        s << "Run-Tool @('compose', '-p', $name, '-f', 'compose.yaml', 'stop') | Out-Null\n";
    s << "Write-Output (@{ stopped = $true; removed = $" << (remove ? "true" : "false") << " } | ConvertTo-Json -Compress)\n";
    return s.str();
}

std::string status_script(const Project &p)
{
    std::ostringstream s;
    s << script_header(p);
    s << "if (-not (Get-Command $engine -ErrorAction SilentlyContinue)) { Write-Output '{\"running\":false,\"state\":\"no-engine\"}'; exit 0 }\n";
    s << "$raw = Run-Tool @('ps', '-a', '--filter', \"name=^$name$\", '--format', '{{.State}}')\n";
    s << "$state = ($raw -split \"`r?`n\" | Where-Object { $_ } | Select-Object -First 1)\n";
    s << "if (-not $state) { $state = 'not-created' }\n";
    s << "Write-Output (@{ running = ($state -eq 'running'); state = \"$state\".Trim() } | ConvertTo-Json -Compress)\n";
    return s.str();
}

}}} // namespace Slic3r::GUI::WebAppBuilder
