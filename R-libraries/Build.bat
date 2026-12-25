@echo off
rem Builds the SeaBird R library and installs it in R on this computer.
rem The package files are written to the bin folder. R must be on the PATH.

setlocal
cd /d "%~dp0"
if not exist ..\bin mkdir ..\bin

rem Put the version number of the SeaBird program into the library
Rscript --vanilla make_version.R || goto failed

rem Source package (.tar.gz), then install it and make the Windows package (.zip)
cd ..\bin
del /q SeaBird_*.tar.gz SeaBird_*.zip 2>nul
R CMD build ..\R-libraries\SeaBird || goto failed
for %%f in (SeaBird_*.tar.gz) do R CMD INSTALL --build "%%f" || goto failed

echo Done. The R library is installed, and its package files are in the bin folder.
exit /b 0

:failed
echo R LIBRARY BUILD FAILED
exit /b 1
