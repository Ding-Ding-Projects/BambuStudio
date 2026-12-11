// Compiles and runs tests/remote_quick_pack_test.cpp, the standalone
// assertions for src/slic3r/GUI/RemoteQuickPack/RemotePackPlan.cpp, with MSVC on
// Windows and $CXX (or c++) elsewhere.
import {mkdtempSync, readFileSync, writeFileSync} from 'node:fs';
import {spawnSync} from 'node:child_process';
import {tmpdir} from 'node:os';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
import {compileFixture} from './native_fixture_compiler.mjs';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const output = mkdtempSync(path.join(tmpdir(), 'bambustudio-remote-quick-pack-'));
const source = path.join(output, 'fixture.cpp');
writeFileSync(source, readFileSync(path.join(root, 'tests/remote_quick_pack_test.cpp'), 'utf8'));
const exe = path.join(output, 'fixture.exe');
const compile = compileFixture({source, exe, cwd: output, include: [root, path.join(root, 'src')]});
if (compile.error) throw compile.error;
if (compile.status !== 0) process.exit(compile.status ?? 1);
// With a folder argument the fixture also writes the repository's files there.
const args = process.argv[2] ? ['--write-scripts', path.resolve(process.argv[2])] : [];
const run = spawnSync(exe, args, {cwd: output, stdio: 'inherit'});
if (run.error) throw run.error;
process.exit(run.status ?? 1);
