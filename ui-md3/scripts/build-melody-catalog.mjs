import { readFile } from 'node:fs/promises';

const directory = new URL('../../src/libslic3r/GCode/', import.meta.url);

// Only the literal aggregate declarations are accepted. Unknown C++ syntax
// stops composition rather than silently dropping a tune or its metadata.
async function rows(source, table) {
  const start = source.indexOf('> ' + table + '{');
  const end = source.indexOf('};', start);
  if (start < 0 || end < 0) throw new Error('Missing melody table ' + table);
  let body = source.slice(source.indexOf('{', start) + 1, end);
  for (const match of [...body.matchAll(/^\s*#include "([\w]+\.inc)"\s*$/gm)]) {
    body = body.replace(match[0], await readFile(new URL(match[1], directory), 'utf8'));
  }
  const tokens = body.match(/"(?:\\.|[^"\\])*"|\/\/[^\n]*|\s+|true\b|false\b|\d+|L\b|./gs) || [];
  let json = '';
  for (const token of tokens) {
    if (/^\s|^\/\//.test(token) || ['L', '(', ')'].includes(token)) continue;
    if (token === '{') json += '[';
    else if (token === '}') json += ']';
    else json += token;
  }
  return JSON.parse('[' + json.replace(/,$/, '') + ']');
}

export async function buildMelodyCatalog() {
  const source = await readFile(new URL('PrintMelodyCatalog.cpp', directory), 'utf8');
  const po = await readFile(new URL('../../bbl/i18n/yue_HK/BambuStudio_yue_HK.po', import.meta.url), 'utf8');
  const translations = new Map();
  for (const match of po.matchAll(/^msgid ("(?:[^"\\]|\\.)*")\r?\nmsgstr ("(?:[^"\\]|\\.)*")/gm))
    translations.set(JSON.parse(match[1]), JSON.parse(match[2]));
  const translate = (name) => {
    const label = translations.get(name);
    if (!label) throw new Error('Missing Cantonese melody label: ' + name);
    return label;
  };
  const stages = (await rows(source, 'phases')).map(([id, name]) => ({ id, name, nameYue: translate(name) }));
  const tunes = (await rows(source, 'melodies')).filter(([id]) => id !== 'silent')
    .map(([id, name, stage, season, notes, recommended = false, children = false, aliases = []]) => {
      if (!stages.some(s => s.id === stage) || !notes.length ||
          !notes.every(([pitch, ticks]) => Number.isInteger(pitch) && (pitch === 0 || (pitch >= 24 && pitch <= 95)) &&
                                           Number.isInteger(ticks) && ticks > 0 && ticks <= 255))
        throw new Error('Invalid melody: ' + id);
      return { id, name, nameYue: translate(name), stage, season, notes, recommended, children, aliases,
        aliasesYue: aliases.map(translate), repeats: notes.length >= 20 ? 1 : 2 };
    });
  return { stages, tunes };
}
