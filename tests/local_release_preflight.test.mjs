import { test } from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { spawnSync } from 'node:child_process';

test('local installer preflight fails closed on unsafe or unverifiable source', { skip: process.platform !== 'win32' }, () => {
    const dir = mkdtempSync(join(tmpdir(), 'bambu-release-preflight-'));
    try {
        const fixture = join(dir, 'fixture.js');
        writeFileSync(fixture, `const [tool,...a]=process.argv.slice(2); const s=process.env.BAMBU_TEST_CASE;
if(tool==='gh') { if(a[0]==='auth') process.exit(s==='auth'?1:0); if(a[0]==='repo') { if(s==='metadata') process.exit(1); console.log(JSON.stringify({nameWithOwner:'owner/project',defaultBranchRef:{name:'main'}})); process.exit(0); } }
if(tool==='git') { const cmd=a[2]; if(cmd==='status') { if(s==='dirty') console.log('?? changed.txt'); process.exit(0); } if(cmd==='rev-parse') { console.log('a'.repeat(40)); process.exit(0); } if(cmd==='symbolic-ref') { if(s==='detached') process.exit(1); console.log(s==='branch'?'feature':'main'); process.exit(0); } if(cmd==='remote') { console.log('https://github.com/owner/project.git'); process.exit(0); } if(cmd==='ls-remote') { if(s==='offline') process.exit(128); console.log((s==='ahead'?'b':'a').repeat(40)+'\\trefs/heads/main'); process.exit(0); } } process.exit(2);`);
        for (const tool of ['git', 'gh']) writeFileSync(join(dir, `${tool}.cmd`), `@"${process.execPath}" "${fixture}" ${tool} %*\r\n`);
        const script = resolve('scripts/windows/Test-LocalReleasePreflight.ps1');
        for (const scenario of ['ok', 'auth', 'dirty', 'detached', 'branch', 'ahead', 'offline', 'metadata']) {
            const result = spawnSync('powershell.exe', ['-NoProfile', '-File', script, '-RepositoryRoot', dir], {
                env: { ...process.env, PATH: `${dir};${process.env.PATH}`, BAMBU_TEST_CASE: scenario }, encoding: 'utf8'
            });
            if (scenario === 'ok') {
                assert.equal(result.status, 0, result.stderr);
                assert.equal(result.stdout.trim(), 'a'.repeat(40));
            } else assert.notEqual(result.status, 0, `${scenario} must not pass`);
        }
    } finally { rmSync(dir, { recursive: true, force: true }); }
});
