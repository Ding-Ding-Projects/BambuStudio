import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';

const read = name => readFileSync(new URL('../../src/slic3r/GUI/' + name, import.meta.url), 'utf8');

test('the missing editor can be saved and used without leaving the command', () => {
    const frame = read('MainFrame.cpp');
    const start = frame.indexOf('feature_command("external-editor"');
    const end = frame.indexOf('open_in_external_editor(editor_exe', start);
    assert.ok(start >= 0 && end > start);
    const command = frame.slice(start, end);
    const preferences = read('Preferences.cpp');
    for (const key of ['external_editor', 'external_editor_path']) {
        assert.ok(preferences.includes('"' + key + '"'));
        assert.ok(command.includes('cfg->set("' + key + '"'));
        assert.ok(command.includes('cfg->get("' + key + '")'));
    }
    assert.match(command, /new wxFilePickerCtrl/);
    assert.match(command, /!selected\.FileExists\(\)[\s\S]*?return;[\s\S]*?cfg->set/);
    assert.match(command, /cfg->save\(\);[\s\S]*?setup\.EndModal\(wxID_OK\)/);
    assert.match(command, /if \(setup\.ShowModal\(\) != wxID_OK\) return;/);
});
