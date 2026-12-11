// The glass HTML pages: the bridge's rules, the page's own search, and the kit
// stylesheet the pages load staying the same as design/bambu-studio-glass.
//
// 1. Compiles and runs tests/glass_bridge_test.cpp.
// 2. Loads resources/web/glass/glass-host.js in Node and checks its matcher.
// 3. Checks the shipped kit stylesheet is byte for byte the design copy, and
//    that every page loads only files from its own folder and the app's fonts.
import assert from 'node:assert/strict';
import {mkdtempSync, readFileSync, readdirSync} from 'node:fs';
import {spawnSync} from 'node:child_process';
import {createRequire} from 'node:module';
import {tmpdir} from 'node:os';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
import {compileFixture} from './native_fixture_compiler.mjs';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const read = (rel) => readFileSync(path.join(root, rel), 'utf8');

const output = mkdtempSync(path.join(tmpdir(), 'bambustudio-glass-bridge-'));
const exe = path.join(output, 'fixture.exe');
const compile = compileFixture({source: path.join(root, 'tests/glass_bridge_test.cpp'), exe, cwd: output, include: [root, path.join(root, 'src')]});
if (compile.error) throw compile.error;
if (compile.status !== 0) process.exit(compile.status ?? 1);
const run = spawnSync(exe, [], {cwd: output, stdio: 'inherit'});
if (run.error) throw run.error;
if (run.status !== 0) process.exit(run.status ?? 1);

const require = createRequire(import.meta.url);
const host = require(path.join(root, 'resources/web/glass/glass-host.js'));
const plain = host.matcher('disk', false);
assert.equal(plain.ok, true);
assert.equal(plain.test('Virtual DISKS'), true);
assert.equal(plain.test('Base64'), false);
const regex = host.matcher('^v.*s$', true);
assert.equal(regex.test('virtual disks'), true);
assert.equal(regex.test('a virtual disk'), false);
const broken = host.matcher('(', true);
assert.equal(broken.ok, false);
assert.equal(broken.test('anything'), false);
assert.equal(host.matcher('', false).test('x'), true);
assert.equal(host.format('Tools found: %d', 3), 'Tools found: 3');
assert.equal(host.glyph(0xF80E), String.fromCodePoint(0xF80E));
assert.equal(host.glyph(-1), '');

assert.equal(read('resources/web/glass/bambu-studio-glass.css'), read('design/bambu-studio-glass/bambu-studio-glass.css'),
  'resources/web/glass/bambu-studio-glass.css must be a copy of design/bambu-studio-glass/bambu-studio-glass.css');

for (const file of readdirSync(path.join(root, 'resources/web/glass')).filter((f) => f.endsWith('.html'))) {
  const html = read('resources/web/glass/' + file);
  for (const [, ref] of html.matchAll(/(?:src|href)="([^"]+)"/g))
    assert.match(ref, /^[a-z0-9-]+\.(css|js)$/, `${file} loads ${ref}`);
  assert.doesNotMatch(html, /maximum-scale|user-scalable|\son[a-z]+="|style="|<script>/i, file);
  assert.match(html, /<html lang=/, file);
}
for (const file of readdirSync(path.join(root, 'resources/web/glass')).filter((f) => f.endsWith('.js'))) {
  const js = read('resources/web/glass/' + file);
  assert.doesNotMatch(js, /\.style\b|innerHTML|insertAdjacentHTML|eval\(|new Function|fetch\(|XMLHttpRequest/, file);
}
console.log('glass pages: all checks passed');
