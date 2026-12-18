# Windows PowerShell + the in-box .NET Framework compiler, no package restore.
param(
    [string]$OutDir = (Join-Path $PSScriptRoot '..\build\bin\Release'),
    [string]$ObjDir = (Join-Path $PSScriptRoot '..\build\launcher-obj')
)
$ErrorActionPreference = 'Stop'
$fx = Join-Path $env:WINDIR 'Microsoft.NET\Framework\v4.0.30319'
$csc = Join-Path $fx 'csc.exe'
$wpf = Join-Path $fx 'WPF'
if (!(Test-Path -LiteralPath $csc)) { throw 'The .NET Framework 4.x compiler is required.' }
New-Item -ItemType Directory -Force -Path $ObjDir, $OutDir | Out-Null
$out = Join-Path $OutDir 'Launcher.exe'
$bundle = Join-Path $ObjDir 'Launcher.g.resources'
$assets = New-Object System.Resources.ResourceWriter($bundle)
try {
    foreach ($path in 'Fonts\Oxanium-SemiBold.ttf','Fonts\Exo2-SemiBold.ttf','Artwork\Moscow.png','Artwork\logo.png') {
        $key = $path.ToLowerInvariant().Replace('\','/')
        $assets.AddResource($key, [IO.File]::OpenRead((Join-Path $PSScriptRoot $path)), $true)
    }
    $assets.Generate()
} finally { $assets.Dispose() }

# Use the source checkout as the comparison base. ZIP builds link to the commit history.
$revision = ''
if ((Test-Path -LiteralPath (Join-Path $PSScriptRoot '..\.git')) -and (Get-Command git.exe -ErrorAction SilentlyContinue)) {
    $id = git.exe -C "$PSScriptRoot\.." rev-parse --verify HEAD
    if ($LASTEXITCODE -eq 0 -and $id -match '^[a-f0-9]{40}$') { $revision = $id }
}
$buildInfo = Join-Path $ObjDir 'SourceRevision.cs'
[IO.File]::WriteAllText($buildInfo, ('namespace OpenLRC { static class Build { public const string Revision = "' + $revision + '"; } }'))

$icon = Join-Path $PSScriptRoot 'Artwork\OpenLRC.ico'
$compilerArgs = @(
    '/nologo', '/codepage:65001', '/target:winexe', '/optimize+', '/platform:x86', "/out:$out",
    "/win32icon:$icon", "/resource:$bundle,Launcher.g.resources",
    "/resource:$PSScriptRoot\Launcher.xaml,OpenLRC.Launcher.xaml",
    "/resource:$PSScriptRoot\Fonts\Exo2-OFL.txt,OpenLRC.Exo2-OFL.txt",
    "/resource:$PSScriptRoot\Fonts\Oxanium-OFL.txt,OpenLRC.Oxanium-OFL.txt",
    "/reference:$wpf\PresentationFramework.dll", "/reference:$wpf\PresentationCore.dll",
    "/reference:$wpf\WindowsBase.dll", "/reference:$fx\System.Xaml.dll",
    "$PSScriptRoot\OpenLRCLauncher.cs", "$PSScriptRoot\Settings.cs", "$PSScriptRoot\RainScene.cs", $buildInfo
)
# MSBuild can export unresolved native SDK paths. csc only needs the references above.
$nativeLib = $env:LIB
try {
    $env:LIB = $null
    & $csc @compilerArgs
    if ($LASTEXITCODE -ne 0) { throw "Launcher build failed: $LASTEXITCODE" }
} finally { $env:LIB = $nativeLib }
Write-Output "Built launcher: $out"
