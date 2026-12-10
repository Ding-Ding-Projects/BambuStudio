import { test } from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync, writeFileSync, readFileSync, existsSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { spawnSync } from 'node:child_process';

test('local publisher validates the complete inventory before any upload', { skip: process.platform !== 'win32' }, () => {
    const dir = mkdtempSync(join(tmpdir(), 'bambu-local-publish-'));
    try {
        const hash = x => createHash('sha256').update(x).digest('hex');
        const setup = Buffer.from('test setup');
        const files = new Map([
            ['Setup.exe', setup], ['Setup.exe.sha256', Buffer.from(`${hash(setup)} *Setup.exe`)],
            ['RELEASES', Buffer.from(`${'b'.repeat(40)} Bambu-1.0-full.nupkg 4\n`)],
            ['Bambu-1.0-full.nupkg', Buffer.from('test package')],
            ['BambuStudioMD3.cdx.json', Buffer.from('{}')], ['BambuStudio-Documentation.pdf', Buffer.from('test pdf')]
        ]);
        for (const [name, content] of files) writeFileSync(join(dir, name), content);
        const manifest = { version: 1, sourceCommit: 'a'.repeat(40), assets: [...files].map(([name, bytes]) => ({ name, sha256: hash(bytes) })) };
        const manifestPath = join(dir, 'manifest.json'), notes = join(dir, 'notes.md'), marker = join(dir, 'uploaded');
        writeFileSync(notes, 'Test release');
        const fixture = join(dir, 'fixture.js');
        writeFileSync(fixture, `const fs=require('fs');const [tool,...a]=process.argv.slice(2);const dir=process.env.BAMBU_TEST_DIR,s=process.env.BAMBU_TEST_CASE,marker=dir+'/uploaded',head='a'.repeat(40);
if(tool==='gh') { if(a[0]==='auth') process.exit(0); if(a[0]==='repo'){console.log(JSON.stringify({nameWithOwner:'owner/project',defaultBranchRef:{name:'main'}}));process.exit(0)} if(a[0]==='api')process.exit(0); if(a[0]==='release'&&a[1]==='create'){fs.writeFileSync(marker,'yes');process.exit(0)} if(a[0]==='release'&&a[1]==='view'){let m=JSON.parse(fs.readFileSync(dir+'/manifest.json'));console.log(JSON.stringify({tagName:process.env.BAMBU_TEST_TAG,isDraft:false,isPrerelease:false,url:'https://example.test/release',assets:m.assets.map(x=>({name:x.name,digest:'sha256:'+x.sha256}))}));process.exit(0)} }
if(tool==='git'){let c=a[2];if(c==='status')process.exit(0);if(c==='rev-parse'){console.log(head);process.exit(0)}if(c==='symbolic-ref'){console.log('main');process.exit(0)}if(c==='remote'){console.log('https://github.com/owner/project.git');process.exit(0)}if(c==='ls-remote'){if(a.includes('--heads'))console.log(head+'\\trefs/heads/main');else if(s==='tag-exists'||fs.existsSync(marker))console.log(head+'\\trefs/tags/'+process.env.BAMBU_TEST_TAG);process.exit(0)}}process.exit(2);`);
        for (const tool of ['git', 'gh']) writeFileSync(join(dir, `${tool}.cmd`), `@"${process.execPath}" "${fixture}" ${tool} %*\r\n`);
        const tag = `local-v1.0-20261210010101-${'a'.repeat(12)}`;
        const expected = { missing: /Required release asset is missing/, hash: /Release asset hash mismatch/, 'tag-exists': /release tag already exists/, ok: /source-bound build and documentation provenance/ };
        for (const scenario of Object.keys(expected)) {
            const candidate = structuredClone(manifest);
            if (scenario === 'missing') candidate.assets = candidate.assets.filter(x => x.name !== 'BambuStudio-Documentation.pdf');
            if (scenario === 'hash') candidate.assets[0].sha256 = 'f'.repeat(64);
            writeFileSync(manifestPath, JSON.stringify(candidate));
            const result = spawnSync('powershell.exe', ['-NoProfile', '-File', resolve('scripts/windows/Publish-LocalInstaller.ps1'), '-RepositoryRoot', dir, '-ManifestPath', manifestPath, '-NotesPath', notes, '-Tag', tag], { env: { ...process.env, PATH: `${dir};${process.env.PATH}`, BAMBU_TEST_DIR: dir, BAMBU_TEST_CASE: scenario, BAMBU_TEST_TAG: tag }, encoding: 'utf8' });
            assert.notEqual(result.status, 0, `${scenario} must not publish`);
            assert.equal(existsSync(marker), false, `${scenario} must not upload`);
            assert.match(result.stderr, expected[scenario], `${scenario} must fail for the expected reason`);
        }
    } finally { rmSync(dir, { recursive: true, force: true }); }
});
