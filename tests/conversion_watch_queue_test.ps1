$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
Add-Type -Path (Join-Path $PSScriptRoot '../Scripts/ConverterProcess.cs')
function Assert($Condition, [string]$Message) { if (-not $Condition) { throw $Message } }
$root=Join-Path ([IO.Path]::GetTempPath()) ('soggfy-watch-queue-' + [guid]::NewGuid().ToString('N'))
[IO.Directory]::CreateDirectory($root) | Out-Null
$watchRoot=Join-Path $root 'watched'
[IO.Directory]::CreateDirectory($watchRoot) | Out-Null
$watch=$null
try {
    $watch=[Soggfy.ConversionWatch]::new($watchRoot)
    Assert ($watch.TakeRescan()) 'Startup must reconcile'
    Assert (-not $watch.TakeRescan()) 'Rescan flag did not reset'
    # Feed deterministic bursts through the exact callback sink; actual OS event
    # delivery and encoding are exercised separately in manual_watch_test.py.
    $record=$watch.GetType().GetMethod('Record',[Reflection.BindingFlags]'Instance,NonPublic')
    for ($i=0; $i -lt 5000; $i++) { $null=$record.Invoke($watch,@([string](Join-Path $root "$i.flac"))) }
    Assert ($watch.TakeRescan()) 'Overflow did not request reconciliation'
    $paths=$watch.Drain()
    Assert ($paths.Count -eq 4096) 'Queue not bounded to 4096 distinct paths'
    Assert ($watch.Drain().Count -eq 0) 'Drain retained stale events'
    $null=$record.Invoke($watch,@([string](Join-Path $root 'same.ogg')))
    $null=$record.Invoke($watch,@([string](Join-Path $root 'SAME.OGG')))
    $null=$record.Invoke($watch,@([string](Join-Path $root 'ignored.mp3')))
    Assert ($watch.Drain().Count -eq 1) 'Duplicate coalescing or extension filtering failed'
    $failed=$watch.GetType().GetMethod('Failed',[Reflection.BindingFlags]'Instance,NonPublic')
    $null=$failed.Invoke($watch,@($null,[IO.ErrorEventArgs]::new([IO.InternalBufferOverflowException]::new())))
    Assert ($watch.TakeRescan()) 'Watcher error did not request reconciliation'

    $scanRoot=Join-Path $root 'scan'
    for ($directory=0; $directory -lt 4; $directory++) {
        $folder=Join-Path $scanRoot "d$directory"
        [IO.Directory]::CreateDirectory($folder) | Out-Null
        for ($file=0; $file -lt 20; $file++) {
            $extension=if (($file % 3) -eq 0) { '.ogg' } elseif (($file % 3) -eq 1) { '.flac' } else { '.mp3' }
            [IO.File]::WriteAllText((Join-Path $folder "$file$extension"),'fixture')
        }
    }
    $reconciler=[Soggfy.ConversionReconciler]::new($scanRoot)
    $reconciled=[Collections.Generic.List[string]]::new()
    $scanBatches=0
    $interleaved=0
    try {
        do {
            $batch=$reconciler.NextBatch(5)
            Assert ($batch.EntriesVisited -le 5) 'A reconciliation batch exceeded its filesystem-entry budget'
            foreach ($path in $batch.Paths) { $reconciled.Add($path) }
            if ($scanBatches -lt 9) {
                $null=$record.Invoke($watch,@([string](Join-Path $root "during-scan-$scanBatches.flac")))
            }
            $events=$watch.Drain(1)
            if ($events.Count -gt 0) { $interleaved++ }
            $scanBatches++
        } while (-not $batch.IsComplete)
    } finally { $reconciler.Dispose() }
    Assert ($scanBatches -gt 1) 'Reconciliation did not resume across bounded batches'
    Assert ($interleaved -eq 9) 'Watcher events were not drained while reconciliation was in progress'
    Assert ($reconciled.Count -eq 56) 'Reconciliation missed or included unsupported files'

    $watch.Dispose()
    $null=$record.Invoke($watch,@([string](Join-Path $root 'late.flac')))
    Assert ($watch.Drain().Count -eq 0) 'Late callback queued after disposal'
    $watch.Dispose()
    Write-Host 'PASS: bounded watch queue/reconciliation, event fairness, overflow recovery, coalescing and late callbacks'
} finally {
    if ($null -ne $watch) { $watch.Dispose() }
    $resolved=[IO.Path]::GetFullPath($root)
    if ((Split-Path -Parent $resolved) -ne [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\') -or
        (Split-Path -Leaf $resolved) -notmatch '^soggfy-watch-queue-[0-9a-f]{32}$') { throw 'Unsafe test cleanup' }
    Remove-Item -LiteralPath $resolved -Recurse -Force
}

