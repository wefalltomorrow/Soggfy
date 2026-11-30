[CmdletBinding()]
param(
    [Parameter(Mandatory)]
    [string]$InputPath,
    [ValidateSet('mp3','aac','opus','flac')]
    [string]$Format = 'mp3',
    [switch]$DeleteOriginal,
    [switch]$Watch,
    [string]$FFmpegPath = 'ffmpeg',
    # One budget for encoding and validation. Zero selects a size-based budget.
    [ValidateRange(0, 21600)]
    [int]$TimeoutSeconds = 0
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

$ffmpeg = Get-Command $FFmpegPath -ErrorAction SilentlyContinue
if (-not $ffmpeg) {
    throw 'FFmpeg was not found in PATH.'
}

$InputPath = [Environment]::ExpandEnvironmentVariables($InputPath)
if (-not (Test-Path -LiteralPath $InputPath)) {
    throw "Input path does not exist: $InputPath"
}
$InputPath = (Resolve-Path -LiteralPath $InputPath).ProviderPath
if ($Watch -and -not (Test-Path -LiteralPath $InputPath -PathType Container)) {
    throw '-Watch requires a directory InputPath.'
}
if ($ffmpeg.CommandType -notin 'Application','ExternalScript' -or
    [IO.Path]::GetExtension($ffmpeg.Source) -notin '.exe','.ps1') {
    throw 'FFmpegPath must resolve to an executable (.exe) or PowerShell wrapper (.ps1).'
}
if (-not ('Soggfy.ConverterProcess' -as [type])) {
    Add-Type -Path (Join-Path $PSScriptRoot 'ConverterProcess.cs')
}

function Invoke-Converter([string[]]$Arguments, [Diagnostics.Stopwatch]$Clock, [long]$BudgetMs) {
    if ($Clock.ElapsedMilliseconds -ge $BudgetMs) { throw 'Conversion timed out; original retained.' }
    $exe = $ffmpeg.Source
    if ([IO.Path]::GetExtension($exe) -eq '.ps1') {
        # EncodedCommand avoids cmd.exe and preserves literal Unicode, quotes,
        # dollar signs and metacharacters when invoking a PowerShell wrapper.
        $tokens = @($exe) + $Arguments | ForEach-Object { "'" + $_.Replace("'", "''") + "'" }
        $command = '$ErrorActionPreference = ''Stop''; $global:LASTEXITCODE = 0; & ' + ($tokens -join ' ') + '; exit $LASTEXITCODE'
        $encoded = [Convert]::ToBase64String([Text.Encoding]::Unicode.GetBytes($command))
        $exe = Join-Path $PSHOME 'pwsh.exe'
        if (-not (Test-Path -LiteralPath $exe)) { $exe = Join-Path $PSHOME 'powershell.exe' }
        $Arguments = @('-NoProfile','-NonInteractive','-EncodedCommand',$encoded)
    }
    $child = $null
    try {
        $child = [Soggfy.ConverterProcess]::new($exe, $Arguments, (Get-Location).ProviderPath)
        while (-not $child.Wait(100)) {
            if ($Clock.ElapsedMilliseconds -ge $BudgetMs) { throw 'Conversion timed out; original retained.' }
        }
        if ($Clock.ElapsedMilliseconds -ge $BudgetMs) { throw 'Conversion timed out; original retained.' }
        return $child.ExitCode
    } finally {
        if ($null -ne $child) { $child.Dispose() }
    }
}

function Convert-One([string]$Path) {
    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) { return }
    $sourceExt = [IO.Path]::GetExtension($Path).TrimStart('.').ToLowerInvariant()
    if ($sourceExt -notin @('ogg','flac')) { return }
    if ($sourceExt -eq $Format) { return }

    # AAC is stored in an M4A/MP4 container so metadata and attached artwork have a proper home.
    $outputExtension = if ($Format -eq 'aac') { 'm4a' } else { $Format }
    $dest = [IO.Path]::ChangeExtension($Path, $outputExtension)
    if (Test-Path -LiteralPath $dest) {
        Write-Verbose "Skipping existing output: $dest"
        return
    }

    $directory = [IO.Path]::GetDirectoryName($dest)
    $baseName = [IO.Path]::GetFileNameWithoutExtension($dest)
    $temp = Join-Path $directory "$baseName.soggfy-converting-$([guid]::NewGuid().ToString('N')).$outputExtension"
    $codec = switch ($Format) {
        'mp3'  { @('-c:a','libmp3lame','-b:a','320k','-id3v2_version','3') }
        'aac'  { @('-c:a','aac','-b:a','256k') }
        'opus' { @('-c:a','libopus','-b:a','192k') }
        'flac' { @('-c:a','flac') }
    }

    # A playable output does not prove all input frames decoded successfully.
    $args = @('-y','-hide_banner','-loglevel','error','-xerror','-abort_on','empty_output','-nostdin','-i',$Path,'-map','0:a:0','-map_metadata','0','-map_metadata','0:s:a:0')
    if ($Format -ne 'opus') {
        $args += @('-map','0:v?','-c:v','copy')
    }
    $args += $codec
    $args += $temp

    $sourceLock = $null
    try {
        # Permit FFmpeg to read, but prevent concurrent writers during conversion.
        $sourceLock = [Soggfy.ConversionSource]::new($Path)
        if ($sourceLock.Length -eq 0) { throw "Source is empty: '$Path'." }
        $budget = if ($TimeoutSeconds) { [long]$TimeoutSeconds * 1000 } else {
            [long][Math]::Min(21600000, 300000 + [Math]::Floor($sourceLock.Length / 65536) * 1000)
        }
        $clock = [Diagnostics.Stopwatch]::StartNew()
        $exitCode = Invoke-Converter $args $clock $budget
        if ($exitCode -ne 0 -or -not (Test-Path -LiteralPath $temp -PathType Leaf) -or
            (Get-Item -LiteralPath $temp).Length -eq 0) {
            throw "FFmpeg failed (exit $exitCode) or produced empty output for '$Path'; original retained."
        }
        $exitCode = Invoke-Converter @('-hide_banner','-loglevel','error','-xerror','-abort_on','empty_output','-nostdin','-i',$temp,'-map','0:a:0','-f','null','-') $clock $budget
        if ($exitCode -ne 0 -or (Get-Item -LiteralPath $temp).Length -eq 0) {
            throw "Converted audio validation failed (exit $exitCode) for '$Path'; original retained."
        }
        # File.Move never overwrites or moves the output inside a raced directory.
        [IO.File]::Move($temp, $dest)
        Write-Host "$Path -> $dest"
        if ($DeleteOriginal) {
            try { $sourceLock.DeleteValidatedSource() }
            catch { Write-Warning "Output saved, but source was retained: $($_.Exception.Message)" }
        }
    } finally {
        if ($null -ne $sourceLock) { $sourceLock.Dispose() }
        if (Test-Path -LiteralPath $temp -PathType Leaf) {
            Remove-Item -LiteralPath $temp -Force -ErrorAction SilentlyContinue
        }
    }
}

$retry = @{}
function Convert-WatchFile([string]$Path) {
    $item = Get-Item -LiteralPath $Path -ErrorAction SilentlyContinue
    if (-not $item -or $item.PSIsContainer) { $retry.Remove($Path); return }
    if ($item.Extension -notin '.ogg','.flac') { return }
    $stamp = "$($item.Length):$($item.LastWriteTimeUtc.Ticks)"
    $previous = $retry[$Path]
    if ($previous -and $previous.Stamp -eq $stamp -and [DateTime]::UtcNow -lt $previous.Next) { return }
    try {
        Convert-One $Path
        $retry.Remove($Path)
    } catch {
        $delay = if ($previous -and $previous.Stamp -eq $stamp) { [Math]::Min(60, $previous.Delay * 2) } else { 2 }
        if ($retry.Count -ge 4096 -and -not $retry.ContainsKey($Path)) {
            $oldest = $retry.Keys | Sort-Object { $retry[$_].Next } | Select-Object -First 1
            $retry.Remove($oldest)
        }
        $retry[$Path] = @{ Stamp = $stamp; Delay = $delay; Next = [DateTime]::UtcNow.AddSeconds($delay) }
        Write-Warning "Conversion deferred for '$Path': $($_.Exception.Message)"
    }
}

function Convert-Tree {
    param([string]$Root)
    if (Test-Path -LiteralPath $Root -PathType Leaf) {
        Convert-One $Root
    } else {
        Get-ChildItem -LiteralPath $Root -File -Recurse -ErrorAction Continue |
            Where-Object { $_.Extension -in '.ogg','.flac' } |
            ForEach-Object {
                if ($Watch) { Convert-WatchFile $_.FullName }
                else { Convert-One $_.FullName }
            }
    }
}

if ($Watch) {
    $watcher = [Soggfy.ConversionWatch]::new($InputPath)
    $reconcileClock = [Diagnostics.Stopwatch]::StartNew()
    $reconciler = $null
    $reconcileFiles = [Collections.Generic.Queue[string]]::new()
    $rescanRequested = $false
    Write-Host "Watching $InputPath for completed Ogg/FLAC captures. Press Ctrl+C to stop."
    try {
        while ($true) {
            if ($watcher.TakeRescan()) { $rescanRequested = $true }
            if ($null -eq $reconciler -and $reconcileFiles.Count -eq 0 -and
                ($rescanRequested -or $reconcileClock.Elapsed.TotalSeconds -ge 60)) {
                $reconciler = [Soggfy.ConversionReconciler]::new($InputPath)
                $rescanRequested = $false
            }

            # Bound both the worklist and each lazy tree-walk step. Only one
            # filesystem entry is converted between watcher-event checks.
            if ($null -ne $reconciler -and $reconcileFiles.Count -lt 64) {
                $batch = $reconciler.NextBatch(64 - $reconcileFiles.Count)
                foreach ($path in $batch.Paths) { $reconcileFiles.Enqueue($path) }
                if ($batch.IsComplete) {
                    $reconciler.Dispose()
                    $reconciler = $null
                    $reconcileClock.Restart()
                }
            }

            $events = $watcher.Drain(1)
            if ($events.Count -gt 0) {
                Convert-WatchFile $events[0]
            } elseif ($reconcileFiles.Count -gt 0) {
                Convert-WatchFile $reconcileFiles.Dequeue()
            } else {
                foreach ($path in @($retry.Keys | Select-Object -First 16)) {
                    if ([DateTime]::UtcNow -ge $retry[$path].Next) {
                        Convert-WatchFile $path
                        break
                    }
                }
            }
            Start-Sleep -Milliseconds 500
        }
    } finally {
        if ($null -ne $reconciler) { $reconciler.Dispose() }
        $watcher.Dispose()
    }
} else {
    Convert-Tree $InputPath
}
