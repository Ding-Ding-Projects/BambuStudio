# The runner's side of Remote Quick pack on Windows: crypto.ps1 must give the
# same PKGCM01 bytes as the app (tests/remote_quick_pack_vector.inc), read its
# own parts back, refuse damaged or reordered ones, and every script the
# temporary repository holds must parse. Run with PowerShell 7 after
# `node tests/remote_quick_pack.test.mjs <folder>` wrote the scripts.
param([Parameter(Mandatory)][string]$Scripts)
$ErrorActionPreference = 'Stop'
$failures = 0
function Check([bool]$Ok, [string]$What) { if (-not $Ok) { Write-Output "FAIL $What"; $script:failures++ } }
function Hex([byte[]]$Bytes) { [Convert]::ToHexString($Bytes).ToLowerInvariant() }

. (Join-Path $Scripts 'crypto.ps1')
$root = Split-Path -Parent $PSScriptRoot
$vector = [regex]::Match((Get-Content -Raw -LiteralPath (Join-Path $root 'tests/remote_quick_pack_vector.inc')), '"([0-9a-f]{64,})"').Groups[1].Value
$work = Join-Path ([IO.Path]::GetTempPath()) ('rqp-' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null

# The fixed vector, byte for byte.
$plainPath = Join-Path $work 'plain.txt'
[IO.File]::WriteAllBytes($plainPath, [Text.Encoding]::ASCII.GetBytes('The quick brown fox jumps over the lazy dog'))
$salt = [byte[]](0..15)
$prefix = [byte[]](0xa0..0xa7)
$v = Join-Path $work 'vector'
New-Item -ItemType Directory -Path $v | Out-Null
$m = Protect-PackFile -Path $plainPath -Password 'pw' -Folder $v -Salt $salt -Prefix $prefix -Iterations 1000 -Chunk 16
Check ($m.parts.Count -eq 1) 'the vector is one part'
Check ((Hex ([IO.File]::ReadAllBytes((Join-Path $v 'part.001')))) -eq $vector) 'PowerShell gives the same bytes as the app'
$back = Join-Path $work 'back.txt'
Unprotect-PackParts -Files @((Join-Path $v 'part.001')) -Password 'pw' -Output $back
Check ([IO.File]::ReadAllText($back) -eq 'The quick brown fox jumps over the lazy dog') 'the vector decrypts'

# Many parts, through the manifest as the runner reads it.
$data = [byte[]]::new(5000)
for ($i = 0; $i -lt $data.Length; $i++) { $data[$i] = [byte]((($i * 31) -bxor ($i -shr 3)) -band 0xFF) }
$dataPath = Join-Path $work 'data.bin'
[IO.File]::WriteAllBytes($dataPath, $data)
$p = Join-Path $work 'parts'
New-Item -ItemType Directory -Path $p | Out-Null
$m = Protect-PackFile -Path $dataPath -Password 'pw' -Folder $p -PartBytes 1000 -Chunk 256 -Iterations 1000
$m | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $p 'manifest.json') -Encoding utf8NoBOM
$manifest = Get-Content -Raw -LiteralPath (Join-Path $p 'manifest.json') | ConvertFrom-Json
Check ($manifest.parts.Count -gt 3) 'the data spans several parts'
Check ([uint64]$manifest.parts[0].size -eq 1000) 'parts are cut at the part size'
$files = Test-PackParts -Folder $p -Manifest $manifest
$out = Join-Path $work 'out.bin'
Unprotect-PackParts -Files $files -Password 'pw' -Output $out
Check ((Hex ([IO.File]::ReadAllBytes($out))) -eq (Hex $data)) 'the parts decrypt to the data'
$joined = [IO.MemoryStream]::new()
foreach ($f in $files) { $b = [IO.File]::ReadAllBytes($f); $joined.Write($b, 0, $b.Length) }
Check ((Hex ([Security.Cryptography.SHA256]::HashData($joined.ToArray()))) -eq $manifest.sha256) 'the manifest hashes the whole stream'

function Fails([scriptblock]$Block) { try { & $Block; return $false } catch { return $true } }
$swapped = @($files[0], $files[2], $files[1]) + @($files | Select-Object -Skip 3)
Check (Fails { Unprotect-PackParts -Files $swapped -Password 'pw' -Output $out }) 'swapped parts fail'
Check (-not (Test-Path -LiteralPath $out)) 'a failed decrypt leaves nothing behind'
Check (Fails { Unprotect-PackParts -Files ($files | Select-Object -SkipLast 1) -Password 'pw' -Output $out }) 'a missing last part fails'
Check (Fails { Unprotect-PackParts -Files $files -Password 'wrong' -Output $out }) 'the wrong password fails'
$bytes = [IO.File]::ReadAllBytes($files[1]); $bytes[100] = $bytes[100] -bxor 1; [IO.File]::WriteAllBytes($files[1], $bytes)
Check (Fails { Test-PackParts -Folder $p -Manifest $manifest }) 'a changed part fails its SHA-256'
Check (Fails { Unprotect-PackParts -Files $files -Password 'pw' -Output $out }) 'a changed part fails its tag'

# Every script parses, in the PowerShell that runs it.
foreach ($name in 'crypto.ps1', 'steps.ps1') {
  $errors = $null
  [Management.Automation.Language.Parser]::ParseFile((Join-Path $Scripts $name), [ref]$null, [ref]$errors) | Out-Null
  Check ($errors.Count -eq 0) "$name parses in PowerShell 7: $($errors | ForEach-Object { $_.Message })"
}
foreach ($name in 'pack.ps1', 'zip.ps1') {
  $path = Join-Path $Scripts $name
  $count = & powershell.exe -NoProfile -Command "`$e = `$null; [Management.Automation.Language.Parser]::ParseFile('$path', [ref]`$null, [ref]`$e) | Out-Null; `$e.Count"
  Check ($count -eq '0') "$name parses in Windows PowerShell"
}

# The zip made here holds the folder by name and unpacks to the same files.
$src = Join-Path $Scripts 'zip-src/Folder'
New-Item -ItemType Directory -Force -Path (Join-Path $src 'inner') | Out-Null
Set-Content -LiteralPath (Join-Path $src 'a.txt') -Value 'one'
Set-Content -LiteralPath (Join-Path $src 'inner/b.txt') -Value 'two'
$zipLine = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File (Join-Path $Scripts 'zip.ps1')
$zip = $zipLine | Select-Object -Last 1 | ConvertFrom-Json
Check (Test-Path -LiteralPath $zip.zip) 'the zip script made the zip'
$unz = Join-Path $work 'unzipped'
Add-Type -AssemblyName System.IO.Compression.FileSystem
[IO.Compression.ZipFile]::ExtractToDirectory($zip.zip, $unz)
$top = @(Get-ChildItem -LiteralPath $unz -Force)
Check ($top.Count -eq 1 -and $top[0].Name -eq 'Folder') 'the zip holds the top folder'
Check (@(Get-ChildItem -LiteralPath $top[0].FullName -Recurse -File).Count -eq 2) 'the zip holds every file'

Remove-Item -LiteralPath $work -Recurse -Force
if ($failures -eq 0) { Write-Output 'remote quick pack on Windows: all checks passed' } else { exit 1 }
