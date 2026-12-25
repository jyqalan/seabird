@echo off
rem Builds everything: the SeaBird program, then the SeaBird R library.
rem Results: bin\seabird.exe and the SeaBird_*.zip and SeaBird_*.tar.gz files in bin.

call "%~dp0make_seabird_64.bat" || exit /b 1
call "%~dp0R-libraries\Build.bat" || exit /b 1
