// Compiles and runs tests/remote_quick_pack_crypto_test.cpp, the standalone
// assertions for src/slic3r/GUI/RemoteQuickPack/RemotePackCrypto.cpp, with
// $CXX (or c++) and OpenSSL's libcrypto. Windows checks the same format from
// the runner's side with tests/remote_quick_pack_crypto.ps1.
import {mkdtempSync} from 'node:fs';
import {spawnSync} from 'node:child_process';
import {tmpdir} from 'node:os';
import path from 'node:path';
import {fileURLToPath} from 'node:url';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
if (process.platform === 'win32') {
  console.error('This suite links libcrypto with $CXX; run it on Linux or macOS.');
  process.exit(1);
}
const output = mkdtempSync(path.join(tmpdir(), 'bambustudio-remote-quick-pack-crypto-'));
const exe = path.join(output, 'fixture');
const compile = spawnSync(process.env.CXX || 'c++', ['-std=c++17', '-Wall', '-Wextra', '-Wno-deprecated-declarations',
  '-I' + root, '-I' + path.join(root, 'src'), '-I' + path.join(root, 'tests'),
  path.join(root, 'tests/remote_quick_pack_crypto_test.cpp'), '-o', exe, '-lcrypto'], {cwd: output, stdio: 'inherit'});
if (compile.error) throw compile.error;
if (compile.status !== 0) process.exit(compile.status ?? 1);
const run = spawnSync(exe, [output], {cwd: output, stdio: 'inherit'});
if (run.error) throw run.error;
process.exit(run.status ?? 1);
