// The network plug-in installs by itself, with a notice that never blocks.
//
// 1. Compiles and runs tests/network_plugin_auto_install_test.cpp (the rules).
// 2. Checks the wiring in the app: every place that used to ask for a click
//    goes through NetworkPluginInstaller first, the background install uses the
//    app's own download and install code, the texts match the rules' English,
//    and the setting can turn it all off.
import assert from 'node:assert/strict';
import {mkdtempSync, readFileSync} from 'node:fs';
import {spawnSync} from 'node:child_process';
import {tmpdir} from 'node:os';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
import {compileFixture} from './native_fixture_compiler.mjs';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const read = (rel) => readFileSync(path.join(root, rel), 'utf8');

const output = mkdtempSync(path.join(tmpdir(), 'bambustudio-plugin-auto-'));
const exe = path.join(output, 'fixture.exe');
const compile = compileFixture({source: path.join(root, 'tests/network_plugin_auto_install_test.cpp'), exe, cwd: output, include: [root, path.join(root, 'src')]});
if (compile.error) throw compile.error;
if (compile.status !== 0) process.exit(compile.status ?? 1);
const run = spawnSync(exe, [], {cwd: output, stdio: 'inherit'});
if (run.error) throw run.error;
if (run.status !== 0) process.exit(run.status ?? 1);

const installer = read('src/slic3r/GUI/NetworkPlugin/NetworkPluginInstaller.cpp');
const rules = read('src/slic3r/GUI/NetworkPlugin/PluginAutoInstall.cpp');
const app = read('src/slic3r/GUI/GUI_App.cpp');
const mainframe = read('src/slic3r/GUI/MainFrame.cpp');
const plater = read('src/slic3r/GUI/Plater.cpp');
const prefs = read('src/slic3r/GUI/Preferences.cpp');
const palette = read('src/slic3r/GUI/CommandPaletteIndex.cpp');
const config = read('src/libslic3r/AppConfig.cpp');

// Same download and unpacking code as the old dialog; nothing fetched elsewhere.
assert.match(installer, /wxGetApp\(\)\.download_plugin\(/);
assert.match(installer, /wxGetApp\(\)\.install_plugin\(/);
assert.doesNotMatch(installer, /Http::get|curl|https?:\/\//);
// No modal anywhere in the background path.
assert.doesNotMatch(installer, /ShowModal|wxMessageBox|MessageDialog/);
// Each notice text is the rules' English, so translators see one string.
for (const text of rules.matchAll(/return "([^"]+)";/g)) assert.ok(installer.includes(`_u8L("${text[1]}")`), text[1]);

// Every old prompt goes through the installer first.
assert.match(app, /void GUI_App::ShowDownNetPluginDlg\(bool post_login\)\n\{\n    if \(NetworkPluginInstaller::automatic\(\)\) \{\n        NetworkPluginInstaller::request\(true, post_login\);/);
assert.match(app, /homepage_need_networkplugin[\s\S]{0,200}NetworkPluginInstaller::automatic\(\)[\s\S]{0,200}request\(true, true\)/);
assert.match(app, /m_networking_need_update && NetworkPluginInstaller::automatic\(\)[\s\S]{0,200}request\(false\)/);
assert.match(app, /NetworkPluginInstaller::shutdown\(\);/);
assert.match(mainframe, /NetworkPluginInstaller::automatic\(\) && NetworkPluginInstaller::request\(true\)\)\n\s+return;/);
assert.match(plater, /show_install_plugin_hint\(wxCommandEvent &event\)\n\{[\s\S]{0,200}NetworkPluginInstaller::request\(false\)/);
assert.match(plater, /update_plugin_when_launch\(wxCommandEvent &event\)\n\{\n    if \(NetworkPluginInstaller::automatic\(\)\)/);

// The switch: a Preferences row, a palette entry, on by default, and reset.
assert.match(prefs, /"network_plugin_auto_install"\);/);
assert.match(prefs, /"auto_update",\n\s+"network_plugin_auto_install",/);
assert.match(palette, /\{"network_plugin_auto_install", L\("Install the network plug-in automatically"\)/);
assert.match(config, /set_bool\("network_plugin_auto_install", true\);/);

console.log('network plug-in wiring: all checks passed');
