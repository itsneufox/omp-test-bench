@echo off
rem Compiles gamemodes\basescript.pwn into gamemodes\basescript.amx (Windows).
cd /d "%~dp0"
qawno\pawncc.exe "%CD%\gamemodes\basescript.pwn" -Dgamemodes -i"%CD%\gamemodes\source\dependencies" -i"%CD%\qawno\include" "-;+" "-(+" -d3 -Z+
pause
