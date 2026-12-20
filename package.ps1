param(
    [switch]$SkipBuild,
    [switch]$SkipRootCopy,
    [switch]$SkipSource,
    [string]$BuildDirectory = 'build'
)
$ErrorActionPreference = 'Stop'
$projectRoot = $PSScriptRoot
if (-not $SkipBuild) { & (Join-Path $projectRoot 'build.ps1') -Test -BuildDirectory $BuildDirectory }
$build = Join-Path $projectRoot $BuildDirectory
$builtExe = Join-Path $build 'Soulforge.exe'
if (-not (Test-Path -LiteralPath $builtExe -PathType Leaf)) { throw 'Build Soulforge before packaging.' }
$product = [version]((Get-Item -LiteralPath $builtExe).VersionInfo.ProductVersion)
$version = $product.ToString(3)
$dist = Join-Path $projectRoot 'dist'
$stage = Join-Path $dist ("Soulforge-Windows-" + $version)
New-Item -ItemType Directory -Path $stage -Force | Out-Null
$checksum = (Get-FileHash -LiteralPath $builtExe -Algorithm SHA256).Hash.ToLowerInvariant()
$portable = [ordered]@{}
$source = [ordered]@{}
Add-Type -AssemblyName System.IO.Compression
Add-Type -AssemblyName System.IO.Compression.FileSystem

# Archive exactly this run's inputs. The staging folder may also contain older
# reports, screenshots, logs or saves left by a portable player.
function Add-PortableFile([string]$Relative, [string]$From) {
    $to = Join-Path $stage $Relative
    New-Item -ItemType Directory -Path (Split-Path -Parent $to) -Force | Out-Null
    Copy-Item -LiteralPath $From -Destination $to -Force
    $portable[$Relative] = $to
}
function Write-SoulforgeZip([string]$Archive, $Files) {
    $temp = Join-Path $dist ([Guid]::NewGuid().ToString('N') + '.zip')
    $zip = [IO.Compression.ZipFile]::Open($temp, [IO.Compression.ZipArchiveMode]::Create)
    try {
        foreach ($key in $Files.Keys) {
            [IO.Compression.ZipFileExtensions]::CreateEntryFromFile(
                $zip, $Files[$key], $key.Replace('\','/'), [IO.Compression.CompressionLevel]::Optimal
            ) | Out-Null
        }
    } finally { $zip.Dispose() }
    if (Test-Path -LiteralPath $Archive) {
        $old = Join-Path $dist ([Guid]::NewGuid().ToString('N') + '.bak')
        [IO.File]::Replace($temp, $Archive, $old)
        Remove-Item -LiteralPath $old
    } else { [IO.File]::Move($temp, $Archive) }
    Write-Host "$Archive ($($Files.Count) files)"
}
Add-PortableFile 'Soulforge.exe' $builtExe
Add-PortableFile 'README.md' (Join-Path $projectRoot 'README.md')
foreach ($doc in Get-ChildItem -LiteralPath (Join-Path $projectRoot 'docs') -File -Filter '*.md' | Sort-Object Name) {
    $key = 'docs/' + $doc.Name
    Add-PortableFile $key $doc.FullName
    $source[$key] = $doc.FullName
}
# Ship the screenshots referenced by the guides. Never scoop up a previous
# local gallery, playtest report or a personal recording from the workspace.
foreach ($name in @('boatyard.png','inn-matter.png','inn-spirit.png','guardian.png')) {
    $key = "docs/images/$name"
    $from = Join-Path $projectRoot $key
    Add-PortableFile $key $from
    $source[$key] = $from
}
$portable['SHA256.txt'] = Join-Path $stage 'SHA256.txt'
"$checksum  Soulforge.exe" | Set-Content -LiteralPath $portable['SHA256.txt'] -Encoding ASCII
if ((Get-FileHash -LiteralPath $portable['Soulforge.exe']).Hash -ne $checksum) { throw 'Staged file mismatch.' }
Write-SoulforgeZip (Join-Path $dist 'Soulforge-Windows.zip') $portable
if (-not $SkipSource) {
    foreach ($name in @('README.md','CMakeLists.txt','build.ps1','package.ps1','.gitignore','.gitattributes')) {
        $source[$name] = Join-Path $projectRoot $name
    }
    $types = [ordered]@{
        src = @('.h','.inc','.cpp')
        tests = @('.cpp','.h','.inc')
        tools = @('.py')
        assets = @('.rc','.manifest','.ico')
    }
    foreach ($dir in $types.Keys) {
        foreach ($unit in Get-ChildItem -LiteralPath (Join-Path $projectRoot $dir) -File | Sort-Object Name) {
            if ($unit.Extension -in $types[$dir]) { $source["$dir/$($unit.Name)"] = $unit.FullName }
        }
    }
    Write-SoulforgeZip (Join-Path $dist "Soulforge-Source-$version.zip") $source
}
if (-not $SkipRootCopy) {
    $desktopExe = Join-Path $projectRoot 'Soulforge.exe'
    Copy-Item -LiteralPath $builtExe -Destination $desktopExe -Force
    if ((Get-FileHash -LiteralPath $desktopExe).Hash -ne $checksum) { throw 'Root copy mismatch.' }
    Write-Host "Ready to play: $desktopExe"
}
Write-Host "SHA256: $checksum"
