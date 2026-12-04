import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';

// The native inventory is exercised in tests/collapsible_filters. These two
// browser surfaces run separately and must each preserve their own choice.
const surfaces = [
  ['release history', 'ui-md3/site/changelog.js', [
    '<details class="changelog-filter-disclosure" open>', '<summary>',
    'global.localStorage.getItem(storageKey)', 'global.localStorage.setItem(storageKey',
    "['query', 'from', 'to']", 'summary.textContent'
  ]],
  ['filament inventory', 'src/slic3r/GUI/DeviceWeb/device_page/src/features/filament-manager/FilamentManagerPage.tsx', [
    'aria-expanded={filtersExpanded}', 'aria-controls="filament-filter-controls"',
    'id="filament-filter-controls"', "localStorage.getItem('bambu.filament.filters.expanded')",
    "localStorage.setItem('bambu.filament.filters.expanded'", 'activeFilterLabels.join'
  ]]
];

for (const [title, path, markers] of surfaces) {
  const source = readFileSync(new URL('../../' + path, import.meta.url), 'utf8');
  const missing = code => markers.filter(marker => !code.includes(marker));
  test(title + ' connects disclosure, persistence and active filters', () => {
    assert.deepEqual(missing(source), []);
    for (const marker of markers) {
      assert.ok(missing(source.replaceAll(marker, '')).includes(marker), marker);
    }
  });
}
