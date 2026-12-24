[CmdletBinding()]
param(
    [Parameter(Position=0)]
    [ValidateSet("Check","Generate","Build","Smoke","Play","Editor","Package")]
    [string]$Action = "Check",
    [string]$EngineRoot = $env:UE_ROOT
)
$ErrorActionPreference = 'Stop'
$ProjectDir = Split-Path $PSScriptRoot -Parent
$Project = Join-Path $ProjectDir 'ProjectLingQi.uproject'
$Series = (Get-Content -LiteralPath $Project -Raw -Encoding UTF8 | ConvertFrom-Json).EngineAssociation
$LogDir = Join-Path $ProjectDir 'Saved\Logs'
New-Item -ItemType Directory -Force -Path $LogDir | Out-Null
$Stamp = Get-Date -Format 'yyyyMMdd-HHmmss-fff'

function Find-LingQiEngine {
    if ($EngineRoot) { return $EngineRoot }
    $Candidates = @()
    $Key = "HKLM:\SOFTWARE\EpicGames\Unreal Engine\$Series"
    $Candidates += Get-ItemPropertyValue -Path $Key -Name InstalledDirectory -ErrorAction SilentlyContinue
    $List = Join-Path $env:ProgramData 'Epic\UnrealEngineLauncher\LauncherInstalled.dat'
    if (Test-Path -LiteralPath $List) {
        $Installs = (Get-Content -Raw -LiteralPath $List -Encoding UTF8 | ConvertFrom-Json).InstallationList
        $Candidates += $Installs | Where-Object AppName -eq "UE_$Series" | Select-Object -ExpandProperty InstallLocation
    }
    $Candidates += @("E:\EpicGames\UE_$Series","E:\Epic Games\UE_$Series","E:\UE_$Series",
        "D:\Epic Games\UE_$Series","$env:ProgramFiles\Epic Games\UE_$Series")
    foreach ($Entry in $Candidates) {
        if ($Entry -and (Test-Path -LiteralPath (Join-Path $Entry 'Engine\Build\Build.version'))) { return $Entry }
    }
}

function Invoke-LingQiNative([string]$Tool, [string[]]$Arguments, [string]$LogName) {
    Write-Host "Running $Tool $Arguments"
    & $Tool @Arguments | Tee-Object -FilePath (Join-Path $LogDir "$Stamp-$LogName.log") | Out-Host
    if ($LASTEXITCODE -ne 0) { throw "$LogName failed, exit $LASTEXITCODE" }
}

function Test-LingQiScenario([string]$Exe, [string]$ProjectArgument, [string]$Scenario, [string]$Marker) {
    $Log = Join-Path $LogDir "$Stamp-$([IO.Path]::GetFileNameWithoutExtension($Exe))-$Scenario.log"
    $Params = @('-game',"-LingQi$Scenario",'-NullRHI','-NoSound','-NoSplash','-Unattended',
        '-NoP4','-NoLiveCoding','-UseFixedTimeStep','-FPS=60',("-abslog=" + '"' + $Log + '"'))
    if ($ProjectArgument) { $Params = @(('"' + $ProjectArgument + '"')) + $Params }
    Write-Host "Running $Exe $Params"
    $Process = Start-Process -FilePath $Exe -ArgumentList $Params -WorkingDirectory $ProjectDir -WindowStyle Hidden -PassThru
    if (-not $Process.WaitForExit(900000)) {
        throw "Smoke timed out after 15 min. Inspect PID $($Process.Id) and $Log before retrying."
    }
    if ($Process.ExitCode -ne 0 -or !(Test-Path -LiteralPath $Log) -or
        !(Select-String -LiteralPath $Log -SimpleMatch "$Marker PASS" -Quiet) -or
        (Select-String -LiteralPath $Log -Pattern 'LQ_(SMOKE|COMBAT|DUEL|LEVEL|GUARDIAN|BOND|TRIAL|MENU) FAIL|Fatal error:|Assertion failed:|Ensure condition failed:' -Quiet)) {
        throw "$Scenario not verified. Exit $($Process.ExitCode). Inspect $Log"
    }
    Write-Host "Verified $Marker PASS in $Log"
}

function Test-LingQiGame([string]$Exe, [string]$ProjectArgument) {
    Test-LingQiScenario $Exe $ProjectArgument 'Smoke' 'LQ_SMOKE'
    Test-LingQiScenario $Exe $ProjectArgument 'Combat' 'LQ_COMBAT'
    Test-LingQiScenario $Exe $ProjectArgument 'Duel' 'LQ_DUEL'
    Test-LingQiScenario $Exe $ProjectArgument 'Level' 'LQ_LEVEL'
    Test-LingQiScenario $Exe $ProjectArgument 'Guardian' 'LQ_GUARDIAN'
    Test-LingQiScenario $Exe $ProjectArgument 'Bond' 'LQ_BOND'
    Test-LingQiScenario $Exe $ProjectArgument 'Trial' 'LQ_TRIAL'
    Test-LingQiScenario $Exe $ProjectArgument 'Menu' 'LQ_MENU'
}

try {
    Write-Host "LingQi / $Action / Win64 / UE $Series"
    $Unreal = Find-LingQiEngine
    $VSWhere = Join-Path ([Environment]::GetFolderPath('ProgramFilesX86')) 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (Test-Path -LiteralPath $VSWhere) {
        $VS = & $VSWhere -latest -products '*' -version '[17.0,18.0)' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        Write-Host "VS 2022 C++: $VS"
    }
    $Kits = Get-ItemPropertyValue 'HKLM:\SOFTWARE\Microsoft\Windows Kits\Installed Roots' -Name KitsRoot10 -ErrorAction SilentlyContinue
    if ($Kits) {
        $Headers = Get-ChildItem -Path (Join-Path $Kits 'Include\*\um\Windows.h') -ErrorAction SilentlyContinue
        Write-Host "SDK: $($Headers.FullName)"
    }
    if (!$Unreal) {
        throw "未找到 UE $Series。请在 Epic 游戏启动器的虚幻引擎库中完成安装。若已安装，请用 -EngineRoot 指向包含 Engine 的目录。"
    }
    $Unreal = (Resolve-Path -LiteralPath $Unreal).Path
    Write-Host "Engine: $Unreal"
    $Version = Get-Content -Raw -LiteralPath (Join-Path $Unreal 'Engine\Build\Build.version') | ConvertFrom-Json
    if ("$($Version.MajorVersion).$($Version.MinorVersion)" -ne $Series) { throw "Expected engine $Series" }
    Write-Host "Patch: $($Version.PatchVersion)"
    $Batch = Join-Path $Unreal 'Engine\Build\BatchFiles'
    $Editor = Join-Path $Unreal 'Engine\Binaries\Win64\UnrealEditor.exe'
    $Cmd = Join-Path $Unreal 'Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
    $Build = Join-Path $Batch 'Build.bat'
    $UAT = Join-Path $Batch 'RunUAT.bat'
    $UBT = Join-Path $Unreal 'Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.dll'
    foreach ($File in @($Build,$UBT,$UAT,$Editor,$Cmd,(Join-Path $Unreal 'Engine\Content\Maps\Entry.umap'),
        (Join-Path $Unreal 'Engine\Content\BasicShapes\Cube.uasset'),
        (Join-Path $Unreal 'Engine\Content\BasicShapes\Sphere.uasset'),
        (Join-Path $Unreal 'Engine\Content\BasicShapes\BasicShapeMaterial.uasset'))) {
        if (!(Test-Path -LiteralPath $File -PathType Leaf)) { throw "Missing dependency: $File" }
    }
    if ($Action -eq 'Check') {
        if (!$VS -or !$Headers) { throw "Visual Studio C++ or Windows SDK not detected." }
        Write-Host "Prerequisite files found. Run Build for UHT and UBT verification."
        exit 0
    }
    if ($Action -eq 'Generate') {
        Invoke-LingQiNative $Build @('-projectfiles',"-Project=$Project",'-Game','-Engine','-2022') 'Generate'
        exit 0
    }
    Invoke-LingQiNative $Build @('ProjectLingQiEditor','Win64','Development',"-Project=$Project",
        '-WaitMutex','-NoHotReloadFromIDE','-MaxParallelActions=2') 'EditorBuild'
    if ($Action -eq 'Build') { exit 0 }
    if ($Action -in @('Smoke','Package')) { Test-LingQiGame $Cmd $Project }
    if ($Action -in @('Play','Editor')) {
        $Params = @(('"' + $Project + '"'),'-NoSplash')
        if ($Action -eq 'Play') { $Params += @('-game','-windowed','-ResX=1280','-ResY=720') }
        # The editor/game window is interactive.
        Start-Process -FilePath $Editor -ArgumentList $Params -WorkingDirectory $ProjectDir
    }
    if ($Action -eq 'Package') {
        $Destination = Join-Path $ProjectDir "Packaging\$Stamp"
        Invoke-LingQiNative $UAT @('BuildCookRun',"-project=$Project",'-noP4','-unattended','-platform=Win64',
            '-clientconfig=Development','-build','-cook','-map=/Engine/Maps/Entry','-stage','-pak','-nodebuginfo',
            '-archive',"-archivedirectory=$Destination") 'BuildCookRun'
        $Game = Get-ChildItem -LiteralPath $Destination -Filter 'ProjectLingQi.exe' -File -Recurse |
            Where-Object FullName -Match '\\Binaries\\Win64\\' | Select-Object -First 1
        if (!$Game) { throw "No packaged Win64 binary at $Destination" }
        Test-LingQiGame $Game.FullName ''
        Write-Host "Development package with verified smoke run: $Destination"
    }
} catch {
    $Message = $_.Exception.Message
    $Message | Set-Content -LiteralPath (Join-Path $LogDir "$Stamp-$Action-failed.log") -Encoding UTF8
    [Console]::Error.WriteLine("BLOCKED / $Message")
    exit 1
}
