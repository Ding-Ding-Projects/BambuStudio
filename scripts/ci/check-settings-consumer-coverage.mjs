import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const root = fileURLToPath(new URL('../../', import.meta.url));
const read = (path) => readFileSync(resolve(root, path), 'utf8');
const snapshot = JSON.parse(read('design/settings-consumer-coverage.json'));
const inventory = JSON.parse(read('design/required-feature-coverage.json'));
const expectedControls = {
  'housekeeping-reminders': ['housekeeping_enabled', 'housekeeping_hours'],
  'auto-update-preference': ['auto_update'],
  'viewport-and-preview': [
    'zoom_to_mouse', 'reverse_mouse_wheel_zoom', 'canvas_drag_to_move',
    'show_shells_in_preview', 'camera_fullscreen_active_monitor_only',
  ],
  'project-and-import': ['max_recent_count', 'backup_interval', 'import_single_svg_and_split'],
  'preferred-save-folder': ['preferred_save_folder'],
  'external-editor-quick-setup': ['external_editor', 'external_editor_path'],
};

function validate(review) {
  assert.equal(review.completionClaim, false);
  assert.match(review.reviewedSourceCommit, /^[0-9a-f]{40}$/);
  assert.deepEqual(review.groups.map((group) => group.id), Object.keys(expectedControls));
  const historicalIds = snapshot.featureCoverage.map(({ id }) => id);
  assert.equal(new Set(historicalIds).size, historicalIds.length);
  const inventoryIds = inventory.features.map(({ id }) => id);
  const addedIds = Object.keys(review.addedFeatureIdentities);
  assert.deepEqual([...historicalIds, ...addedIds].sort(), inventoryIds.sort());

  for (const group of review.groups) {
    assert.deepEqual(group.controls.map(({ key }) => key), expectedControls[group.id]);
    assert.equal(group.runtimeStatus, 'unverified');
    assert.equal(group.completionClaim, false);
    for (const field of ['persistence', 'reset', 'recovery']) assert.ok(group[field]?.trim());
    for (const entry of group.controls) {
      assert.ok(entry.effect?.trim(), `Missing effect for ${entry.key}`);
      for (const anchor of [entry.control, entry.consumer]) {
        assert.ok(anchor.symbolOrText?.trim(), `Missing source text for ${entry.key}`);
        assert.ok(read(anchor.path).includes(anchor.symbolOrText),
          `Stale source anchor for ${entry.key}: ${anchor.path}`);
      }
    }
    for (const id of group.featureIds) assert.ok(inventoryIds.includes(id), `Unknown feature ${id}`);
  }

  for (const [id, entry] of Object.entries(review.addedFeatureIdentities)) {
    const groupIds = review.groups.filter((group) => group.featureIds.includes(id)).map(({ id }) => id);
    assert.deepEqual(entry.settingsGroups, groupIds);
    const feature = inventory.features.find(row => row.id === id);
    const nativeCoverage = feature.surfaceCoverage.find(row => row.surfaceId === 'native-application');
    const expectedStatus = nativeCoverage?.applicability === 'not-applicable' && groupIds.length === 0 &&
      id === 'local-installer-release' ? 'not-applicable' :
      groupIds.length ? 'source-linked' : 'pending-surface-review';
    assert.equal(entry.status, expectedStatus);
    assert.ok(entry.scope?.trim(), `Missing scope for ${id}`);
  }
}

validate(snapshot.currentReview);

if (process.argv.includes('--self-test')) {
  const negativeCases = [
    (review) => review.groups[0].controls.pop(),
    (review) => { review.groups[0].controls[0].consumer.symbolOrText = 'removed_consumer'; },
    (review) => { review.groups[0].runtimeStatus = 'verified'; },
    (review) => { delete review.addedFeatureIdentities['data-folder-choice']; },
    (review) => { review.addedFeatureIdentities['clean-mess-reminder'].settingsGroups = []; },
    (review) => { review.addedFeatureIdentities['path-drop-helper'].status = 'not-applicable'; },
  ];
  for (const mutate of negativeCases) {
    const negative = structuredClone(snapshot.currentReview);
    mutate(negative);
    assert.throws(() => validate(negative), assert.AssertionError);
  }
  console.log(`Settings consumer coverage rejected ${negativeCases.length} invalid records`);
}

console.log('Settings consumer coverage source anchors and feature identities verified');
