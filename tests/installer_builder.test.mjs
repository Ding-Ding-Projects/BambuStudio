// Compiles and runs tests/installer_builder_test.cpp, the standalone
// assertions for src/slic3r/GUI/InstallerBuilder/InstallerPlan.cpp, with MSVC on
// Windows and $CXX (or c++) elsewhere.
import {mkdtempSync, readFileSync, writeFileSync} from 'node:fs';
import {spawnSync} from 'node:child_process';
import {tmpdir} from 'node:os';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
import {compileFixture} from './native_fixture_compiler.mjs';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const output = mkdtempSync(path.join(tmpdir(), 'bambustudio-installer-builder-'));
const source = path.join(output, 'fixture.cpp');
writeFileSync(source, readFileSync(path.join(root, 'tests/installer_builder_test.cpp'), 'utf8'));
const exe = path.join(output, 'fixture.exe');
const compile = compileFixture({source, exe, cwd: output, include: [root, path.join(root, 'src')]});
if (compile.error) throw compile.error;
if (compile.status !== 0) process.exit(compile.status ?? 1);
const run = spawnSync(exe, [], {cwd: output, stdio: 'inherit'});
if (run.error) throw run.error;
process.exit(run.status ?? 1);
