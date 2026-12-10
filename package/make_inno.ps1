# SPDX-FileCopyrightText: Euro-Office contributors
# Modified by Euro-Office contributors, see MODIFICATIONS.txt

param (
    [System.Version]$Version = "0.0.0.0",
    [string]$Arch = "x64",
    [string]$Target,
    [string]$CompanyName = "Euro-Office",
    [string]$ProductName = "DesktopEditors",
    [string]$BuildDir,
    [string]$BrandingDir,
    [switch]$Sign,
    [string]$CertName = "",
    [string]$TimestampServer = "http://timestamp.digicert.com",
    # Full signtool argument list, see make.ps1.
    [string[]]$SignArgs,
    # Offline help is still ONLYOFFICE-branded and disabled in the editors, so
    # it is left out by default. -WithHelp embeds it again.
    [switch]$WithHelp,
    [switch]$Debug
)

$ErrorActionPreference = "Stop"

if (-not $SignArgs) {
    $SignArgs = "/fd", "sha256", "/a", "/n", $CertName,
                "/tr", $TimestampServer, "/td", "sha256"
}

Set-Location $PSScriptRoot

if (-not $BuildDir) {
    $BuildDir = "build\$Arch"
}
if (-not (Test-Path "$BuildDir")) {
    Write-Error "Path `"$BuildDir`" does not exist"
}
$InnoFile = switch ($Target) {
    "commercial" { "$ProductName-Enterprise-$Version-$Arch.exe" }
    "standalone" { "$ProductName-Standalone-$Version-$Arch.exe" }
    "update"     { "$ProductName-Update-$Version-$Arch.exe" }
    "xp"         { "$ProductName-XP-$Version-$Arch.exe" }
    default      { "$ProductName-$Version-$Arch.exe" }
}

Write-Host @"
Version     = $Version
Arch        = $Arch
Target      = $Target
CompanyName = $CompanyName
ProductName = $ProductName
BuildDir    = $BuildDir
BrandingDir = $BrandingDir
Sign        = $Sign
InnoFile    = $InnoFile
"@

####

Write-Host "`n[ Get Inno Setup path ]"

if ($env:INNOPATH) {
    $InnoPath = $env:INNOPATH
}
elseif ($Target -notlike "xp*") {
    $RegPath = "HKLM:\SOFTWARE\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\Inno Setup 6_is1"
    $InnoPath = (Get-ItemProperty $RegPath)."Inno Setup: App Path"
}
elseif ($Target -like "xp*") {
    $RegPath = "HKLM:\SOFTWARE\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\Inno Setup 5_is1"
    $InnoPath = (Get-ItemProperty $RegPath)."Inno Setup: App Path"
}
$InnoPath
$env:Path = "$InnoPath;$env:Path"

####

if ($Target -notlike "*update") {
    Write-Host "`n[ Download VCRedist $Arch ]"

    $VCRedist = "inno\vc_redist.$Arch.exe"
    $VCRedistUrl = switch -Wildcard ("$Arch-$Target") {
        # Microsoft Visual C++ 2015-2019 Redistributable - 14.27.29114
        "x64-xp" { "https://download.visualstudio.microsoft.com/download/pr/722d59e4-0671-477e-b9b1-b8da7d4bd60b/591CBE3A269AFBCC025681B968A29CD191DF3C6204712CBDC9BA1CB632BA6068/VC_redist.x64.exe"; Break }
        "x86-xp" { "https://download.visualstudio.microsoft.com/download/pr/c168313d-1754-40d4-8928-18632c2e2a71/D305BAA965C9CD1B44EBCD53635EE9ECC6D85B54210E2764C8836F4E9DEFA345/VC_redist.x86.exe"; Break }
        # Microsoft Visual C++ 2015-2022 Redistributable
        default  { "https://aka.ms/vs/17/release/vc_redist.$Arch.exe" }
    }
    if ((-not (Test-Path "$VCRedist")) -or `
        (-not (Get-Item "$VCRedist").VersionInfo.ProductVersion)) {
        Write-Host "DOWNLOAD: $VCRedistUrl"
        $WebClient = New-Object System.Net.WebClient
        $WebClient.DownloadFile($VCRedistUrl, "$VCRedist")
    }

    Write-Host "Version: $((Get-Item $VCRedist).VersionInfo.ProductVersion)"
    if (-not (Get-Item $VCRedist).VersionInfo.ProductVersion) { throw }
}

####

Push-Location "inno"

if ($Target -notlike "*update") {
    Write-Host "`n[ Create package.config ]"

    Write-Host "WRITE: package.config"
    Write-Output "package=exe" | Out-File -Encoding ASCII "package.config"
}

####

Write-Host "`n[ Build Inno Setup project ]"

$IssFile = "common.iss"
$InnoArgs = "/DVERSION=$Version",
            "/DARCH=$Arch"
if ($BrandingDir) {
    $InnoArgs += "/DBRANDING_DIR=$BrandingDir"
}
if ($CompanyName -eq "Euro-Office") {
    $InnoArgs += "/D_EuroOffice"
}
switch ($Target) {
    "commercial" {
        $InnoArgs += "/DPACKAGE_EDITION=Enterprise"
    }
    "standalone" {
        $InnoArgs += "/DPACKAGE_EDITION=Standalone"
        if ($WithHelp) { $InnoArgs += "/DEMBED_HELP" }
    }
    "xp" {
        $InnoArgs += "/DPACKAGE_EDITION=XP", "/D_WIN_XP"
        if ($WithHelp) { $InnoArgs += "/DEMBED_HELP" }
    }
    "update" {
        $InnoArgs += "/DTARGET_NAME=$CompanyName-$ProductName-$Version-$Arch"
        $IssFile = "update_common.iss"
    }
}
if ($Sign) {
    # Inno expands $q to a quote and $f to the (already quoted) file name.
    $InnoSignArgs = ($SignArgs | ForEach-Object {
        if ($_ -match '\s') { "`$q$_`$q" } else { $_ }
    }) -join " "
    $InnoArgs += "/DSIGN",
        "/Sbyparam=signtool sign $InnoSignArgs /v `$f"
}
if ($Debug) {
    $InnoArgs += "/DPREPROCSAVE"
}

Write-Host "iscc $InnoArgs $IssFile"
& iscc $InnoArgs $IssFile
if ($LastExitCode -ne 0) { throw }

Pop-Location
