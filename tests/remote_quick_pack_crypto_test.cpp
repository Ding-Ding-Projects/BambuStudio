// Standalone assertions for src/slic3r/GUI/RemoteQuickPack/RemotePackCrypto.cpp:
// a fixed PKGCM01 vector (the runner's PowerShell must give the same bytes,
// see tests/remote_quick_pack_crypto.ps1), round trips, every kind of damage,
// parts across part boundaries and the job password. Compiled with OpenSSL
// and run by tests/remote_quick_pack_crypto.test.mjs.
#include "src/slic3r/GUI/VirtualDisks/DiskImage.cpp"
#include "src/slic3r/GUI/VirtualDisks/DiskPlan.cpp"
#include "src/slic3r/GUI/RemoteQuickPack/RemotePackPlan.cpp"
#include "src/slic3r/GUI/RemoteQuickPack/RemotePackCrypto.cpp"

#include <cstdio>
#include <fstream>

using namespace Slic3r::GUI::RemoteQuickPack;

static int failures = 0;
#define CHECK(cond)                                                                                  \
    do {                                                                                             \
        if (!(cond)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); ++failures; }      \
    } while (0)

static Header vector_header()
{
    Header h;
    for (int i = 0; i < 16; ++i) h.salt[i] = std::uint8_t(i);
    for (int i = 0; i < 8; ++i) h.prefix[i] = std::uint8_t(0xa0 + i);
    h.iterations = 1000;
    h.chunk      = 16;
    return h;
}

static std::string to_hex(const std::string &s) { return hex(reinterpret_cast<const std::uint8_t *>(s.data()), s.size()); }

static void write_file(const std::string &path, const std::string &bytes)
{
    std::ofstream f(path, std::ios::binary);
    f << bytes;
}
static std::string read_file(const std::string &path)
{
    std::ifstream f(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(f), {});
}

// Fixed vector shared with the PowerShell test.
static const char *kVectorPlain = "The quick brown fox jumps over the lazy dog";
#include "remote_quick_pack_vector.inc"

int main(int argc, char **argv)
{
    const std::string folder = argc > 1 ? argv[1] : ".";
    std::string       error;

    // The fixed vector.
    std::string cipher;
    CHECK(encrypt_bytes(kVectorPlain, "pw", vector_header(), cipher, error));
    if (argc > 2 && std::string(argv[2]) == "--print-vector") std::printf("%s\n%s\n", to_hex(cipher).c_str(), sha256_hex(cipher).c_str());
    CHECK(cipher.size() == encrypted_size(43, 16));
    CHECK(to_hex(cipher) == kVectorHex);
    std::string plain;
    CHECK(decrypt_bytes(cipher, "pw", plain, error) && plain == kVectorPlain);

    // Damage.
    CHECK(!decrypt_bytes(cipher, "wrong", plain, error) && error == kChanged);
    for (std::size_t at : {std::size_t(8), std::size_t(30), std::size_t(45), cipher.size() - 1}) {
        std::string bad = cipher;
        bad[at] ^= 1;
        CHECK(!decrypt_bytes(bad, "pw", plain, error));
    }
    CHECK(!decrypt_bytes(cipher.substr(0, cipher.size() - 36), "pw", plain, error)); // last record dropped
    CHECK(!decrypt_bytes(cipher.substr(0, cipher.size() - 1), "pw", plain, error));
    CHECK(!decrypt_bytes(cipher + "x", "pw", plain, error));
    {
        // Two whole records swapped: same lengths, wrong order.
        std::string swapped = cipher;
        const std::size_t r = 4 + 16 + 16;
        swapped.replace(40, r, cipher.substr(40 + r, r));
        swapped.replace(40 + r, r, cipher.substr(40, r));
        CHECK(!decrypt_bytes(swapped, "pw", plain, error) && error == kChanged);
    }
    CHECK(!decrypt_bytes("NOTPACK\n" + cipher.substr(8), "pw", plain, error));

    // Edge sizes, with the default and a small chunk.
    for (std::size_t n : {std::size_t(0), std::size_t(1), std::size_t(16), std::size_t(17), std::size_t(32), std::size_t(1000)}) {
        std::string data(n, '\0');
        for (std::size_t i = 0; i < n; ++i) data[i] = char(i * 7 + 3);
        Header h = vector_header();
        CHECK(encrypt_bytes(data, "pw", h, cipher, error));
        CHECK(cipher.size() == encrypted_size(n, 16));
        CHECK(decrypt_bytes(cipher, "pw", plain, error) && plain == data);
    }
    CHECK(!encrypt_bytes("x", "pw", Header{{}, {}, 10, 16}, cipher, error));

    // Files and parts.
    {
        std::string data(5000, '\0');
        for (std::size_t i = 0; i < data.size(); ++i) data[i] = char((i * 31) ^ (i >> 3));
        const std::string input = folder + "/in.bin";
        write_file(input, data);
        Header        h        = vector_header();
        h.chunk                = 256;
        Manifest      manifest;
        std::uint64_t last_tick = 0;
        CHECK(encrypt_to_parts(input, "pw", folder, "part", 1000, h, manifest, [&](std::uint64_t d) { last_tick = d; return true; }, error));
        CHECK(last_tick == data.size());
        CHECK(manifest.total == encrypted_size(data.size(), 256));
        CHECK(manifest.parts.size() == std::size_t(part_count(manifest.total, 1000)));
        CHECK(manifest.parts[0].name == "part.001" && manifest.parts[0].size == 1000);
        std::vector<std::string> files;
        std::string              joined;
        std::vector<Part>        found;
        for (const Part &p : manifest.parts) {
            files.push_back(folder + "/" + p.name);
            const std::string bytes = read_file(files.back());
            CHECK(bytes.size() == p.size && sha256_hex(bytes) == p.sha256);
            found.push_back({p.name, bytes.size(), sha256_hex(bytes)});
            joined += bytes;
        }
        CHECK(sha256_hex(joined) == manifest.sha256);
        CHECK(check_parts(manifest, found).empty());
        Manifest back;
        CHECK(parse_manifest(manifest_json(manifest), back, error) && back.parts.size() == manifest.parts.size());
        CHECK(sha256_file(input, Tick(), error) == sha256_hex(data));

        const std::string output = folder + "/out.bin";
        CHECK(decrypt_parts(files, "pw", output, Tick(), error));
        CHECK(read_file(output) == data);

        // A part left out, or two swapped, fails and leaves no output behind.
        std::vector<std::string> missing = files;
        missing.erase(missing.begin() + 1);
        CHECK(!decrypt_parts(missing, "pw", output, Tick(), error));
        CHECK(!std::ifstream(output).good());
        std::vector<std::string> swapped = files;
        std::swap(swapped[1], swapped[2]);
        CHECK(!decrypt_parts(swapped, "pw", output, Tick(), error));
        CHECK(!decrypt_parts(files, "wrong", output, Tick(), error));
        CHECK(!decrypt_parts({}, "pw", output, Tick(), error));

        // Cancelling stops and removes what was written.
        Manifest none;
        CHECK(!encrypt_to_parts(input, "pw", folder, "cancelled", 1000, h, none, [](std::uint64_t d) { return d < 1000; }, error) && error == "Cancelled.");
        CHECK(!std::ifstream(folder + "/cancelled.001").good());
        CHECK(!encrypt_to_parts(folder + "/does-not-exist", "pw", folder, "x", 1000, h, none, Tick(), error));
        CHECK(!encrypt_to_parts(input, "pw", folder, "x", kReleaseLimit, h, none, Tick(), error));
    }

    // The job password.
    {
        const std::string seed(32, '\x01');
        const std::string a = password_for(seed, std::string(32, 'a'));
        CHECK(a.size() == 64);
        CHECK(a == password_for(seed, std::string(32, 'a')));
        CHECK(a != password_for(seed, std::string(32, 'b')));
        CHECK(a != password_for(std::string(32, '\x02'), std::string(32, 'a')));
        // RFC 4231 test case 2.
        CHECK(password_for("Jefe", "what do ya want for nothing?") == "5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843");
        const Header r1 = new_header(), r2 = new_header();
        CHECK(r1.salt != r2.salt);
    }
    CHECK(sha256_hex("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");

    if (failures == 0) std::printf("remote quick pack crypto: all checks passed\n");
    return failures == 0 ? 0 : 1;
}
