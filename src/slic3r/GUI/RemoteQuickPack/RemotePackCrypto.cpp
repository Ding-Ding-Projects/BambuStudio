#include "RemotePackCrypto.hpp"

#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <openssl/rand.h>

#include <cstdio>
#include <cstring>
#include <memory>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <wincred.h>
#pragma comment(lib, "Advapi32.lib")
#endif

namespace Slic3r { namespace GUI { namespace RemoteQuickPack {

namespace {

const char kMagic[8] = {'P', 'K', 'G', 'C', 'M', '0', '1', '\n'};

#ifdef _WIN32
std::wstring wide(const std::string &utf8)
{
    if (utf8.empty()) return std::wstring();
    const int n = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), int(utf8.size()), nullptr, 0);
    std::wstring out(std::size_t(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.data(), int(utf8.size()), &out[0], n);
    return out;
}
std::FILE *open_file(const std::string &path, bool write) { return _wfopen(wide(path).c_str(), write ? L"wb" : L"rb"); }
void       remove_file(const std::string &path) { _wremove(wide(path).c_str()); }
#else
std::FILE *open_file(const std::string &path, bool write) { return std::fopen(path.c_str(), write ? "wb" : "rb"); }
void       remove_file(const std::string &path) { std::remove(path.c_str()); }
#endif

std::string join(const std::string &folder, const std::string &name)
{
    if (folder.empty()) return name;
    const char last = folder.back();
    return folder + (last == '/' || last == '\\' ? "" : "/") + name;
}

struct FileCloser
{
    void operator()(std::FILE *f) const
    {
        if (f) std::fclose(f);
    }
};
using File = std::unique_ptr<std::FILE, FileCloser>;

struct CipherCtx
{
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    ~CipherCtx() { EVP_CIPHER_CTX_free(ctx); }
};

struct Hash
{
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    Hash() { EVP_DigestInit_ex(ctx, EVP_sha256(), nullptr); }
    ~Hash() { EVP_MD_CTX_free(ctx); }
    void        add(const std::uint8_t *p, std::size_t n) { EVP_DigestUpdate(ctx, p, n); }
    std::string finish()
    {
        unsigned char out[32];
        unsigned int  len = 0;
        EVP_DigestFinal_ex(ctx, out, &len);
        EVP_DigestInit_ex(ctx, EVP_sha256(), nullptr);
        return hex(out, len);
    }
};

// ---------------------------------------------------------------- sources and sinks

struct Source
{
    virtual ~Source() = default;
    // Reads up to count bytes; fewer only at the end. -1 on an error.
    virtual long long read(std::uint8_t *p, std::size_t count) = 0;
};
struct Sink
{
    virtual ~Sink()                                         = default;
    virtual bool write(const std::uint8_t *p, std::size_t count) = 0;
};

struct BytesSource : Source
{
    const std::string &s;
    std::size_t        at = 0;
    explicit BytesSource(const std::string &s) : s(s) {}
    long long read(std::uint8_t *p, std::size_t count) override
    {
        const std::size_t n = std::min(count, s.size() - at);
        std::memcpy(p, s.data() + at, n);
        at += n;
        return (long long) n;
    }
};
struct BytesSink : Sink
{
    std::string &s;
    explicit BytesSink(std::string &s) : s(s) {}
    bool write(const std::uint8_t *p, std::size_t count) override
    {
        s.append(reinterpret_cast<const char *>(p), count);
        return true;
    }
};

struct FileSource : Source
{
    std::vector<std::string> files;
    std::size_t              index = 0;
    File                     f;
    bool                     failed = false;
    explicit FileSource(std::vector<std::string> files) : files(std::move(files)) {}
    long long read(std::uint8_t *p, std::size_t count) override
    {
        std::size_t total = 0;
        while (total < count) {
            if (!f) {
                if (index >= files.size()) break;
                f.reset(open_file(files[index++], false));
                if (!f) return -1;
            }
            const std::size_t n = std::fread(p + total, 1, count - total, f.get());
            total += n;
            if (n == 0) {
                if (std::ferror(f.get())) return -1;
                f.reset();
            }
        }
        return (long long) total;
    }
};

struct FileSink : Sink
{
    File f;
    bool write(const std::uint8_t *p, std::size_t count) override { return count == 0 || std::fwrite(p, 1, count, f.get()) == count; }
};

// Cuts one stream into numbered files, hashing each and the whole.
struct PartSink : Sink
{
    std::string              folder, base;
    std::uint64_t            part_bytes;
    File                     f;
    std::uint64_t            in_part = 0;
    Hash                     part_hash, whole;
    Manifest                 manifest;
    std::vector<std::string> written;
    PartSink(std::string folder, std::string base, std::uint64_t part_bytes) : folder(std::move(folder)), base(std::move(base)), part_bytes(part_bytes) {}
    bool close_part()
    {
        if (!f) return true;
        const bool ok = std::fflush(f.get()) == 0;
        f.reset();
        manifest.parts.back().size   = in_part;
        manifest.parts.back().sha256 = part_hash.finish();
        return ok;
    }
    bool write(const std::uint8_t *p, std::size_t count) override
    {
        while (count > 0) {
            if (!f) {
                char name[64];
                std::snprintf(name, sizeof name, ".%03d", int(manifest.parts.size()) + 1);
                const std::string file = base + name;
                f.reset(open_file(join(folder, file), true));
                if (!f) return false;
                written.push_back(join(folder, file));
                manifest.parts.push_back({file, 0, ""});
                in_part = 0;
            }
            const std::size_t n = std::size_t(std::min<std::uint64_t>(count, part_bytes - in_part));
            if (std::fwrite(p, 1, n, f.get()) != n) return false;
            part_hash.add(p, n);
            whole.add(p, n);
            in_part += n;
            manifest.total += n;
            p += n;
            count -= n;
            if (in_part >= part_bytes && !close_part()) return false;
        }
        return true;
    }
    bool finish()
    {
        if (!close_part()) return false;
        manifest.sha256 = whole.finish();
        return true;
    }
    void discard()
    {
        f.reset();
        for (const std::string &w : written) remove_file(w);
    }
};

// ---------------------------------------------------------------- the format

void put_u32_le(std::uint8_t *p, std::uint32_t v)
{
    for (int i = 0; i < 4; ++i) p[i] = std::uint8_t(v >> (8 * i));
}
std::uint32_t get_u32_le(const std::uint8_t *p) { return std::uint32_t(p[0]) | std::uint32_t(p[1]) << 8 | std::uint32_t(p[2]) << 16 | std::uint32_t(p[3]) << 24; }

std::array<std::uint8_t, 32> derive_key(const std::string &password, const std::uint8_t *salt, std::uint32_t iterations)
{
    std::array<std::uint8_t, 32> key{};
    PKCS5_PBKDF2_HMAC(password.data(), int(password.size()), salt, 16, int(iterations), EVP_sha256(), 32, key.data());
    return key;
}

void nonce(const std::uint8_t *prefix, std::uint32_t index, std::uint8_t *out)
{
    std::memcpy(out, prefix, 8);
    out[8]  = std::uint8_t(index >> 24);
    out[9]  = std::uint8_t(index >> 16);
    out[10] = std::uint8_t(index >> 8);
    out[11] = std::uint8_t(index);
}

std::vector<std::uint8_t> aad(const std::uint8_t *header, std::uint64_t index, bool last)
{
    std::vector<std::uint8_t> a(header, header + kHeaderBytes);
    for (int i = 0; i < 8; ++i) a.push_back(std::uint8_t(index >> (8 * i)));
    a.push_back(last ? 1 : 0);
    return a;
}

long long read_full(Source &in, std::uint8_t *p, std::size_t count) { return in.read(p, count); }

bool encrypt_stream(Source &in, Sink &out, const std::string &password, const Header &h, const Tick &tick, std::string &error)
{
    if (h.chunk == 0 || h.chunk > 16u * 1024 * 1024 || h.iterations < 1000) {
        error = "The encryption settings are not allowed.";
        return false;
    }
    std::uint8_t header[kHeaderBytes];
    std::memcpy(header, kMagic, 8);
    std::memcpy(header + 8, h.salt.data(), 16);
    put_u32_le(header + 24, h.iterations);
    put_u32_le(header + 28, h.chunk);
    std::memcpy(header + 32, h.prefix.data(), 8);
    if (!out.write(header, kHeaderBytes)) {
        error = "The encrypted data could not be written.";
        return false;
    }
    const auto key = derive_key(password, h.salt.data(), h.iterations);
    CipherCtx  c;
    if (!c.ctx || EVP_EncryptInit_ex(c.ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr) != 1 ||
        EVP_CIPHER_CTX_ctrl(c.ctx, EVP_CTRL_GCM_SET_IVLEN, 12, nullptr) != 1) {
        error = "AES-256-GCM is not available.";
        return false;
    }
    std::vector<std::uint8_t> buf(h.chunk), next(h.chunk), cipher(h.chunk + 16);
    long long                 n = read_full(in, buf.data(), h.chunk);
    if (n < 0) {
        error = "The file could not be read.";
        return false;
    }
    std::uint64_t done = 0;
    for (std::uint32_t index = 0;; ++index) {
        const long long m = n == (long long) h.chunk ? read_full(in, next.data(), h.chunk) : 0;
        if (m < 0) {
            error = "The file could not be read.";
            return false;
        }
        const bool   last = m == 0;
        std::uint8_t iv[12];
        nonce(h.prefix.data(), index, iv);
        const auto a   = aad(header, index, last);
        int        len = 0, fin = 0;
        std::uint8_t tag[16];
        if (EVP_EncryptInit_ex(c.ctx, nullptr, nullptr, key.data(), iv) != 1 || EVP_EncryptUpdate(c.ctx, nullptr, &len, a.data(), int(a.size())) != 1 ||
            (n > 0 && EVP_EncryptUpdate(c.ctx, cipher.data(), &len, buf.data(), int(n)) != 1) || EVP_EncryptFinal_ex(c.ctx, cipher.data() + (n > 0 ? len : 0), &fin) != 1 ||
            EVP_CIPHER_CTX_ctrl(c.ctx, EVP_CTRL_GCM_GET_TAG, 16, tag) != 1) {
            error = "Encryption failed.";
            return false;
        }
        std::uint8_t length[4];
        put_u32_le(length, std::uint32_t(n));
        if (!out.write(length, 4) || !out.write(cipher.data(), std::size_t(n)) || !out.write(tag, 16)) {
            error = "The encrypted data could not be written.";
            return false;
        }
        done += std::uint64_t(n);
        if (tick && !tick(done)) {
            error = "Cancelled.";
            return false;
        }
        if (last) break;
        buf.swap(next);
        n = m;
    }
    return true;
}

const char *kChanged = "A part was changed, reordered or cut short, or the password is wrong.";

bool decrypt_stream(Source &in, Sink &out, const std::string &password, const Tick &tick, std::string &error)
{
    std::uint8_t header[kHeaderBytes];
    if (read_full(in, header, kHeaderBytes) != (long long) kHeaderBytes) {
        error = "The encrypted data is cut short.";
        return false;
    }
    if (std::memcmp(header, kMagic, 8) != 0) {
        error = "This is not PKGCM01 data.";
        return false;
    }
    const std::uint32_t iterations = get_u32_le(header + 24), chunk = get_u32_le(header + 28);
    if (chunk == 0 || chunk > 16u * 1024 * 1024 || iterations < 1000 || iterations > 10000000) {
        error = "The encrypted data has an impossible header.";
        return false;
    }
    const auto key = derive_key(password, header + 8, iterations);
    CipherCtx  c;
    if (!c.ctx || EVP_DecryptInit_ex(c.ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr) != 1 ||
        EVP_CIPHER_CTX_ctrl(c.ctx, EVP_CTRL_GCM_SET_IVLEN, 12, nullptr) != 1) {
        error = "AES-256-GCM is not available.";
        return false;
    }
    std::vector<std::uint8_t> cipher(chunk), plain(chunk + 16);
    std::uint8_t              length[4];
    if (read_full(in, length, 4) != 4) {
        error = "The encrypted data is cut short.";
        return false;
    }
    std::uint32_t len   = get_u32_le(length);
    std::uint64_t done  = 0;
    for (std::uint32_t index = 0;; ++index) {
        if (len > chunk) {
            error = kChanged;
            return false;
        }
        std::uint8_t tag[16];
        if (read_full(in, cipher.data(), len) != (long long) len || read_full(in, tag, 16) != 16) {
            error = "The encrypted data is cut short.";
            return false;
        }
        const long long got = read_full(in, length, 4);
        if (got != 0 && got != 4) {
            error = "The encrypted data is cut short.";
            return false;
        }
        const bool   last = got == 0;
        std::uint8_t iv[12];
        nonce(header + 32, index, iv);
        const auto a = aad(header, index, last);
        int        n = 0, fin = 0;
        if (EVP_DecryptInit_ex(c.ctx, nullptr, nullptr, key.data(), iv) != 1 || EVP_DecryptUpdate(c.ctx, nullptr, &n, a.data(), int(a.size())) != 1 ||
            (len > 0 && EVP_DecryptUpdate(c.ctx, plain.data(), &n, cipher.data(), int(len)) != 1) ||
            EVP_CIPHER_CTX_ctrl(c.ctx, EVP_CTRL_GCM_SET_TAG, 16, tag) != 1 || EVP_DecryptFinal_ex(c.ctx, plain.data() + (len > 0 ? n : 0), &fin) != 1) {
            error = kChanged;
            return false;
        }
        if (!out.write(plain.data(), len)) {
            error = "The decrypted data could not be written.";
            return false;
        }
        done += len;
        if (tick && !tick(done)) {
            error = "Cancelled.";
            return false;
        }
        if (last) break;
        len = get_u32_le(length);
    }
    return true;
}

} // namespace

bool random_bytes(std::uint8_t *out, std::size_t count) { return RAND_bytes(out, int(count)) == 1; }

Header new_header()
{
    Header h;
    random_bytes(h.salt.data(), h.salt.size());
    random_bytes(h.prefix.data(), h.prefix.size());
    return h;
}

std::string sha256_hex(const std::string &bytes)
{
    Hash h;
    h.add(reinterpret_cast<const std::uint8_t *>(bytes.data()), bytes.size());
    return h.finish();
}

std::string sha256_file(const std::string &path, const Tick &tick, std::string &error)
{
    File f(open_file(path, false));
    if (!f) {
        error = "The file could not be opened.";
        return std::string();
    }
    Hash                      h;
    std::vector<std::uint8_t> buf(kChunkBytes);
    std::uint64_t             done = 0;
    for (;;) {
        const std::size_t n = std::fread(buf.data(), 1, buf.size(), f.get());
        if (n == 0) break;
        h.add(buf.data(), n);
        done += n;
        if (tick && !tick(done)) {
            error = "Cancelled.";
            return std::string();
        }
    }
    if (std::ferror(f.get())) {
        error = "The file could not be read.";
        return std::string();
    }
    return h.finish();
}

std::string password_for(const std::string &seed, const std::string &job_id)
{
    unsigned char out[32];
    unsigned int  len = 0;
    HMAC(EVP_sha256(), seed.data(), int(seed.size()), reinterpret_cast<const unsigned char *>(job_id.data()), job_id.size(), out, &len);
    return hex(out, len);
}

bool encrypt_bytes(const std::string &plain, const std::string &password, const Header &h, std::string &out, std::string &error)
{
    BytesSource in(plain);
    std::string result;
    BytesSink   sink(result);
    if (!encrypt_stream(in, sink, password, h, Tick(), error)) return false;
    out = std::move(result);
    return true;
}

bool decrypt_bytes(const std::string &cipher, const std::string &password, std::string &plain, std::string &error)
{
    BytesSource in(cipher);
    std::string result;
    BytesSink   sink(result);
    if (!decrypt_stream(in, sink, password, Tick(), error)) return false;
    plain = std::move(result);
    return true;
}

bool encrypt_to_parts(const std::string &input, const std::string &password, const std::string &folder, const std::string &base, std::uint64_t part_bytes,
                      const Header &h, Manifest &manifest, const Tick &tick, std::string &error)
{
    if (part_bytes == 0 || part_bytes >= kReleaseLimit) {
        error = "The part size is not allowed.";
        return false;
    }
    FileSource in({input});
    if (!File(open_file(input, false))) {
        error = "The file could not be opened.";
        return false;
    }
    PartSink out(folder, base, part_bytes);
    if (!encrypt_stream(in, out, password, h, tick, error) || !out.finish()) {
        if (error.empty()) error = "The encrypted data could not be written.";
        out.discard();
        return false;
    }
    manifest = out.manifest;
    return true;
}

bool decrypt_parts(const std::vector<std::string> &files, const std::string &password, const std::string &output, const Tick &tick, std::string &error)
{
    if (files.empty()) {
        error = "There are no parts.";
        return false;
    }
    FileSource in(files);
    FileSink   out;
    out.f.reset(open_file(output, true));
    if (!out.f) {
        error = "The output file could not be created.";
        return false;
    }
    bool ok = decrypt_stream(in, out, password, tick, error);
    if (ok && std::fflush(out.f.get()) != 0) {
        error = "The decrypted data could not be written.";
        ok    = false;
    }
    out.f.reset();
    if (!ok) remove_file(output);
    return ok;
}

bool load_or_create_seed(std::string &seed, std::string &error)
{
#ifdef _WIN32
    const wchar_t *target = L"BambuStudio/RemoteQuickPack/Seed";
    PCREDENTIALW   found  = nullptr;
    if (CredReadW(target, CRED_TYPE_GENERIC, 0, &found)) {
        seed.assign(reinterpret_cast<const char *>(found->CredentialBlob), found->CredentialBlobSize);
        CredFree(found);
        if (seed.size() == 32) return true;
        error = "The saved Remote Quick pack key is damaged.";
        return false;
    }
    if (GetLastError() != ERROR_NOT_FOUND) {
        error = "The Windows credential store could not be read.";
        return false;
    }
    std::string fresh(32, '\0');
    if (!random_bytes(reinterpret_cast<std::uint8_t *>(&fresh[0]), fresh.size())) {
        error = "No random bytes are available.";
        return false;
    }
    CREDENTIALW c{};
    c.Type               = CRED_TYPE_GENERIC;
    c.TargetName         = const_cast<wchar_t *>(target);
    c.CredentialBlobSize = DWORD(fresh.size());
    c.CredentialBlob     = reinterpret_cast<LPBYTE>(&fresh[0]);
    c.Persist            = CRED_PERSIST_LOCAL_MACHINE;
    c.UserName           = const_cast<wchar_t *>(L"BambuStudio");
    if (!CredWriteW(&c, 0)) {
        error = "The Windows credential store could not be written.";
        return false;
    }
    seed = fresh;
    return true;
#else
    (void) seed;
    error = "Remote Quick pack keeps its key in the Windows credential store.";
    return false;
#endif
}

}}} // namespace Slic3r::GUI::RemoteQuickPack
