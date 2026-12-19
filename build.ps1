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
$sources = @('main.cpp', 'audio.cpp', 'game.cpp', 'world.cpp', 'story.cpp', 'i18n.cpp', 'render.cpp') | ForEach-Object { Join-Path $projectRoot "src\$_" }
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
    & $compilerPath '-std=c++17' '-O2' '-Wall' '-Wextra' '-static' '-static-libgcc' '-static-libstdc++' '-municode' '-mwindows' @sources $resourceObject '-o' $outputPath '-lgdi32' '-luser32' '-lwinmm' '-lshell32' '-lmsimg32' '-limm32'
    if ($LASTEXITCODE -ne 0) { throw "C++ compilation failed (exit $LASTEXITCODE)." }
    if ($Test) {
        $testOutputPath = Join-Path $outputDir 'SoulforgeTests.exe'
        $testSources = @((Join-Path $projectRoot 'tests\progression_tests.cpp'), (Join-Path $projectRoot 'src\game.cpp'), (Join-Path $projectRoot 'src\world.cpp'), (Join-Path $projectRoot 'src\story.cpp'), (Join-Path $projectRoot 'src\i18n.cpp'))
        & $compilerPath '-std=c++17' '-O2' '-Wall' '-Wextra' '-D_GLIBCXX_ASSERTIONS' '-static' '-static-libgcc' '-static-libstdc++' '-I' (Join-Path $projectRoot 'src') @testSources '-o' $testOutputPath
        if ($LASTEXITCODE -ne 0) { throw "Test compilation failed (exit $LASTEXITCODE)." }
        $localizationOutputPath = Join-Path $outputDir 'SoulforgeLocalizationTests.exe'
        $localizationSources = @((Join-Path $projectRoot 'tests\localization_tests.cpp'), (Join-Path $projectRoot 'src\game.cpp'), (Join-Path $projectRoot 'src\world.cpp'), (Join-Path $projectRoot 'src\story.cpp'), (Join-Path $projectRoot 'src\i18n.cpp'))
        & $compilerPath '-std=c++17' '-O2' '-Wall' '-Wextra' '-D_GLIBCXX_ASSERTIONS' '-static' '-static-libgcc' '-static-libstdc++' '-I' (Join-Path $projectRoot 'src') @localizationSources '-o' $localizationOutputPath
        if ($LASTEXITCODE -ne 0) { throw "Localization test compilation failed (exit $LASTEXITCODE)." }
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
    & $testOutputPath
    if ($LASTEXITCODE -ne 0) { throw "Progression tests failed (exit $LASTEXITCODE)." }
    & $localizationOutputPath
    if ($LASTEXITCODE -ne 0) { throw "Localization tests failed (exit $LASTEXITCODE)." }
}
if ($Run) { Start-Process -FilePath $outputPath -WorkingDirectory $projectRoot }
