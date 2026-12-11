// Standalone assertions for src/slic3r/GUI/WebAppBuilder/WebAppPlan.cpp:
// project checks, the pages and stylesheet it writes, the container files,
// the project file, version changes and the deploy scripts. Compiled and run
// by tests/web_app_builder.test.mjs.
#include "src/slic3r/GUI/WebAppBuilder/WebAppPlan.cpp"

#include <cstdio>

using namespace Slic3r::GUI::WebAppBuilder;

static int failures = 0;
#define CHECK(cond)                                                                                  \
    do {                                                                                             \
        if (!(cond)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); ++failures; }      \
    } while (0)

static bool has(const std::string &text, const std::string &part) { return text.find(part) != std::string::npos; }
static bool any_has(const std::vector<std::string> &list, const std::string &part)
{
    for (const auto &x : list)
        if (has(x, part)) return true;
    return false;
}

static Project sample()
{
    Project p      = new_project();
    p.name         = "Print Farm";
    p.description  = "Status & notes <for> the farm";
    Page about;
    about.title = "About us";
    about.slug  = unique_slug(p, about.title);
    about.blocks = {{BlockKind::Heading, "Who we are", "", ""},
                    {BlockKind::Text, "Line one\nLine two\n\nSecond <para>", "", ""},
                    {BlockKind::Image, "The farm", "", "C:\\Pictures\\farm photo.png"},
                    {BlockKind::Button, "Back home", "index", ""},
                    {BlockKind::Button, "Mail us", "mailto:farm@example.com", ""},
                    {BlockKind::Divider, "", "", ""}};
    p.pages.push_back(about);
    return p;
}

static void test_checks()
{
    CHECK(validate(new_project()).ok());
    CHECK(validate(sample()).ok());
    CHECK(slugify("Print Farm Status!") == "print-farm-status");
    CHECK(slugify("***") == "page");
    CHECK(valid_slug("about-us") && !valid_slug("About") && !valid_slug("a--b") && !valid_slug("-a"));
    CHECK(valid_colour("#00696D") && !valid_colour("00696D") && !valid_colour("#00696G"));
    Project p = sample();
    CHECK(unique_slug(p, "About us") == "about-us-2");
    CHECK(unique_slug(p, "Index") == "home");

    Project bad = sample();
    bad.name.clear();
    CHECK(any_has(validate(bad).errors, "name"));
    bad = sample();
    std::swap(bad.pages[0], bad.pages[1]);
    CHECK(any_has(validate(bad).errors, "home page"));
    bad = sample();
    bad.pages[1].slug = "index";
    CHECK(any_has(validate(bad).errors, "Two pages use the address index"));
    bad = sample();
    bad.pages[1].blocks[3].link = "javascript:alert(1)";
    CHECK(any_has(validate(bad).errors, "not a page or a web address"));
    bad = sample();
    bad.pages[1].blocks[2].image.clear();
    CHECK(any_has(validate(bad).errors, "no picture"));
    bad = sample();
    bad.pages[1].blocks.push_back({BlockKind::Image, "Other", "", "D:\\Elsewhere\\farm photo.png"});
    CHECK(any_has(validate(bad).errors, "Two different pictures"));
    bad = sample();
    bad.pages[1].blocks.push_back({BlockKind::Image, "Again", "", "C:\\Pictures\\farm photo.png"});
    CHECK(validate(bad).ok()); // the same file twice is fine
    bad = sample();
    bad.theme.seed = "teal";
    CHECK(any_has(validate(bad).errors, "theme colour"));
    bad = sample();
    bad.deployment.port = 80;
    CHECK(validate(bad).ok() && any_has(validate(bad).warnings, "below 1024"));
    bad.deployment.port = 70000;
    CHECK(any_has(validate(bad).errors, "port"));
    bad = sample();
    bad.deployment.image = "nginx; rm -rf /";
    CHECK(any_has(validate(bad).errors, "image"));
}

static void test_pages()
{
    const Project p = sample();
    CHECK(container_name(p) == "print-farm");
    CHECK(asset_name("C:\\Pictures\\farm photo.png") == "assets/farm-photo.png");
    const std::string home = page_html(p, 0);
    CHECK(has(home, "<title>Print Farm</title>"));
    CHECK(has(home, "<h1>Welcome</h1>"));
    CHECK(has(home, "<a href=\"index.html\" aria-current=\"page\">Home</a>"));
    CHECK(has(home, "<a href=\"about-us.html\">About us</a>"));
    CHECK(has(home, "Status &amp; notes &lt;for&gt; the farm"));
    CHECK(!has(home, "\xE2\x80\x94")); // no em dash anywhere in what is written
    const std::string about = page_html(p, 1);
    CHECK(has(about, "<title>About us | Print Farm</title>"));
    CHECK(has(about, "<h1>Who we are</h1>"));
    CHECK(has(about, "<p>Line one<br>\n        Line two</p>"));
    CHECK(has(about, "<p>Second &lt;para&gt;</p>"));
    CHECK(has(about, "<img src=\"assets/farm-photo.png\" alt=\"The farm\""));
    CHECK(has(about, "<a class=\"button\" href=\"index.html\">Back home</a>"));
    CHECK(has(about, "href=\"mailto:farm@example.com\">Mail us"));
    CHECK(has(about, "<hr>"));
    CHECK(page_html(p, 7).empty());

    Theme t;
    const std::string light = stylesheet(t);
    CHECK(has(light, "color-scheme: light"));
    CHECK(has(light, "backdrop-filter: blur(24px)"));
    CHECK(has(light, "prefers-reduced-transparency"));
    t.dark  = true;
    t.glass = false;
    const std::string dark = stylesheet(t);
    CHECK(has(dark, "color-scheme: dark") && !has(dark, "backdrop-filter: blur"));

    const std::vector<OutputFile> files = output_files(p);
    std::vector<std::string>      paths;
    for (const OutputFile &f : files) paths.push_back(f.path);
    CHECK(any_has(paths, "site/index.html") && any_has(paths, "site/about-us.html") && any_has(paths, "site/styles.css"));
    CHECK(any_has(paths, "Dockerfile") && any_has(paths, "nginx.conf") && any_has(paths, "compose.yaml"));
    int images = 0;
    for (const OutputFile &f : files)
        if (!f.copy_from.empty()) {
            ++images;
            CHECK(f.path == "site/assets/farm-photo.png" && f.content.empty());
        }
    CHECK(images == 1);
    CHECK(has(dockerfile(p), "FROM nginx:1.27-alpine") && has(dockerfile(p), "COPY site/ /usr/share/nginx/html/"));
    CHECK(has(nginx_conf(), "try_files $uri $uri.html $uri/ =404"));
    CHECK(has(compose_file(p), "container_name: print-farm") && has(compose_file(p), "\"8080:80\""));
}

static void test_file_and_versions()
{
    const Project p = sample();
    Project       back;
    std::string   error;
    CHECK(from_json(to_json(p), back, error));
    CHECK(to_json(back) == to_json(p));
    CHECK(back.pages.size() == 2 && back.pages[1].blocks.size() == 6 && back.pages[1].blocks[2].image == "C:\\Pictures\\farm photo.png");
    CHECK(!from_json("{\"kind\":\"other\"}", back, error) && has(error, "not a web app project"));
    CHECK(!from_json("{\"kind\":\"bambu-studio-web-app-project\",\"schema\":9}", back, error) && has(error, "newer"));
    CHECK(!from_json("nope", back, error));

    CHECK(describe_changes(p, p).empty());
    Project q = p;
    q.pages[1].title = "About";
    q.pages[1].blocks.pop_back();
    q.pages[1].blocks[0].text = "Hello";
    q.theme.seed               = "#6750A4";
    Page news;
    news.title = "News";
    news.slug  = "news";
    q.pages.push_back(news);
    const std::vector<std::string> c = describe_changes(p, q);
    CHECK(any_has(c, "Page About us renamed to About"));
    CHECK(any_has(c, "About: 1 block removed"));
    CHECK(any_has(c, "About: 1 block changed"));
    CHECK(any_has(c, "Theme colour changed to #6750A4"));
    CHECK(any_has(c, "Page News added"));
    CHECK(any_has(describe_changes(q, p), "Page News removed"));
    Project r = q;
    std::swap(r.pages[1], r.pages[2]);
    CHECK(any_has(describe_changes(q, r), "Pages reordered"));
    CHECK(version_file_name(2026, 12, 11, 9, 5, 7) == "2026-12-11 09-05-07.json");
}

static void test_scripts()
{
    Project p = sample();
    p.name    = "Bob's farm";
    const std::string d = deploy_script(p);
    CHECK(has(d, "$engine = 'docker'"));
    CHECK(has(d, "$name = 'bob-s-farm'"));
    CHECK(has(d, "'up', '-d', '--build'"));
    CHECK(has(d, "Invoke-WebRequest -UseBasicParsing"));
    CHECK(has(d, "Get-FileHash -LiteralPath (Join-Path (Get-Location) 'site\\index.html')"));
    CHECK(has(d, "is not the one that was built"));
    CHECK(has(d, "verified = $true"));
    p.deployment.engine = Engine::Podman;
    CHECK(has(deploy_script(p), "$engine = 'podman'") && has(deploy_script(p), "Install Podman Desktop"));
    CHECK(has(stop_script(p, false), "'stop'") && !has(stop_script(p, false), "--rmi"));
    CHECK(has(stop_script(p, true), "'down', '--rmi', 'all'"));
    CHECK(has(status_script(p), "{{.State}}") && has(status_script(p), "no-engine"));
    CHECK(ps_quote("it's") == "'it''s'");
}

int main()
{
    test_checks();
    test_pages();
    test_file_and_versions();
    test_scripts();
    if (failures) {
        std::printf("%d web app builder check(s) failed\n", failures);
        return 1;
    }
    std::printf("Web app builder plans: all checks passed\n");
    return 0;
}
