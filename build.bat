

cd R-libraries
call build.bat > build.log
cd ..


copy Manual\seabirdv100-2008-10-13.doc \\niwa.local\groups\Wellington\NIWAFisheries\bin\ /Y
copy src\seabird.exe \\niwa.local\groups\Wellington\NIWAFisheries\bin\ /Y

