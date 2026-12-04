const test = require('node:test');
const assert = require('node:assert/strict');
const vm = require('node:vm');
const fs = require('node:fs');
const source = fs.readFileSync('resources/web/update-progress/progress.js', 'utf8');
const run = {id: 7, run_number: 14, run_attempt: 2, status: 'in_progress', head_sha: 'f'.repeat(40),
  created_at: '2026-12-01T00:00:00Z', run_started_at: '2026-12-01T00:01:00Z',
  head_commit: {message: 'Fix slicing'}};
async function render(history, release, online = true, relation = "ahead", language = "en") {
    const nodes = new Map();
    const node = () => ({addEventListener(){}, replaceChildren(...children){this.children = children;}});
    const get = id => {if (!nodes.has(id)) nodes.set(id,node()); return nodes.get(id);};
    const document = {getElementById:get, createElement:node, hidden:true, querySelectorAll:()=>[], documentElement:{}};
    const fetch = async url => ({ok:online, status:503, json:async () =>
        url.includes('/compare/') ? {status:relation} : url.includes('/jobs?') ? {jobs:[{name:'Package',status:'in_progress',steps:[]}]} :
        url.includes('/runs?') ? {workflow_runs:history} : release});
    await vm.runInNewContext(source, {document,fetch,URLSearchParams,location:{search:"?language="+language},AbortController,clearTimeout,setTimeout,navigator:{onLine:online}});
    return get;
}
test('active release candidate displays its actual stage and source change', async () => {
    const get = await render([run], {tag_name:'md3-v13',target_commitish:'e'.repeat(40), published_at:'2026-11-30T01:00:00Z'});
    assert.equal(get('details').hidden,false);
    assert.equal(get('change').textContent,'Fix slicing');
    assert.equal(get('stages').children[0].textContent,'Package · Running');
    assert.match(get('timing').textContent,/estimated time left unavailable/);
});
test('publication hides progress and enables the ordinary release link',async () => {
    const get = await render([run], {target_commitish:'f'.repeat(40),tag_name:'md3-v14'});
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
test('a diverged SHA remains unknown even with a later publication timestamp',async () => {
    const get = await render([run], {tag_name:'md3-v13', published_at:'2028-01-01T00:00:00Z'}, true, 'diverged');
    assert.equal(get('details').hidden,true);
    assert.equal(get('offer').hidden,true);
    assert.match(get('state').textContent,/unavailable/);
});
test('stale state and running stage use the selected Cantonese wording',async () => {
    const get = await render([run], {tag_name:'md3-v13'}, true, 'ahead', 'yue_HK');
    assert.match(get('state').textContent,/未有階段更新/);
    assert.match(get('stages').children[0].textContent,/進行中/);
});
