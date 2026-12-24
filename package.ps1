$ErrorActionPreference='Stop'
$files=Get-ChildItem ../dist -Recurse -File | Sort-Object FullName
$names=$files | ForEach-Object {[IO.Path]::GetRelativePath((Resolve-Path ../dist).Path,$_.FullName).Replace('\','/')}
$names | ForEach-Object {'"'+$_+'",'} | Set-Content files.inc -Encoding ascii
$i=100
$names | ForEach-Object {$i++; "$i RCDATA `"../dist/$_`""} | Set-Content data.rc -Encoding ascii
windres data.rc -O coff -o data.o
if($LASTEXITCODE){throw 'windres'}
g++ -std=c++17 -O2 -s -static -mwindows -municode setup.cpp data.o -lole32 -lshell32 -luuid -o FlyBirdSetup.exe
if($LASTEXITCODE){throw 'setup'}
