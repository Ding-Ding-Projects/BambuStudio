#ifndef slic3r_GUI_RemoteQuickPack_RemotePackCrypto_hpp_
#define slic3r_GUI_RemoteQuickPack_RemotePackCrypto_hpp_

// The PKGCM01 format (see RemotePackPlan.hpp) with OpenSSL, the job password
// and the seed it comes from. Files are streamed a chunk at a time, so a
// folder of any size needs only a few MB of memory.

#include "RemotePackPlan.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace Slic3r { namespace GUI { namespace RemoteQuickPack {

// Called with the plain bytes handled so far. Returning false stops the work,
// which then reports that it was cancelled and leaves nothing half written.
using Tick = std::function<bool(std::uint64_t done)>;

struct Header
{
    std::array<std::uint8_t, 16> salt{};
    std::array<std::uint8_t, 8>  prefix{};
    std::uint32_t                iterations = kIterations;
    std::uint32_t                chunk      = kChunkBytes;
};

bool        random_bytes(std::uint8_t *out, std::size_t count);
Header      new_header(); // random salt and nonce prefix
std::string sha256_hex(const std::string &bytes);
// Empty, with error set, when the file cannot be read or tick stops it.
std::string sha256_file(const std::string &path, const Tick &tick, std::string &error);
// The job's password: lower-case hex of HMAC-SHA256(seed, job id). The same
// seed and job always give the same password, so a job can be resumed.
std::string password_for(const std::string &seed, const std::string &job_id);

bool encrypt_bytes(const std::string &plain, const std::string &password, const Header &h, std::string &out, std::string &error);
bool decrypt_bytes(const std::string &cipher, const std::string &password, std::string &plain, std::string &error);

// Encrypts a file into folder/base.001, base.002, ... of at most part_bytes
// each and fills the manifest. On failure the parts written are removed.
bool encrypt_to_parts(const std::string &input, const std::string &password, const std::string &folder, const std::string &base, std::uint64_t part_bytes,
                      const Header &h, Manifest &manifest, const Tick &tick, std::string &error);
// Decrypts parts, joined in the order given, into output. On failure output
// is removed: a missing, reordered, cut short or changed part, or the wrong
// password, all end here.
bool decrypt_parts(const std::vector<std::string> &files, const std::string &password, const std::string &output, const Tick &tick, std::string &error);

// The 32-byte seed kept in this account's Windows credential store, made the
// first time it is needed. It never leaves this computer.
bool load_or_create_seed(std::string &seed, std::string &error);

}}} // namespace Slic3r::GUI::RemoteQuickPack

#endif // slic3r_GUI_RemoteQuickPack_RemotePackCrypto_hpp_
