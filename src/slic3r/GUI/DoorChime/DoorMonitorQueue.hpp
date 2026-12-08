#ifndef slic3r_GUI_DoorMonitorQueue_hpp_
#define slic3r_GUI_DoorMonitorQueue_hpp_

// Hands a sliced plate to the Printer Door Monitor's print queue. The monitor
// keeps the file and starts it on the printer once the printer is idle and the
// plate is clear, retrying a failed start by itself.

#include <boost/filesystem/path.hpp>
#include <functional>
#include <string>

namespace Slic3r { namespace GUI { namespace DoorMonitor {

struct QueueUpload
{
    std::string             url;      // the monitor page, e.g. http://192.168.1.20:8790/
    std::string             password; // the monitor page password
    std::string             name;     // the job name shown in the queue
    int                     plate = 1;
    boost::filesystem::path file;     // the sliced .3mf
    std::string             params;   // JSON: {"source", "print": {...}, "meta": {...}}
};

struct QueueResult
{
    enum class Error { None, NotConfigured, NoFile, Unauthorized, Outdated, TooLarge, Rejected, Network };
    Error       error    = Error::None;
    int         position = 0;  // place in line on success
    std::string detail;        // server or transport message, for the log
};

// True when the monitor's address and password are both saved.
bool queue_configured();

// The saved monitor address and password.
std::string monitor_url();
std::string monitor_password();

// The address of the monitor's queue page.
std::string queue_page_url(const std::string &url);

// Uploads on a worker thread; on_done runs on that thread.
void upload_to_queue(const QueueUpload &upload, std::function<void(const QueueResult &)> on_done);

}}} // namespace Slic3r::GUI::DoorMonitor

#endif // slic3r_GUI_DoorMonitorQueue_hpp_
