R --vanilla < make_version.R
R CMD INSTALL SeaBird --build
R CMD build SeaBird
copy SeaBird_* \\niwa.local\Groups\Wellington\NIWAFisheries\R\ /Y
copy SeaBird.html \\niwa.local\Groups\Wellington\NIWAFisheries\R\ /Y
del SeaBird.html
