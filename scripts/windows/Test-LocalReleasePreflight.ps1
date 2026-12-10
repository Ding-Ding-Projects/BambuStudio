param([Parameter(Mandatory)][string] $RepositoryRoot)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

# This is read-only. It runs before an installer build so packaging cannot
# consume a source tree that could not be published as the default branch tip.
if (-not (Get-Command gh -ErrorAction SilentlyContinue)) { throw 'GitHub CLI is required for local installer publication.' }
& gh auth status *> $null
if ($LASTEXITCODE -ne 0) { throw 'GitHub CLI authentication is required before building a local installer.' }
$status = @(& git -C $RepositoryRoot status --porcelain --untracked-files=normal)
if ($LASTEXITCODE -ne 0) { throw 'Could not inspect the installer source tree.' }
if ($status.Count -ne 0) { throw 'The installer source tree must be clean, including untracked files.' }
$head = (& git -C $RepositoryRoot rev-parse HEAD | Out-String).Trim()
if ($LASTEXITCODE -ne 0 -or $head -notmatch '^[a-fA-F0-9]{40}$') { throw 'Could not determine the installer source commit.' }
$branch = (& git -C $RepositoryRoot symbolic-ref --quiet --short HEAD | Out-String).Trim()
if ($LASTEXITCODE -ne 0 -or -not $branch) { throw 'The installer source must be on the default branch.' }
$origin = (& git -C $RepositoryRoot remote get-url origin | Out-String).Trim()
if ($LASTEXITCODE -ne 0 -or $origin -notmatch '^https://github\.com/([^/]+/[^/]+?)(?:\.git)?/?$') {
    throw 'The installer source requires a GitHub HTTPS origin.'
}
$repository = $Matches[1]
$metadataText = (& gh repo view $repository --json nameWithOwner,defaultBranchRef | Out-String)
if ($LASTEXITCODE -ne 0) { throw 'Could not read the origin repository and its default branch.' }
try { $metadata = $metadataText | ConvertFrom-Json } catch { throw 'The repository metadata was invalid.' }
if ($metadata.nameWithOwner -ine $repository -or -not $metadata.defaultBranchRef.name -or $branch -cne $metadata.defaultBranchRef.name) {
    throw 'The installer source must be on the origin repository default branch.'
}
$ref = "refs/heads/$branch"
$remoteHead = @(& git -C $RepositoryRoot ls-remote --heads origin $ref)
if ($LASTEXITCODE -ne 0 -or $remoteHead.Count -ne 1) { throw 'Could not verify the default branch on the origin.' }
$parts = $remoteHead[0] -split '\s+'
if ($parts.Count -ne 2 -or $parts[0] -ine $head -or $parts[1] -cne $ref) {
    throw 'The installer source commit must be the exact origin default branch tip.'
}
Write-Output $head.ToLowerInvariant()
