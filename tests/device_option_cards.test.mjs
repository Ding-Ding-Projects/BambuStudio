// Source contracts for the Device page option cards, the door monitor password and the cool
// down that the monitor can run.
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';

const read = (path) => readFileSync(new URL(`../src/slic3r/GUI/${path}`, import.meta.url), 'utf8').replace(/\r\n/g, '\n');
const sources = {
  panel: read('StatusPanel.cpp'),
  card: read('DoorChime/DoorChimeCard.cpp'),
  setup: read('DoorChime/DoorMonitorSetup.cpp'),
  cooldown: read('PrintCooldown/PrintCooldownService.cpp'),
};

const checks = {
  cardsSitInTheWideColumn: ['panel', (text) => {
    assert.match(text, /m_monitoring_sizer->Add\(m_project_task_panel[\s\S]{0,500}?m_monitoring_sizer->Add\(new DoorChimeCard\(this\), 0, wxEXPAND, 0\);[\s\S]{0,200}?m_monitoring_sizer->Add\(new PrintCooldownCard\(this\), 0, wxEXPAND, 0\);/);
    assert.doesNotMatch(text, /bSizer_control->Add\(new (?:DoorChimeCard|PrintCooldownCard)/);
  }],
  passwordCanBeChosen: ['card', (text) => {
    assert.match(text, /m_monitor_new_password = new TextInput\([^;]*wxTE_PASSWORD\);/);
    assert.match(text, /if \(typed\.length\(\) < 8\)/);
    assert.match(text, /result\.error == DoorMonitor::Error::None && result\.password_set\)\s*set_config_value\(DoorMonitor::PASSWORD_KEY, password\);/);
    assert.match(text, /if \(password\.empty\(\)\) \{\s*set_monitor_status\(/, 'Copy password never does nothing silently');
  }],
  replacementIsExplicit: ['setup', (text) => {
    assert.match(text, /provision\(ssh, \{\{"password", password\}, \{"replacePassword", true\}\}, result\);/);
    assert.equal((text.match(/replacePassword/g) || []).length, 1, 'setup itself never replaces a password');
    assert.match(text, /body\["cooldown"\] = \{\{"enabled", request\.cooldown_enabled\}\};/);
  }],
  oneSideRunsTheFans: ['cooldown', (text) => {
    assert.match(text, /enabled\(\) && !fan_control_blocked\(\) && !run_by_monitor\(obj->get_dev_id\(\)\)/);
    assert.match(text, /config\(\)->set\(DoorMonitor::COOLDOWN_SERIAL_KEY, ""\);\s*s_monitor_unreachable = true;/,
      'an unreachable monitor hands the cool down back');
  }],
};

for (const [name, [subject, check]] of Object.entries(checks))
  test(name, () => check(sources[subject]));

test('each check fails on a broken copy', () => {
  const broken = {
    cardsSitInTheWideColumn: ['m_monitoring_sizer->Add(new PrintCooldownCard(this), 0, wxEXPAND, 0);', ''],
    passwordCanBeChosen: ['if (typed.length() < 8)', 'if (typed.empty())'],
    replacementIsExplicit: ['{"replacePassword", true}', '{"replacePassword", false}'],
    oneSideRunsTheFans: ['&& !run_by_monitor(obj->get_dev_id())', ''],
  };
  for (const [name, [from, to]] of Object.entries(broken)) {
    const [subject, check] = checks[name];
    assert.ok(sources[subject].includes(from), `${name}: ${from}`);
    assert.throws(() => check(sources[subject].replace(from, to)), name);
  }
});
