// SearchField (src/slic3r/GUI/Widgets/SearchField.hpp) is declared in the
// global namespace. A forward declaration inside namespace Slic3r or GUI
// makes a second, never-defined Slic3r::GUI::SearchField, and every file that
// includes that header then fails to compile. Keep forward declarations at
// file scope.
import assert from 'node:assert/strict';
import { readFileSync, readdirSync, statSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const guiDir = path.join(root, 'src/slic3r/GUI');

function* walk(dir) {
  for (const name of readdirSync(dir)) {
    const full = path.join(dir, name);
    if (statSync(full).isDirectory()) yield* walk(full);
    else if (/\.(hpp|h|cpp)$/.test(name)) yield full;
  }
}

// Track brace depth of open namespace blocks, ignoring comments and strings.
function forwardDeclsInsideNamespace(text) {
  const src = text
    .replace(/\/\*[\s\S]*?\*\//g, m => m.replace(/[^\n]/g, ' '))
    .replace(/\/\/[^\n]*/g, '')
    .replace(/"(?:\\.|[^"\\\n])*"/g, '""')
    .replace(/'(?:\\.|[^'\\\n])*'/g, "''");
  const stack = [];
  let pendingNamespace = false;
  const hits = [];
  const re = /\bnamespace\s+[A-Za-z_][\w:]*\s*(?=\{)|\{|\}|\bclass\s+SearchField\s*;/g;
  let m;
  while ((m = re.exec(src))) {
    const tok = m[0];
    if (tok.startsWith('namespace')) pendingNamespace = true;
    else if (tok === '{') { stack.push(pendingNamespace); pendingNamespace = false; }
    else if (tok === '}') stack.pop();
    else if (stack.some(Boolean)) hits.push(src.slice(0, m.index).split('\n').length);
  }
  return hits;
}

const bad = [];
for (const file of walk(guiDir)) {
  const lines = forwardDeclsInsideNamespace(readFileSync(file, 'utf8'));
  for (const line of lines) bad.push(`${path.relative(root, file)}:${line}`);
}
assert.deepEqual(bad, [], `SearchField forward-declared inside a namespace:\n${bad.join('\n')}`);

// The case that broke the Windows build stays fixed.
const ams = readFileSync(path.join(guiDir, 'AmsMappingPopup.hpp'), 'utf8');
assert.ok(ams.indexOf('class SearchField;') < ams.indexOf('namespace Slic3r'));

// The checker itself catches a namespaced declaration.
assert.deepEqual(forwardDeclsInsideNamespace('namespace Slic3r {\nnamespace GUI {\nclass SearchField;\n}}'), [3]);
assert.deepEqual(forwardDeclsInsideNamespace('class SearchField;\nnamespace Slic3r {\n}'), []);

console.log('SearchField forward declarations: all at file scope');
