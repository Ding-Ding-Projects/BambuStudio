[CmdletBinding()]
param([Parameter(Mandatory)][string]$HistoryPath)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$env:GH_HOST = 'github.com'
$env:GH_PROMPT_DISABLED = '1'
$env:GIT_TERMINAL_PROMPT = '0'

function Publish-ProjectHistory {
    $actor = gh api --hostname github.com user --jq .login
    if ($LASTEXITCODE -ne 0 -or !$actor) {
        throw 'Open GitHub CLI and restore the existing signed-in profile, then retry.'
    }
    $bare = git -C $HistoryPath rev-parse --is-bare-repository
    if ($LASTEXITCODE -ne 0 -or $bare -ne 'true') { throw 'The project history store is unavailable.' }

    Write-Host "Active GitHub account: $actor"
    Write-Host 'This history was created locally. There is no hosted source repository to fork.'
    Write-Host 'Copy project revisions and labels to an existing private repository you can write to.'
    $target = (Read-Host 'Destination (owner/repository), or Enter to cancel').Trim()
    if (!$target) { return }
    if ($target -cnotmatch '^[A-Za-z0-9][A-Za-z0-9-]{0,38}/[A-Za-z0-9_-][A-Za-z0-9_.-]{0,99}$') {
        throw 'Enter an owner and repository name.'
    }
    $details = gh api --hostname github.com "repos/$target"
    if ($LASTEXITCODE -ne 0) { throw 'Check the repository name and access for the active profile, then retry.' }
    $repo = $details | ConvertFrom-Json
    if (!$repo.private -or !$repo.permissions.push -or $repo.full_name -ine $target) {
        throw 'Choose an existing private repository where the active account can push.'
    }
    $refs = @(git -C $HistoryPath for-each-ref '--format=%(objectname) %(refname)' refs/heads refs/tags/label)
    if ($LASTEXITCODE -ne 0 -or !$refs.Count) { throw 'No saved project revisions are available.' }
    $refspecs = foreach ($ref in $refs) {
        if ($ref -cnotmatch '^([0-9a-f]{40,64}) (refs/(heads|tags/label)/.+)$') { throw 'Invalid revision reference.' }
        "$($Matches[1]):$($Matches[2])"
    }
    Write-Host "Destination: https://github.com/$target (private)"
    Write-Host 'All saved model snapshots and their metadata in this project history will be shared with repository members.'
    Write-Host 'These references will be copied together, without force:'
    $refs | ForEach-Object { Write-Host $_ }
    if ((Read-Host 'Type the full destination name to publish, or Enter to cancel') -cne $target) { return }
    $url = "https://github.com/$target.git"
    $rewrites = @(git -C $HistoryPath config --get-regexp '^url\..*\.(insteadof|pushinsteadof)$')
    if ($LASTEXITCODE -gt 1) { throw 'Could not inspect Git URL configuration.' }
    foreach ($rewrite in $rewrites) {
        $prefix = ($rewrite -split ' ', 2)[1]
        if ($url.StartsWith($prefix, [StringComparison]::Ordinal)) {
            throw 'Git configuration redirects this destination. Review the URL configuration before publishing.'
        }
    }
    # Reset inherited helpers for this invocation and use the active CLI account.
    $transport = @('-c', 'credential.helper=', '-c', 'credential.helper=!gh auth git-credential')
    & git @transport -C $HistoryPath push --atomic --no-follow-tags -- $url @refspecs
    if ($LASTEXITCODE -ne 0) {
        throw 'Push failed. Check connectivity, repository rules, write access and the existing CLI session. For divergent histories choose an empty private repository. Retry from Version history.'
    }
    $reported = @(git @transport ls-remote --refs -- $url)
    if ($LASTEXITCODE -ne 0) { throw 'Push returned success but remote verification failed. Recheck the repository before retrying.' }
    foreach ($ref in $refs) {
        if ($reported -cnotcontains ($ref.Replace(' ', [string][char]9))) { throw 'A remote reference differs from the local snapshot. Publication could not be verified.' }
    }
    Write-Host "Published and verified $($refs.Count) references at https://github.com/$target"
}
try { Publish-ProjectHistory } catch { Write-Host $_.Exception.Message; Read-Host 'Press Enter to close' | Out-Null; exit 1 }
Read-Host 'Press Enter to close' | Out-Null
