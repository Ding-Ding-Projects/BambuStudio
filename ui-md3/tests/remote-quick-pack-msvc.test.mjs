import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';

const panel = readFileSync(new URL('../../src/slic3r/GUI/RemoteQuickPack/RemoteQuickPackPanel.cpp', import.meta.url), 'utf8');

test('Remote Quick pack uses one unambiguous filesystem query and retains the nonthrowing fallback', () => {
    // Argument-dependent lookup adds std::filesystem::file_size for fs::path.
    assert.doesNotMatch(panel, /(?<![:\w])file_size\s*\(/);
    assert.match(panel, /std::uint64_t\s+file_size_or_zero\(const fs::path &p\)\s*{[\s\S]*?fs::file_size\(p, ec\);[\s\S]*?return ec \? 0 : std::uint64_t\(s\);/);
    for (const path of ['zip', 'manifest', 'out / p.name', 'partial']) {
        assert.ok(panel.includes('file_size_or_zero(' + path + ')'), path);
    }
    assert.ok(panel.includes('sha256_file(partial.u8string(), ticker(c, Stage::Check, file_size_or_zero(partial)), why)'));
});
