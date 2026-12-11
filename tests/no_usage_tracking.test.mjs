// The User Experience Improvement Program is removed: the app sends no usage
// data. Every track_* call stops in NetworkAgent before the network plug-in,
// tracking is switched off in the plug-in, and nothing can turn it back on.
import assert from 'node:assert/strict';
import {readFileSync, readdirSync, statSync} from 'node:fs';
import path from 'node:path';
import {fileURLToPath} from 'node:url';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const read = (rel) => readFileSync(path.join(root, rel), 'utf8');

const agent = read('src/slic3r/Utils/NetworkAgent.cpp');
const body = (name) => {
  const start = agent.indexOf(`int NetworkAgent::${name}(`);
  assert.ok(start >= 0, name);
  const open = agent.indexOf('{', start);
  let depth = 0;
  for (let i = open; i < agent.length; i++) {
    if (agent[i] === '{') depth++;
    if (agent[i] === '}' && --depth === 0) return agent.slice(open, i + 1);
  }
  throw new Error(name);
};

for (const name of ['track_event', 'track_header', 'track_update_property', 'track_get_property'])
  assert.equal(body(name).replace(/\s+/g, ''), '{return0;}', `${name} must not reach the plug-in`);
const enable = body('track_enable');
assert.match(enable, /enable_track = false;/);
assert.match(enable, /track_enable_ptr\(network_agent, false\)/);
assert.doesNotMatch(enable, /track_enable_ptr\(network_agent, enable\)/);

// Nothing in the app asks for tracking or reports the program's consent.
const walk = (dir, out = []) => {
  for (const name of readdirSync(dir)) {
    const full = path.join(dir, name);
    if (statSync(full).isDirectory()) walk(full, out);
    else if (/\.(cpp|hpp|h|mm)$/.test(name)) out.push(full);
  }
  return out;
};
for (const file of walk(path.join(root, 'src/slic3r'))) {
  const text = readFileSync(file, 'utf8');
  const rel = path.relative(root, file);
  assert.doesNotMatch(text, /track_enable\(\s*true\s*\)/, `${rel} turns tracking on`);
  assert.doesNotMatch(text, /report_consent_common\([^;]*studio_improvement_policy_enable/, `${rel} reports the program's consent`);
}

const app = read('src/slic3r/GUI/GUI_App.cpp');
const check = app.slice(app.indexOf('void GUI_App::check_track_enable()'), app.indexOf('void GUI_App::on_user_login('));
assert.match(check, /track_enable\(false\)/);
assert.doesNotMatch(check, /track_header|track_event|"privacyuse", true/);
assert.doesNotMatch(app, /set\("firstguide", "privacyuse", true\)/);

console.log('no usage tracking: all checks passed');

// The program's opt-in is gone everywhere: no Preferences row, no palette
// entry, no first-run page, no terms dialog, no notice when binding a printer.
const prefs = read('src/slic3r/GUI/Preferences.cpp');
assert.doesNotMatch(prefs, /User Experience Improvement Program|"privacyuse"|UxProgramTermsDialog/);
assert.doesNotMatch(read('src/slic3r/GUI/CommandPaletteIndex.cpp'), /"privacyuse"/);
const guide = read('src/slic3r/GUI/WebGuideDialog.cpp');
assert.doesNotMatch(guide, /user_private_choice|show_ux_program_terms|UxProgramTermsDialog|"privacyuse"/);
assert.doesNotMatch(read('src/slic3r/CMakeLists.txt'), /UxProgramTermsDialog/);
const bind = read('src/slic3r/GUI/BindDialog.cpp');
assert.doesNotMatch(bind, /User Experience Improvement/);
assert.match(bind, /m_bind_job->set_improved\(false\);/);
assert.doesNotMatch(bind, /set_improved\(m_/);
for (const page of ['3', '31', '32'])
  assert.throws(() => statSync(path.join(root, 'resources/web/guide', page)), `guide page ${page} must be removed`);

// The terms of use stay at first start: agreeing still goes through the terms
// page and is still reported, before the printer pages.
const terms = read('resources/web/guide/terms/terms.js');
assert.match(terms, /function Agree\(\)[\s\S]*?SendClauseChoice\('agree'\);[\s\S]*?RequestProfile\(\);/);
assert.match(guide, /"studio_guide_terms_of_use_enable", "TOU"/);
assert.match(read('resources/web/guide/12/funny-disclosure.js'), /'\.\.\/terms\/index\.html'/);

console.log('no usage tracking opt-in, terms kept: all checks passed');
