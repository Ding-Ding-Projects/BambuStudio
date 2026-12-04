$SetupFields = [ordered]@{
    DROP_PORT = 'Published port'
    DROP_STATION_NAME = 'Station name'
    DROP_MAX_BYTES = 'Maximum model size in bytes'
    DROP_TTL_HOURS = 'Retention in hours'
    DROP_QUEUE_MAX_FILES = 'Maximum waiting models'
    DROP_QUEUE_MAX_BYTES = 'Maximum queue size in bytes'
    DROP_PUBLIC_URL = 'Optional reverse-proxy URL'
}

function Get-SetupValidation([string] $Name, [string] $Value) {
    switch ($Name) {
        'DROP_STATION_NAME' {
            if (-not $Value.Trim() -or $Value.Length -gt 60 -or $Value -match '[\x00-\x1f\x7f-\x9f]') {
                return 'Enter 1 to 60 characters without control characters.'
            }
        }
        'DROP_TTL_HOURS' {
            $hours = 0.0
            if ($Value -notmatch '^[0-9]+(?:\.[0-9]+)?$' -or
                -not [double]::TryParse($Value, [Globalization.NumberStyles]::AllowDecimalPoint, [Globalization.CultureInfo]::InvariantCulture, [ref]$hours) -or
                $hours -le 0 -or $hours -gt 720) { return 'Enter a number greater than 0 and at most 720.' }
        }
        'DROP_PUBLIC_URL' {
            if (-not $Value) { return }
            $url = $null
            if ($Value.Length -gt 1024 -or $Value -match '[\s#?@\\]' -or
                $Value -notmatch '^https?://[^/]+(?:/[A-Za-z0-9\-._~!$&''()*+,;=:%/]*)?$' -or
                -not [uri]::TryCreate($Value, [UriKind]::Absolute, [ref]$url) -or
                $url.Port -lt 1 -or $url.Host -notmatch '^(?:\[[0-9a-f:.]+\]|[a-z0-9.-]+)$' -or
                $url.Host -match '^[.-]|-$' -or $url.AbsolutePath.TrimEnd('/').Contains('//') -or
                $Value -match '%(?![0-9a-f]{2})') { return 'Enter an HTTP or HTTPS URL without credentials, a query, or a fragment.' }
        }
        default {
            $maximum = @{
                DROP_PORT = 65535
                DROP_MAX_BYTES = 2147483648
                DROP_QUEUE_MAX_FILES = 1000
                DROP_QUEUE_MAX_BYTES = 9007199254740991
            }[$Name]
            $number = 0L
            if ($Value -notmatch '^[0-9]+$' -or -not [long]::TryParse($Value, [ref]$number) -or
                $number -lt 1 -or $number -gt $maximum) { return "Enter a whole number from 1 to $maximum." }
        }
    }
}

function Read-SetupProfile([string] $Path) {
    $values = @{}
    if (Test-Path -LiteralPath $Path) {
        if ((Get-Item -LiteralPath $Path).Length -gt 16384) { throw 'profile_size' }
        $profile = Get-Content -LiteralPath $Path -Raw -Encoding UTF8 | ConvertFrom-Json
        if ($profile.version -ne 1) { throw 'profile_version' }
        foreach ($field in $profile.values.PSObject.Properties) {
            if (-not $SetupFields.Contains($field.Name) -or $field.Value -isnot [string] -or
                (Get-SetupValidation $field.Name $field.Value)) { throw 'profile_value' }
            $values[$field.Name] = $field.Value
        }
    }
    return $values
}

function Save-SetupProfile([string] $Path, [hashtable] $Values) {
    $directory = Split-Path -Parent $Path
    $null = [IO.Directory]::CreateDirectory($directory)
    $temporary = Join-Path $directory ([Guid]::NewGuid().ToString('N') + '.tmp')
    try {
        $profile = ConvertTo-Json -InputObject @{ version = 1; values = $Values } -Compress
        [IO.File]::WriteAllText($temporary, $profile, (New-Object Text.UTF8Encoding($false)))
        if ([IO.File]::Exists($Path)) { [IO.File]::Replace($temporary, $Path, [NullString]::Value) }
        else { [IO.File]::Move($temporary, $Path) }
    } finally {
        if ([IO.File]::Exists($temporary)) { [IO.File]::Delete($temporary) }
    }
}

function Show-SetupReview([hashtable] $Values, [switch] $LineMode) {
    $names = @($SetupFields.Keys)
    $items = $names + @('Apply and start', 'Cancel')
    $selected = 0
    :review while ($true) {
        Write-Host ''
        Write-Host 'Bambu Studio | LAN model drop setup'
        Write-Host 'Review the settings. Existing models stay in the same data volume.'
        Write-Host 'Use only on a trusted local network. The launcher leaves firewall settings as they are.'
        for ($index = 0; $index -lt $items.Count; $index++) {
            $label = if ($index -lt $names.Count) {
                $value = $Values[$items[$index]]
                if (-not $value) { $value = '(automatic LAN address)' }
                '{0} [{1}]' -f $SetupFields[$items[$index]], $value
            } else { $items[$index] }
            $marker = if ($index -eq $selected -and -not $LineMode) { '>' } else { ' ' }
            Write-Host ("{0} {1}. {2}" -f $marker, ($index + 1), $label)
        }
        if ($LineMode) {
            $choice = Read-Host 'Enter an item number, or Q to cancel'
            if (-not $choice -or $choice -eq 'Q') { return $false }
            if ($choice -notmatch '^[1-9]$' -or [int]$choice -gt $items.Count) { continue }
            $selected = [int]$choice - 1
        } else {
            Write-Host 'Up/Down: move  Enter: select  Escape: cancel'
            switch ([Console]::ReadKey($true).Key) {
                UpArrow { $selected = ($selected + $items.Count - 1) % $items.Count; continue review }
                DownArrow { $selected = ($selected + 1) % $items.Count; continue review }
                Escape { return $false }
                Enter { break }
                default { continue review }
            }
        }
        if ($selected -eq $names.Count + 1) { return $false }
        if ($selected -eq $names.Count) {
            if ([long]$Values.DROP_QUEUE_MAX_BYTES -ge [long]$Values.DROP_MAX_BYTES) { return $true }
            Write-Host 'The queue size must be at least the maximum model size.'
            continue
        }
        $name = $items[$selected]
        $answer = Read-Host 'New value (Enter to keep, /back to return, /auto to clear the reverse-proxy URL)'
        if (-not $answer -or $answer -eq '/back') { continue }
        if ($name -eq 'DROP_PUBLIC_URL' -and $answer -eq '/auto') { $answer = '' }
        $answer = $answer.Trim()
        $validation = Get-SetupValidation $name $answer
        if ($validation) { Write-Host $validation }
        else { $Values[$name] = $answer }
    }
}
