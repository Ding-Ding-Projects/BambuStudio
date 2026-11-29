// Source contracts for the default model file associations on Windows.
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';

const read = (path) => readFileSync(new URL(`../${path}`, import.meta.url), 'utf8').replace(/\r\n/g, '\n');
const config = read('src/libslic3r/AppConfig.cpp');
const app = read('src/slic3r/GUI/GUI_App.cpp');
const preferences = read('src/slic3r/GUI/Preferences.cpp');
const launcher = read('src/BambuStudio_app_msvc.cpp');
const between = (text, from, to) => {
  const start = text.indexOf(from);
  assert.ok(start >= 0, from);
  const end = text.indexOf(to, start + from.length);
  assert.ok(end > start, to);
  return text.slice(start, end);
};

const checks = {
  defaults(source) {
    for (const key of ['associate_3mf', 'associate_stl', 'associate_step'])
      assert.match(source, new RegExp(`if \\(get\\("${key}"\\)\\.empty\\(\\)\\)\\s*set_bool\\("${key}", true\\);`), key);
    const load = between(source, 'std::string AppConfig::load()', 'this->set_defaults();');
    assert.match(load, /const auto app = j\.find\("app"\);\s*if \(app == j\.end\(\) \|\| !app->contains\(MODEL_ASSOCIATIONS_DEFAULT_KEY\)\)\s*for \(const char \*key : \{"associate_3mf", "associate_stl", "associate_step"\}\)\s*set_bool\(key, true\);/,
      'an older settings file takes the new default once, judged by the file itself');
  },
  installedOnly(source) {
    const enabled = between(source, 'void GUI_App::associate_enabled_model_files()', 'void GUI_App::associate_files(');
    assert.match(enabled, /if \(!squirrel_update_exe\(update_exe\)\)\s*return;/);
    for (const extension of ['3mf', 'stl', 'step', 'stp'])
      assert.ok(enabled.includes(`associate_files(L"${extension}");`), extension);
    assert.equal((source.match(/associate_enabled_model_files\(\);/g) || []).length, 2, 'at start and after Preferences');
    assert.equal((source.match(/associate_files\(L"3mf"\);/g) || []).length, 1, 'no ungated automatic registration');
  },
  stablePath(source) {
    const path = between(source, 'static std::wstring association_executable_path()', 'void GUI_App::associate_enabled_model_files()');
    assert.match(path, /update_exe\.parent_path\(\) \/ executable\.filename\(\)/);
    for (const method of ['void GUI_App::associate_files(', 'void GUI_App::disassociate_files('])
      assert.match(source.slice(source.indexOf(method), source.indexOf(method) + 260), /app_path = association_executable_path\(\);/, method);
  },
  bothStepExtensions(source) {
    const step = between(source, 'if (param == "associate_step") {', '#endif // __WXMSW__');
    for (const call of ['.associate_files(L"step")', '.associate_files(L"stp")', '.disassociate_files(L"step")', '.disassociate_files(L"stp")'])
      assert.ok(step.includes(call), call);
  },
  uninstall(source) {
    const remove = between(source, 'static void remove_squirrel_file_associations(', 'static int handle_squirrel_event(');
    assert.match(remove, /if \(ours\.empty\(\) \|\| registered\.find\(ours\) == std::wstring::npos\)\s*return;/, 'another copy is left alone');
    assert.match(source, /if \(uninstall\) \{\s*remove_squirrel_file_associations\(root\);/);
  },
};

const subjects = { defaults: config, installedOnly: app, stablePath: app, bothStepExtensions: preferences, uninstall: launcher };

for (const [name, check] of Object.entries(checks))
  test(name, () => check(subjects[name]));

test('each check fails on a broken copy', () => {
  const broken = [
    ['defaults', 'set_bool("associate_stl", true);', 'set_bool("associate_stl", false);'],
    ['defaults', '!app->contains(MODEL_ASSOCIATIONS_DEFAULT_KEY)', 'false'],
    ['installedOnly', 'if (!squirrel_update_exe(update_exe))\n        return;\n    if (app_config', 'if (app_config'],
    ['stablePath', 'const std::wstring app_path = association_executable_path();', 'const std::wstring app_path = current_executable_path().wstring();'],
    ['bothStepExtensions', 'wxGetApp().associate_files(L"stp");', ''],
    ['uninstall', 'remove_squirrel_file_associations(root);\n', ''],
  ];
  for (const [name, from, to] of broken) {
    assert.ok(subjects[name].includes(from), `${name}: ${from}`);
    assert.throws(() => checks[name](subjects[name].replace(from, to)), `${name} must reject ${from}`);
  }
});
