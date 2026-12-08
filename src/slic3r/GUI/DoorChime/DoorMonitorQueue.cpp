#include "DoorMonitorQueue.hpp"

#include "DoorMonitorSetup.hpp"
#include "../GUI_App.hpp"
#include "libslic3r/AppConfig.hpp"
#include "slic3r/Utils/Http.hpp"

#include <boost/filesystem/operations.hpp>
#include <boost/log/trivial.hpp>
#include <boost/filesystem/fstream.hpp>
#include <nlohmann/json.hpp>
#include <wx/base64.h>

#include <iterator>
#include <thread>

namespace Slic3r { namespace GUI { namespace DoorMonitor {

namespace {

std::string config_value(const char *key)
{
    AppConfig *config = wxGetApp().app_config;
    return config != nullptr ? config->get(key) : std::string();
}

std::string with_slash(std::string url)
{
    if (!url.empty() && url.back() != '/') url += '/';
    return url;
}

std::string url_encode(const std::string &text)
{
    static const char *hex = "0123456789ABCDEF";
    std::string out;
    for (unsigned char c : text) {
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') out += char(c);
        else { out += '%'; out += hex[c >> 4]; out += hex[c & 15]; }
    }
    return out;
}

} // namespace

std::string monitor_url() { return config_value(URL_KEY); }
std::string monitor_password() { return config_value(PASSWORD_KEY); }

bool queue_configured() { return !monitor_url().empty() && !monitor_password().empty(); }

std::string queue_page_url(const std::string &url) { return with_slash(url) + "#queue"; }

void upload_to_queue(const QueueUpload &upload, std::function<void(const QueueResult &)> on_done)
{
    if (upload.url.empty() || upload.password.empty()) {
        on_done(QueueResult{QueueResult::Error::NotConfigured});
        return;
    }
    boost::system::error_code ec;
    if (!boost::filesystem::is_regular_file(upload.file, ec)) {
        on_done(QueueResult{QueueResult::Error::NoFile});
        return;
    }
    const std::string target = with_slash(upload.url) + "api/queue?name=" + url_encode(upload.name) +
                               "&plate=" + std::to_string(upload.plate > 0 ? upload.plate : 1);
    const wxString encoded = wxBase64Encode(upload.params.data(), upload.params.size());
    const std::string params = encoded.ToStdString();

    std::thread([target, params, upload, on_done]() {
        QueueResult result;
        // Read the file in binary here: Http::set_post_body(path) opens it in
        // text mode, which corrupts a zip on Windows.
        std::string body;
        {
            boost::filesystem::ifstream in(upload.file, std::ios::binary); // wide path on Windows
            body.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
        }
        if (body.size() < 4 || body.compare(0, 2, "PK") != 0) {
            result.error = QueueResult::Error::NoFile;
            on_done(result);
            return;
        }
        bool finished = false;
        Http::post(target)
            .header("x-monitor-password", upload.password)
            .header("x-print-params", params)
            .header("content-type", "application/octet-stream")
            .timeout_connect(10)
            .set_post_body(body)
            .on_complete([&](std::string body, unsigned status) {
                finished = true;
                auto json = nlohmann::json::parse(body, nullptr, false);
                if (status == 201 && json.is_object()) {
                    result.position = json.value("position", 0);
                } else {
                    result.error  = QueueResult::Error::Rejected;
                    result.detail = body.substr(0, 300);
                }
            })
            .on_error([&](std::string body, std::string error, unsigned status) {
                finished = true;
                result.detail = (error.empty() ? body : error).substr(0, 300);
                if (status == 401) result.error = QueueResult::Error::Unauthorized;
                else if (status == 404) result.error = QueueResult::Error::Outdated;
                else if (status == 413) result.error = QueueResult::Error::TooLarge;
                else if (status != 0) result.error = QueueResult::Error::Rejected;
                else result.error = QueueResult::Error::Network;
            })
            .perform_sync();
        if (!finished) result.error = QueueResult::Error::Network;
        BOOST_LOG_TRIVIAL(info) << "door monitor queue: upload finished, error=" << int(result.error)
                                << " position=" << result.position;
        on_done(result);
    }).detach();
}

}}} // namespace Slic3r::GUI::DoorMonitor
