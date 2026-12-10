param(
    [Parameter(Mandatory)][string] $RepositoryRoot,
    [Parameter(Mandatory)][string] $ManifestPath,
    [Parameter(Mandatory)][string] $NotesPath,
    [Parameter(Mandatory)][string] $Tag
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
function Get-LocalAssetHash([string] $Path) {
    $stream = [IO.File]::OpenRead($Path)
    $algorithm = [Security.Cryptography.SHA256]::Create()
    try { return ([BitConverter]::ToString($algorithm.ComputeHash($stream))).Replace('-', '').ToLowerInvariant() }
    finally { $algorithm.Dispose(); $stream.Dispose() }
}
if ($Tag -notmatch '^local-v[0-9]+(?:\.[0-9]+){1,3}-[0-9]{14}-[a-f0-9]{12}$') { throw 'The local release tag is not in the required unique format.' }
if (-not (Test-Path -LiteralPath $NotesPath -PathType Leaf)) { throw 'Release notes are required.' }
if (-not (Test-Path -LiteralPath $ManifestPath -PathType Leaf)) { throw 'The source-bound release asset manifest is required.' }
$manifest = Get-Content -LiteralPath $ManifestPath -Raw | ConvertFrom-Json
if ($manifest.version -ne 1 -or $manifest.sourceCommit -notmatch '^[a-f0-9]{40}$') { throw 'Invalid release asset manifest.' }
$source = & (Join-Path $PSScriptRoot 'Test-LocalReleasePreflight.ps1') -RepositoryRoot $RepositoryRoot
if ($source -cne $manifest.sourceCommit -or -not $Tag.EndsWith($source.Substring(0, 12))) { throw 'Release manifest or tag does not match the default branch tip.' }
$origin = (& git -C $RepositoryRoot remote get-url origin | Out-String).Trim()
if ($LASTEXITCODE -ne 0 -or $origin -notmatch '^https://github\.com/([^/]+/[^/]+?)(?:\.git)?/?$') { throw 'Could not resolve the GitHub origin.' }
$repository = $Matches[1]
$files = @($manifest.assets)
if ($files.Count -lt 5) { throw 'The complete release asset inventory is missing.' }
$names = @{}; $paths = @(); $expected = @{}
$base = [IO.Path]::GetDirectoryName([IO.Path]::GetFullPath($ManifestPath))
foreach ($asset in $files) {
    $name = [string]$asset.name
    if (-not $name -or [IO.Path]::GetFileName($name) -cne $name -or $names.ContainsKey($name)) { throw 'Release asset names must be unique file names.' }
    if ($name -cnotin @('Setup.exe', 'Setup.exe.sha256', 'RELEASES', 'BambuStudioMD3.cdx.json', 'BambuStudio-Documentation.pdf') -and $name -cnotmatch '^[A-Za-z0-9._-]+-(full|delta)\.nupkg$') { throw 'Unexpected release asset name.' }
    if ([string]$asset.sha256 -cnotmatch '^[a-f0-9]{64}$') { throw 'Each release asset needs a SHA-256 digest.' }
    $path = Join-Path $base $name
    if (-not (Test-Path -LiteralPath $path -PathType Leaf)) { throw "Release asset is missing: $name" }
    $item = Get-Item -LiteralPath $path
    if ($item.Length -le 0 -or ($item.Attributes -band [IO.FileAttributes]::ReparsePoint)) { throw "Release asset is empty or a link: $name" }
    $hash = Get-LocalAssetHash $path
    if ($hash -cne $asset.sha256) { throw "Release asset hash mismatch: $name" }
    $names[$name] = $true; $paths += $path; $expected[$name] = $hash
}
foreach ($name in @('Setup.exe', 'Setup.exe.sha256', 'RELEASES', 'BambuStudioMD3.cdx.json', 'BambuStudio-Documentation.pdf')) {
    if (-not $names.ContainsKey($name)) { throw "Required release asset is missing: $name" }
}
$full = @($files | Where-Object { $_.name -clike '*-full.nupkg' })
if ($full.Count -ne 1) { throw 'Exactly one full Squirrel package is required.' }
$checksum = (Get-Content -LiteralPath (Join-Path $base 'Setup.exe.sha256') -Raw).Trim()
if ($checksum -cne ($expected['Setup.exe'] + ' *Setup.exe')) { throw 'Setup checksum does not match its sidecar.' }
$index = Get-Content -LiteralPath (Join-Path $base 'RELEASES') -Raw
if (-not (($index -split "`r?`n") | Where-Object { $_ -match ('\s' + [regex]::Escape($full[0].name) + '\s') })) { throw 'RELEASES does not name the full package.' }
$tags = @(& git -C $RepositoryRoot ls-remote --tags origin "refs/tags/$Tag")
if ($LASTEXITCODE -ne 0) { throw 'Could not verify that the release tag is unused.' }
if ($tags.Count -ne 0) { throw 'The requested release tag already exists.' }
# A tag can have a draft release without an advertised Git ref. Fail closed if
# release enumeration fails or the name already appears in any release state.
$releaseList = (& gh api --paginate "repos/$repository/releases?per_page=100" --jq '.[].tag_name')
if ($LASTEXITCODE -ne 0) { throw 'Could not check existing releases.' }
if (@($releaseList) -ccontains $Tag) { throw 'The requested release already exists.' }
$again = & (Join-Path $PSScriptRoot 'Test-LocalReleasePreflight.ps1') -RepositoryRoot $RepositoryRoot
if ($again -cne $source) { throw 'The default branch changed before publication.' }
# The manifest by itself does not prove that the payload and documentation
# were built from this source. Never upload until the producer establishes that
# provenance and a release-readback path is connected.
throw 'Local release publication is not enabled: source-bound build and documentation provenance and release readback are not yet implemented.'
