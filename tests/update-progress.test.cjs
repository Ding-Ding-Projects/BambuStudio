const test = require('node:test');
const assert = require('node:assert/strict');
const vm = require('node:vm');
const fs = require('node:fs');
const source = fs.readFileSync('resources/web/update-progress/progress.js', 'utf8');
const run = {id: 7, run_number: 14, run_attempt: 2, status: 'in_progress', head_sha: 'new',
  created_at: '2026-12-01T00:00:00Z', run_started_at: '2026-12-01T00:01:00Z',
  head_commit: {message: 'Fix slicing'}};
async function render(history, release, online = true) {
    const nodes = new Map();
    const node = () => ({addEventListener(){}, replaceChildren(...children){this.children = children;}});
    const get = id => {if (!nodes.has(id)) nodes.set(id,node()); return nodes.get(id);};
    const document = {getElementById:get, createElement:node, hidden:true};
    const fetch = async url => ({ok:online, status:503, json:async () =>
        url.includes('/jobs?') ? {jobs:[{name:'Package',status:'in_progress',steps:[]}]} :
        url.includes('/runs?') ? {workflow_runs:history} : release});
    await vm.runInNewContext(source, {document,fetch,AbortController,clearTimeout,setTimeout,navigator:{onLine:online}});
    return get;
}
test('active release candidate displays its actual stage and source change', async () => {
    const get = await render([run], {target_commitish:'old', published_at:'2026-11-30T01:00:00Z'});
    assert.equal(get('details').hidden,false);
    assert.equal(get('change').textContent,'Fix slicing');
    assert.equal(get('stages').children[0].textContent,'Package · in progress');
    assert.match(get('timing').textContent,/estimated time left unavailable/);
});
test('publication hides progress and enables the ordinary release link',async () => {
    const get = await render([run], {target_commitish:'new',tag_name:'md3-v14'});
    assert.equal(get('details').hidden,true);
    assert.equal(get('offer').hidden,false);
    assert.match(get('offer').textContent,/md3-v14/);
});
test('offline clears stale progress and offers a retry',async () => {
    const get = await render([],{},false);
    assert.equal(get('details').hidden,true);
    assert.equal(get('offer').hidden,true);
    assert.match(get('state').textContent,/Offline/);
    assert.equal(get('refresh').disabled,false);
});
