param([switch]$SkipBuild, [switch]$SkipRootCopy, [string]$BuildDirectory = 'build')
$ErrorActionPreference = 'Stop'
$projectRoot = $PSScriptRoot
if (-not $SkipBuild) { & (Join-Path $projectRoot 'build.ps1') -Test -BuildDirectory $BuildDirectory }
$builtExe = Join-Path (Join-Path $projectRoot $BuildDirectory) 'Soulforge.exe'
if (-not (Test-Path -LiteralPath $builtExe)) { throw 'Build Soulforge before packaging.' }
$desktopExe = Join-Path $projectRoot 'Soulforge.exe'
if (-not $SkipRootCopy) { Copy-Item -LiteralPath $builtExe -Destination $desktopExe -Force }
$dist = Join-Path $projectRoot 'dist'
$releaseVersion = [version]((Get-Item -LiteralPath $builtExe).VersionInfo.ProductVersion)
$stage = Join-Path $dist ("Soulforge-Windows-" + $releaseVersion.ToString())
$previews = Join-Path $stage 'Previews'
New-Item -ItemType Directory -Path $previews -Force | Out-Null
$verificationDir = Join-Path $stage 'artifacts'
New-Item -ItemType Directory -Path $verificationDir -Force | Out-Null
foreach ($report in @('benchmark.txt', 'benchmark-0.5.txt', 'combat-probe-0.5.txt', 'combat-probe-campaign-0.5.txt', 'verification.json', 'isolation-verification.json', 'build-test-0.5.log', 'localization-test.log', 'platform-0.5.log')) {
    $reportPath = Join-Path $projectRoot "artifacts\$report"
    if (Test-Path -LiteralPath $reportPath) { Copy-Item -LiteralPath $reportPath -Destination (Join-Path $verificationDir $report) -Force }
}
Copy-Item -LiteralPath $builtExe -Destination (Join-Path $stage 'Soulforge.exe') -Force
Copy-Item -LiteralPath (Join-Path $projectRoot 'README.md') -Destination (Join-Path $stage 'README.md') -Force
$sourceDocs = (Resolve-Path -LiteralPath (Join-Path $projectRoot 'docs')).Path
$docsOutput = [System.IO.Path]::GetFullPath((Join-Path $stage 'docs'))
$workspacePrefix = [System.IO.Path]::GetFullPath($projectRoot).TrimEnd('\') + '\'
if (-not $sourceDocs.StartsWith($workspacePrefix, [System.StringComparison]::OrdinalIgnoreCase) -or -not $docsOutput.StartsWith($workspacePrefix, [System.StringComparison]::OrdinalIgnoreCase)) { throw 'Documentation copy must remain within the project workspace.' }
New-Item -ItemType Directory -Path $docsOutput -Force | Out-Null
Get-ChildItem -LiteralPath $sourceDocs -Force | ForEach-Object { Copy-Item -LiteralPath $_.FullName -Destination $docsOutput -Recurse -Force }
$releaseVersion = [version]((Get-Item -LiteralPath $builtExe).VersionInfo.ProductVersion)
$galleryRoot = Join-Path $projectRoot "screenshots\gallery-$($releaseVersion.Major).$($releaseVersion.Minor)"
if (-not (Test-Path -LiteralPath $galleryRoot)) { $galleryRoot = Join-Path $projectRoot 'screenshots\gallery' }
foreach ($scene in @('title', 'region-3', 'region-11', 'region-12', 'mainland-seam-2', 'mainland-seam-9', 'quests-active', 'quest-accepted-dialogue', 'quest-turn-in-dialogue', 'quests-completed', 'map', 'cavern-0', 'cavern-2', 'settings-zh', 'dialogue-keeper', 'dialogue-ferryman', 'dialogue-unwritten', 'dialogue-after-dawn', 'ending-1', 'ending-2', 'ending-3', 'ending-4', 'character-atlas', 'starbridge-material', 'starbridge-spirit', 'sanctum-material', 'sanctum-spirit')) {
    $preview = Join-Path $galleryRoot "$scene.png"
    if (-not (Test-Path -LiteralPath $preview)) { $preview = Join-Path $galleryRoot "$scene.bmp" }
    if (Test-Path -LiteralPath $preview) { Copy-Item -LiteralPath $preview -Destination (Join-Path $previews ([System.IO.Path]::GetFileName($preview))) -Force }
}
'These images are deterministic renderer fixtures for visual review, not a recorded playthrough.' | Set-Content -LiteralPath (Join-Path $previews 'README.txt') -Encoding UTF8
$checksum = (Get-FileHash -LiteralPath $builtExe -Algorithm SHA256).Hash.ToLowerInvariant()
"$checksum  Soulforge.exe" | Set-Content -LiteralPath (Join-Path $stage 'SHA256.txt') -Encoding ASCII
$archive = Join-Path $dist 'Soulforge-Windows.zip'
$packageFiles = @('Soulforge.exe', 'README.md', 'docs', 'artifacts', 'SHA256.txt', 'Previews') | ForEach-Object { Join-Path $stage $_ }
Compress-Archive -LiteralPath $packageFiles -DestinationPath $archive -CompressionLevel Optimal -Force
if (-not $SkipRootCopy) {
    if ((Get-FileHash -LiteralPath $desktopExe -Algorithm SHA256).Hash -ne (Get-FileHash -LiteralPath $builtExe -Algorithm SHA256).Hash) { throw 'Root executable does not match the tested build.' }
    Write-Host "Ready to play: $desktopExe"
} else { Write-Host 'Root executable left unchanged; portable package prepared.' }
Write-Host "Portable package: $archive"
Write-Host "SHA256: $checksum"
