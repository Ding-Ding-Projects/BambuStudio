#ifndef slic3r_GUI_WebAppBuilder_WebAppPlan_hpp_
#define slic3r_GUI_WebAppBuilder_WebAppPlan_hpp_

// Local tools > Web app builder, without the window: a project is a small
// website made of pages, each a list of blocks (headings, text, images,
// buttons, dividers), with a theme from one seed colour. The project turns
// into static files (one HTML file per page and a stylesheet), a container
// image definition (Dockerfile and nginx settings) and a Compose file. Deploy
// is a PowerShell script that builds and starts the container, then reads the
// home page back over HTTP and checks its SHA-256 against the file it built.
// Projects save as portable JSON; each save can keep a version, and
// describe_changes() says what differs between two versions. Nothing here
// starts a process or touches the disk. No wxWidgets; tested by
// tests/web_app_builder_test.cpp.

#include <string>
#include <vector>

namespace Slic3r { namespace GUI { namespace WebAppBuilder {

enum class BlockKind { Heading, Text, Image, Button, Divider };

const char *block_name(BlockKind kind); // "Heading", "Text", "Image", "Button", "Divider"
const char *block_id(BlockKind kind);   // "heading", "text", "image", "button", "divider"
bool        parse_block(const std::string &id, BlockKind &out);

struct Block
{
    BlockKind   kind = BlockKind::Text;
    std::string text;  // heading or paragraph text, button label, image description
    std::string link;  // a button's target: a page slug, http(s)://, mailto:
    std::string image; // an image file on this computer
};

struct Page
{
    std::string        title;
    std::string        slug; // "index" for the home page, otherwise lower-case words joined by '-'
    std::vector<Block> blocks;
};

struct Theme
{
    std::string seed  = "#00696D"; // #RRGGBB
    bool        dark  = false;
    bool        glass = true; // translucent cards over a soft gradient
};

enum class Engine { Docker, Podman };

struct Deployment
{
    Engine      engine    = Engine::Docker;
    std::string container;          // the container and Compose project name; from the name when empty
    int         port      = 8080;   // on this computer
    std::string image     = "nginx:1.27-alpine";
};

struct Project
{
    std::string       name;
    std::string       description;
    std::vector<Page> pages;
    Theme             theme;
    Deployment        deployment;
};

Project new_project(); // one home page with a heading and a paragraph

struct Validation
{
    std::vector<std::string> errors;
    std::vector<std::string> warnings;
    bool ok() const { return errors.empty(); }
};

Validation validate(const Project &project);

std::string slugify(const std::string &title);   // "Print Farm Status!" -> "print-farm-status"
bool        valid_slug(const std::string &slug);
bool        valid_colour(const std::string &hex); // "#RRGGBB"
std::string container_name(const Project &project);
std::string unique_slug(const Project &project, const std::string &title);

// One file of the built site, relative to the project's work folder:
// site/index.html, site/assets/logo.png, Dockerfile, nginx.conf, compose.yaml.
// copy_from is set for images, which are copied rather than written.
struct OutputFile
{
    std::string path;
    std::string content;
    std::string copy_from;
};

std::string              asset_name(const std::string &image_path); // "assets/logo.png"
std::string              page_file(const Page &page);               // "index.html", "about.html"
std::string              page_html(const Project &project, std::size_t page);
std::string              stylesheet(const Theme &theme);
std::string              dockerfile(const Project &project);
std::string              nginx_conf();
std::string              compose_file(const Project &project);
std::vector<OutputFile>  output_files(const Project &project);

std::string html_escape(const std::string &text);

// The project file.
std::string to_json(const Project &project);
bool        from_json(const std::string &json, Project &project, std::string &error);

// What changed from `before` to `after`, one plain line each, empty when
// nothing did: "Page About added", "Home: 2 blocks added", "Theme colour changed".
std::vector<std::string> describe_changes(const Project &before, const Project &after);

// "2026-12-11 19-30-05.json" for a version kept at that local time.
std::string version_file_name(int year, int month, int day, int hour, int minute, int second);

// PowerShell, run in the work folder that holds the output files. Each ends
// with one JSON line.
// Deploy: checks the engine, builds and starts with Compose, waits for the
// port, reads / back and compares its SHA-256 with site/index.html:
// {"url": "...", "sha256": "...", "verified": true}. Throws when the page
// that answers is not the one that was built.
std::string deploy_script(const Project &project);
// Stops the container; with remove, also deletes the container and its image.
std::string stop_script(const Project &project, bool remove);
// {"running": true, "state": "running"} or {"running": false, "state": "..."}.
std::string status_script(const Project &project);

std::string ps_quote(const std::string &text);

}}} // namespace Slic3r::GUI::WebAppBuilder

#endif // slic3r_GUI_WebAppBuilder_WebAppPlan_hpp_
