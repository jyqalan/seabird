@echo off
rem Builds SeaBird on Windows. The new program is written to bin\seabird.exe
"%ProgramFiles%\Git\bin\bash.exe" "%~dp0make_seabird_64" %*
