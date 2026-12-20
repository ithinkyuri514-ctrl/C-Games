param([switch]$Run, [switch]$Test, [string]$BuildDirectory = 'build')
$ErrorActionPreference = 'Stop'
$projectRoot = $PSScriptRoot
$compiler = Get-Command g++.exe -ErrorAction SilentlyContinue
if ($compiler) {
    $compilerPath = $compiler.Source
} else {
    $candidates = @(
        (Join-Path $env:LOCALAPPDATA 'msys64\ucrt64\bin\g++.exe'),
        'C:\msys64\ucrt64\bin\g++.exe',
        'C:\msys64\mingw64\bin\g++.exe'
    )
    $compilerPath = $candidates | Where-Object { Test-Path -LiteralPath $_ } | Select-Object -First 1
}
if (-not $compilerPath) { throw 'A MinGW-w64 C++17 compiler is required. Install MSYS2 UCRT64 GCC, or use CMake with Visual Studio.' }
$outputDir = Join-Path $projectRoot $BuildDirectory
New-Item -ItemType Directory -Path $outputDir -Force | Out-Null
$outputPath = Join-Path $outputDir 'Soulforge.exe'
$core = @('game.cpp','tow.cpp','rooftops.cpp','duet.cpp','harbor.cpp','palm.cpp','arcades.cpp','ferry.cpp','fathoms.cpp','bell.cpp','relay.cpp','cage.cpp','west.cpp','world.cpp','story.cpp','i18n.cpp','score.cpp','chronicle.cpp',
    'chronicle_save.cpp','chronicle_text.cpp','chronicle_combat.cpp','machines.cpp','backpack.cpp','hearth.cpp','lanterns.cpp','wild.cpp','rites.cpp','tide.cpp','tram.cpp','wake.cpp','wake_combat.cpp','wake_world.cpp') |
    ForEach-Object { Join-Path $projectRoot "src\$_" }
$sources = @('main.cpp','audio.cpp') | ForEach-Object { Join-Path $projectRoot "src\$_" }
foreach ($source in $sources) { if (-not (Test-Path -LiteralPath $source)) { throw "Missing source: $source" } }
$compilerDir = Split-Path -Parent $compilerPath
$previousPath = $env:PATH
try {
    $env:PATH = "$compilerDir;$previousPath"
    $resourceCompiler = Join-Path $compilerDir 'windres.exe'
    if (-not (Test-Path -LiteralPath $resourceCompiler)) { throw 'The MinGW-w64 windres resource compiler is required to embed the application icon.' }
    $resourceObject = Join-Path $outputDir 'soulforge-res.o'
    & $resourceCompiler '-I' (Join-Path $projectRoot 'assets') (Join-Path $projectRoot 'assets\soulforge.rc') '-O' 'coff' '-o' $resourceObject
    if ($LASTEXITCODE -ne 0) { throw "Resource compilation failed (exit $LASTEXITCODE)." }
    $common = @('-std=c++17','-O2','-Wall','-Wextra','-D_GLIBCXX_ASSERTIONS','-I',(Join-Path $projectRoot 'src'))
    $runtime = @('-static','-static-libgcc','-static-libstdc++')
    $objects = foreach ($unit in $core) {
        $file = Join-Path $outputDir (([IO.Path]::GetFileNameWithoutExtension($unit)) + '.o')
        & $compilerPath @common '-c' $unit '-o' $file
        if ($LASTEXITCODE -ne 0) { throw "Cannot compile $unit" }
        $file
    }
    $art = Join-Path $outputDir 'render.o'
    & $compilerPath @common '-c' (Join-Path $projectRoot 'src\render.cpp') '-o' $art
    if ($LASTEXITCODE -ne 0) { throw 'Cannot compile the renderer.' }
    & $compilerPath @common @runtime '-municode' '-mwindows' @sources $art @objects $resourceObject '-o' $outputPath '-lgdi32' '-luser32' '-lwinmm' '-lshell32' '-lmsimg32' '-limm32'
    if ($LASTEXITCODE -ne 0) { throw "C++ compilation failed (exit $LASTEXITCODE)." }
    if ($Test) {
        $suites = [ordered]@{
            SoulforgeTests='progression_tests.cpp'
            SoulforgeLocalizationTests='localization_tests.cpp'
            SoulforgeField='adventure_tests.cpp'
            SoulforgePilot='long_night_probe.cpp'
            SoulforgeSeven='seven_names_probe.cpp'
            SoulforgeCombatProbe='combat_probe.cpp'
            SoulforgeScore='score_tests.cpp'
            SoulforgeBell='bell_tests.cpp'
            SoulforgeMotion='motion_tests.cpp'
        }
        foreach ($suite in $suites.Keys) {
            $testOutput = Join-Path $outputDir ($suite + '.exe')
            $unit = Join-Path $projectRoot ('tests\' + $suites[$suite])
            $extra = @()
            if ($suite -eq 'SoulforgeMotion') { $extra += $art }
            & $compilerPath @common @runtime $unit @extra @objects '-o' $testOutput
            if ($LASTEXITCODE -ne 0) { throw "Cannot compile $unit" }
        }
    }
} finally { $env:PATH = $previousPath }
Write-Host "Built: $outputPath"
if ($Test) {
    $process = Start-Process -FilePath $outputPath -ArgumentList '--smoke-test' -WorkingDirectory $projectRoot -WindowStyle Hidden -Wait -PassThru
    Get-Content -LiteralPath (Join-Path $projectRoot 'smoke-test.log')
    if ($process.ExitCode -ne 0) { throw "Smoke test failed (exit $($process.ExitCode))." }
    $platformTest = Start-Process -FilePath $outputPath -ArgumentList '--platform-test' -WorkingDirectory $projectRoot -WindowStyle Hidden -Wait -PassThru
    Get-Content -LiteralPath (Join-Path $projectRoot 'platform-test.log')
    if ($platformTest.ExitCode -ne 0) { throw "Platform regression failed (exit $($platformTest.ExitCode))." }
    foreach ($suite in $suites.Keys) {
        $testOutput = Join-Path $outputDir ($suite + '.exe')
        if ($suite -eq 'SoulforgePilot') {
            & $testOutput 3468 2 1
            if ($LASTEXITCODE -ne 0) { throw 'First two cases failed.' }
            & $testOutput 3468 2 1 0 1
        }
        elseif ($suite -eq 'SoulforgeCombatProbe') {
            & $testOutput
            if ($LASTEXITCODE -ne 0) { throw "Mainland probe failed." }
            & $testOutput --campaign-build
        } else { & $testOutput }
        if ($LASTEXITCODE -ne 0) { throw "$suite failed (exit $LASTEXITCODE)." }
    }
}
if ($Run) { Start-Process -FilePath $outputPath -WorkingDirectory $projectRoot }
