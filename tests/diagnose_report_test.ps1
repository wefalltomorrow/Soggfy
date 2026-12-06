$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
function Assert($Condition, [string]$Message) { if (-not $Condition) { throw $Message } }
$testRoot=Join-Path ([IO.Path]::GetTempPath()) ('soggfy-diagnose-test-' + [guid]::NewGuid().ToString('N'))
try {
    $spotify=Join-Path $testRoot 'spotify'
    $save=Join-Path $testRoot 'save'
    [IO.Directory]::CreateDirectory($spotify) | Out-Null
    [IO.Directory]::CreateDirectory($save) | Out-Null
    [IO.File]::WriteAllText((Join-Path $spotify 'Spotify.exe'),'fixture executable')
    [IO.File]::WriteAllText((Join-Path $spotify 'version.dll'),'fixture proxy')
    [IO.File]::WriteAllText((Join-Path $spotify 'version.dll.soggfy-backup'),'fixture original')
    [IO.File]::WriteAllText((Join-Path $spotify 'SpotifyHistory.ini'),('Save Location=' + $save + [Environment]::NewLine))
    [IO.File]::WriteAllLines((Join-Path $save 'Soggfy.log'),[string[]](1..85 | ForEach-Object { "activity-$_" }))
    [IO.File]::WriteAllLines((Join-Path $save 'Soggfy-diagnostics.log'),[string[]](1..85 | ForEach-Object { "diagnostic-$_" }))
    $report=Join-Path $testRoot 'generated/nested/report.txt'
    & (Join-Path $PSScriptRoot '../Scripts/Diagnose.ps1') -SpotifyPath $spotify -OutputPath $report
    $text=[IO.File]::ReadAllText($report)
    $reportLines=[IO.File]::ReadAllLines($report)
    $dllHash=(Get-FileHash -LiteralPath (Join-Path $spotify 'version.dll') -Algorithm SHA256).Hash
    Assert ($text.Contains('Spotify.exe: present')) 'Report omitted present Spotify.exe'
    Assert ($text.Contains('Spotify file version:')) 'Report omitted Spotify version fields'
    Assert ($text.Contains('version.dll: present')) 'Report omitted present proxy'
    Assert ($text.Contains("version.dll SHA256: $dllHash")) 'Report contained the wrong DLL digest'
    Assert ($text.Contains('pre-Soggfy version.dll backup: True')) 'Report omitted original-backup state'
    Assert ($text.Contains("Resolved save root: $save")) 'Report did not resolve the configured save root'
    Assert (($reportLines -contains '  activity-6') -and ($reportLines -contains '  activity-85') -and -not ($reportLines -contains '  activity-5')) 'Activity log tail was not limited to the latest 80 lines'
    Assert (($reportLines -contains '  diagnostic-6') -and ($reportLines -contains '  diagnostic-85') -and -not ($reportLines -contains '  diagnostic-5')) 'Diagnostic log tail was not limited to the latest 80 lines'

    $missing=Join-Path $testRoot 'missing-install'
    [IO.Directory]::CreateDirectory($missing) | Out-Null
    $missingSave=Join-Path $testRoot 'missing-save'
    [IO.File]::WriteAllText((Join-Path $missing 'SpotifyHistory.ini'),('Save Location=' + $missingSave + [Environment]::NewLine))
    $missingReport=Join-Path $testRoot 'missing-report.txt'
    & (Join-Path $PSScriptRoot '../Scripts/Diagnose.ps1') -SpotifyPath $missing -OutputPath $missingReport
    $missingText=[IO.File]::ReadAllText($missingReport)
    Assert ($missingText.Contains('Spotify.exe: MISSING')) 'Missing Spotify executable was not reported'
    Assert ($missingText.Contains('version.dll: MISSING')) 'Missing proxy was not reported'
    Assert ($missingText.Contains('Log not found:')) 'Missing logs were not reported'

    $blocker=Join-Path $testRoot 'output-blocker'
    [IO.File]::WriteAllText($blocker,'preserve')
    $outputFailed=$false
    try { & (Join-Path $PSScriptRoot '../Scripts/Diagnose.ps1') -SpotifyPath $missing -OutputPath (Join-Path $blocker 'report.txt') }
    catch { $outputFailed=$true }
    Assert $outputFailed 'Unwritable report destination did not return an error'
    Assert ([IO.File]::ReadAllText($blocker) -eq 'preserve') 'Failed output changed the existing blocker file'
    Write-Host 'PASS: diagnostics report content, 80-line tails, missing files/logs, directory creation and output failures'
} finally {
    $resolved=[IO.Path]::GetFullPath($testRoot)
    $temp=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
    if ((Split-Path -Parent $resolved) -ne $temp -or (Split-Path -Leaf $resolved) -notmatch '^soggfy-diagnose-test-[0-9a-f]{32}$') { throw 'Unsafe diagnostics-test cleanup' }
    if (Test-Path -LiteralPath $resolved) { Remove-Item -LiteralPath $resolved -Recurse -Force }
}
