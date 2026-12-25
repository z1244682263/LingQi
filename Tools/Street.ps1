param(
 [ValidateSet('Editor','Stills','ExploreCheck','Materials','Director','Proof','UHD','Master','Preview','Encode')]
 [string]$Mode='Editor',
 [string]$Engine='E:\EpicGames\UE_5.7'
)
$ErrorActionPreference='Stop'
Set-Location (Split-Path $PSScriptRoot -Parent)
$Project=(Resolve-Path ProjectLingQi.uproject).Path
$Stamp=Get-Date -Format 'yyyyMMdd-HHmmss'
$Exe=Join-Path $Engine 'Engine\Binaries\Win64\UnrealEditor.exe'
$Level='/Game/RakshasaStreet/Maps/MainWorld'
if($Mode -eq 'Editor'){
 Start-Process $Exe -ArgumentList @($Project,$Level,'-NoLiveCoding')
 exit
}
if($Mode -eq 'Encode'){
 python Tools/UhdCheck.py
 if($LASTEXITCODE){throw 'Incomplete UHD render'}
 python Tools/EncodeUHD.py "Street-$Stamp"
 exit $LASTEXITCODE
}
function Invoke-StreetEngine([string[]]$Options,[string]$Tag){
 $Log=Join-Path $PWD "Saved\Logs\Street-$Tag-$Stamp.log"
 $All=@($Project)+$Options+@('-NoLiveCoding','-NoSound','-NoSplash','-NoP4','-unattended',"-abslog=$Log")
 $Job=Start-Process $Exe -WindowStyle Hidden -ArgumentList $All -Wait -PassThru
 Write-Output $Log
 if($Job.ExitCode -ne 0 -or (Select-String -LiteralPath $Log -Pattern 'LogPython: Error:|Fatal error|LQ_.* FAIL' -Quiet)){throw "Inspect $Log"}
}
if($Mode -in 'Materials','Director'){
 $Jobs=if($Mode -eq 'Materials'){@('ArtSurfaces','Dusk','Motes','Patina')}else{@('Director','Proof','Daily')}
 foreach($Name in $Jobs){
  $Script=(Resolve-Path "Tools\$Name.py").Path
  $Options=@('-EnablePlugins=PythonScriptPlugin,MovieRenderPipeline,SequencerScripting')
  if($Name -eq 'Director'){$Options+=@('-RenderOffscreen',"-ExecutePythonScript=$Script")}
  else{$Options+=@('-run=pythonscript','-nullrhi',"-script=$Script")}
  Invoke-StreetEngine $Options $Name
 }
 exit
}
$Flags=@('-game','-RenderOffscreen','-windowed','-ForceRes')
if($Mode -in 'UHD','Proof','Master'){
 $Cfg=@{UHD='DailyUHD';Proof='Proof58';Master='UHD24'}[$Mode]
 $Path=@{UHD='UHD';Proof='Proof58';Master='MovieRenders/MainSequence'}[$Mode]
 $Folder=Join-Path $PWD "Saved/$Path"
 if(Test-Path -LiteralPath $Folder){Rename-Item -LiteralPath $Folder -NewName ((Split-Path $Folder -Leaf)+"-$Stamp")}
 Invoke-StreetEngine (@($Level)+$Flags+@('-ResX=960','-ResY=540','-LevelSequence=/Game/RakshasaStreet/Sequences/MainSequence.MainSequence',"-MoviePipelineConfig=/Game/RakshasaStreet/Render/$Cfg.$Cfg")) $Mode
 exit
}
$Flags+=@('-LingQiTour','-UseFixedTimeStep','-FPS=24')
if($Mode -eq 'Stills'){$Flags+=@('-LingQiStills','-ResX=1600','-ResY=900')}
else{$Flags+=@('-ResX=960','-ResY=540')}
if($Mode -eq 'ExploreCheck'){$Flags+=@('-Explore','-CheckExplore')}
Invoke-StreetEngine $Flags $Mode
if($Mode -eq 'Stills'){python Tools/Inspect.py $Stamp 400}
if($Mode -eq 'Preview'){python Tools/FilmCheck.py}
