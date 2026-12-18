$ErrorActionPreference = 'Stop'

$work = Join-Path $env:RUNNER_TEMP 'grass-tcltk'
$prefix = Join-Path $work 'installed'
New-Item $work -ItemType Directory -Force | Out-Null

# Tk 8.6 builds against the matching Tcl sources, including private headers.
$releases = @(
    @{ Name = 'tcl'; Commit = 'a41461296ca77d5f558703d6efd6694232141520';
       SHA256 = 'B4461184488D1BBD218F78C1F96F19C08D02D790B29D6051543C5A4632B74335' }
    @{ Name = 'tk'; Commit = '6dbe68819aac4a22f6f7a143133ce26c5e8d2b05';
       SHA256 = '8C1D775126C39124C89752737C32C23636B3CD308D0445977AEC58CFBC42C46C' }
)
foreach ($release in $releases) {
    $name = $release.Name
    $archive = Join-Path $work "$name.tar.gz"
    $source = Join-Path $work "$name-core-8-6-18"
    $url = "https://codeload.github.com/tcltk/$name/tar.gz/refs/tags/core-8-6-18"
    Invoke-WebRequest $url -OutFile $archive
    if ((Get-FileHash $archive).Hash -ne $release.SHA256) {
        throw "Unexpected hash for the $name archive."
    }
    tar -xzf $archive -C $work
    if ($LASTEXITCODE -ne 0) {
        throw "Unable to extract the $name archive."
    }
    [IO.File]::WriteAllText((Join-Path $source 'manifest.uuid'),
        "git-$($release.Commit)`r`n", [Text.Encoding]::ASCII)
}

$vswhere = "${env:ProgramFiles(x86)}/Microsoft Visual Studio/Installer/vswhere.exe"
$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (!$vs) {
    throw 'The Visual C++ toolset is required to build Tcl and Tk.'
}
$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars64.bat'
$tcl = Join-Path $work 'tcl-core-8-6-18'
$tk = Join-Path $work 'tk-core-8-6-18'
$batch = Join-Path $work 'build.cmd'
@"
@echo off
call "$vcvars" || exit /b 1
cd /d "$tcl\win" || exit /b 1
nmake -nologo -f makefile.vc release INSTALLDIR="$prefix" || exit /b 1
nmake -nologo -f makefile.vc install INSTALLDIR="$prefix" || exit /b 1
cd /d "$tk\win" || exit /b 1
nmake -nologo -f makefile.vc release TCLDIR="$tcl" INSTALLDIR="$prefix" || exit /b 1
nmake -nologo -f makefile.vc install TCLDIR="$tcl" INSTALLDIR="$prefix" || exit /b 1
"@ | Set-Content -Path $batch -Encoding ascii
& $batch
if ($LASTEXITCODE -ne 0) {
    throw 'The Tcl and Tk SDK build failed.'
}
"CMAKE_PREFIX_PATH=$prefix" >> $env:GITHUB_ENV
"GRASS_TCL_SOURCE_DIR=$tcl" >> $env:GITHUB_ENV
"GRASS_TK_SOURCE_DIR=$tk" >> $env:GITHUB_ENV
