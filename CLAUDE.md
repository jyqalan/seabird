# SeaBird

SeaBird is a C++ program for modelling seabird populations. It does model runs, estimation, profiles, MCMC and projections. An R library for reading its input and output files comes with it. This repository is public.

Use plain language when explaining build tools, Git or makefiles.

## Building

On Windows:

- `build.bat`: builds the program, then the R library
- `make_seabird_64.bat`: builds only the program (about a minute)
- `make_seabird_64.bat clean`: deletes intermediate files, to force a full rebuild
- `R-libraries\Build.bat`: builds the R library and installs it in R

`make_seabird_64.bat` only starts the bash script `make_seabird_64`, which does the work and is also meant for Linux (not tested there since it was rewritten).

Results go in `bin`, which is not in Git: `seabird.exe` and the `SeaBird_*.zip` and `SeaBird_*.tar.gz` R packages.

Windows needs Git, MSYS2 with its UCRT64 compiler (g++, in `C:\msys64\ucrt64\bin`), Rtools (make) and R. The code is compiled as C++98 (`-std=gnu++98`). Many compiler warnings from betadiff, ADOL-C and newran are normal.

## Layout

- `src`: SeaBird source code and its makefile
- `src/betadiff`: the betadiff library, with its own makefile. It contains:
  - `ADOLC18`: ADOL-C 1.8, heavily modified by the author of betadiff
  - `newran_02C`: random number library
- `src/SeaBird.exe`: the old program (v1.0-2011-06-15), kept as a reference for checking results
- `R-libraries/SeaBird`: the R library
- `Manual`: user manuals

## Things to know

- Do not overwrite or delete `src/SeaBird.exe` without asking. On Windows, `seabird.exe` and `SeaBird.exe` are the same file name, which is why builds go to `bin`.
- The full betadiff came from `ThirdParty/betadiff/betadiff.zip` in the GitHub repository Casal2/CASAL2. SurvCalc has a cut-down betadiff without automatic differentiation, which cannot build SeaBird.
- The official ADOL-C cannot replace `ADOLC18` directly: betadiff depends on the modified version. Moving to a newer ADOL-C would be a separate project.
- The version label comes from the latest Git commit. It ends in `-modified` if source files have uncommitted changes.
- `R-libraries/make_version.R` copies the program's version into the R library, so building can change `DESCRIPTION` and `SeaBird.binary.version.R`.
- Keep the build scripts simple. No CMake, no HTML output, and no copying to network folders.

## Checking results

After changing the C++ code, run the same model with `bin/seabird.exe` and `src/SeaBird.exe` in separate folders and compare the output. The header lines and the random number seed will differ. The old program is much slower.

    seabird -r    model run
    seabird -e    estimation
    seabird -h    all options

Checked on 2026-12-25 with archived models: model runs matched the old program, and one estimation reproduced its 2014 result. MCMC, profiles and projections were only lightly tested.
