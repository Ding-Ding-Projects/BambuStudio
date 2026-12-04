param()
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
. (Join-Path $PSScriptRoot '../../lan-model-drop/setup-profile.ps1')
function Assert-Setup($Condition, [string] $Description) {
    if (-not $Condition) { throw $Description }
}
Assert-Setup (-not (Get-SetupValidation DROP_PORT '8833')) 'The default port should validate.'
Assert-Setup (Get-SetupValidation DROP_PORT '65536') 'An out-of-range port should be rejected.'
Assert-Setup (-not (Get-SetupValidation DROP_TTL_HOURS '1.5')) 'Fractional retention should validate.'
Assert-Setup (Get-SetupValidation DROP_MAX_BYTES '2147483649') 'A model larger than the receiver limit should be rejected.'
Assert-Setup (-not (Get-SetupValidation DROP_PUBLIC_URL 'https://drop.example.org/lan')) 'A proxy path should validate.'
Assert-Setup (Get-SetupValidation DROP_PUBLIC_URL 'https://user@example.org/lan') 'Credentials should be rejected.'
Assert-Setup (Get-SetupValidation DROP_PUBLIC_URL 'https://example.org/a//b') 'Empty path segments should be rejected.'
$temp = Join-Path ([IO.Path]::GetTempPath()) ('bambu-setup-test-' + [Guid]::NewGuid().ToString('N'))
try {
    $path = Join-Path $temp 'hosting-v1.json'
    Assert-Setup ((Read-SetupProfile $path).Count -eq 0) 'A missing profile should keep Compose defaults.'
    $values = @{
        DROP_PORT = '8833'
        DROP_STATION_NAME = 'Model drop'
        DROP_MAX_BYTES = '268435456'
        DROP_TTL_HOURS = '24'
        DROP_QUEUE_MAX_FILES = '50'
        DROP_QUEUE_MAX_BYTES = '2147483648'
        DROP_PUBLIC_URL = 'https://drop.example.org/'
    }
    Save-SetupProfile $path $values
    $roundTrip = Read-SetupProfile $path
    Assert-Setup ($roundTrip.DROP_PORT -eq '8833') 'The port should persist.'
    $answers = New-Object 'System.Collections.Generic.Queue[string]'
    function Read-Host([string] $Prompt) { return $answers.Dequeue() }
    foreach ($answer in @('1', '65536', '1', '9000', '7', '/auto', '8')) { $answers.Enqueue($answer) }
    Assert-Setup (Show-SetupReview $roundTrip -LineMode) 'Line-mode apply should be accepted.'
    Assert-Setup ($roundTrip.DROP_PORT -eq '9000') 'The valid edit should be kept.'
    Assert-Setup ($roundTrip.DROP_PUBLIC_URL -eq '') 'Automatic LAN addresses should clear the proxy URL.'
    Assert-Setup ((Read-SetupProfile $path).DROP_PORT -eq '8833') 'Review should not write the profile.'
    Save-SetupProfile $path $roundTrip
    Assert-Setup ((Read-SetupProfile $path).DROP_PORT -eq '9000') 'Replacement should preserve the configured port.'
    $answers.Enqueue('Q')
    Assert-Setup (-not (Show-SetupReview $roundTrip -LineMode)) 'Cancel should return false.'
    Assert-Setup ((Read-SetupProfile $path).DROP_PUBLIC_URL -eq '') 'Cancel should preserve the saved empty URL.'
    Set-Content -LiteralPath $path -Value '{"version":1,"values":{"DROP_PORT":"0"}}'
    try { $null = Read-SetupProfile $path; throw 'Unexpected acceptance of invalid profile.' }
    catch { if ($_.Exception.Message -ne 'profile_value') { throw } }
} finally {
    if (Test-Path -LiteralPath $path) { Remove-Item -LiteralPath $path }
    if (Test-Path -LiteralPath $temp) { Remove-Item -LiteralPath $temp }
}
Write-Host 'LAN drop setup profile and line-mode review passed.'
