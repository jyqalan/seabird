# const char* time_stamp = "$Date: 2008-09-08 11:17:33 +1200 (Mon, 08 Sep 2008) $\n";
#
# HOW THIS FILE WORKS
#
# It tells 'make' how to turn the .cpp files into the SeaBird program:
#   1. compile each .cpp file into an object file (.o)
#   2. link all the .o files and the betadiff library into one program
# 'make' only repeats the steps whose files have changed.
#
# Normally you do not run this file yourself: make_seabird_64 does it for you.
#
# HOW TO READ A RULE
#   target: files it needs
#           command that makes the target   (this line must start with a tab)
# $(NAME) means "put the value of NAME here". A \ at the end of a line means
# the command continues on the next line. ?= sets a value unless you gave one.
#
# TO ADD A NEW .cpp FILE
#   1. copy one of the rules below (e.g. penalties.o) and change the names in it
#   2. add the new .o file to the two lists in the 'seabird' rule at the end

# DEBUG switches on extra messages for finding faults. Remove one # to use it.
# DEBUG =
# DEBUG = -D_D0_
# DEBUG = -D_D1_
# DEBUG = -D_D2_
# DEBUG = -D_D2_ -lefence
# DEBUG = -pg  # Enable profiling with gprof

# Defaults, so that 'make' works without any settings. Each can be overridden, e.g. make FAST=-O0
# The code is written in the older C++98 style.
COMPILER ?= g++ -std=gnu++98
# Optimisation level: -O2 makes a fast program, -O0 is better for debugging.
FAST ?= -O2
# Folder that holds the betadiff library
BETADIFF ?= betadiff
# The program goes in ../bin so that a build never replaces the old src/SeaBird.exe
PROGRAM ?= ../bin/seabird

# If any of these header files changes, everything is compiled again
BETADIFF_PATH = $(BETADIFF)
BETADIFF_HEADER = $(BETADIFF_PATH)/betadiff.h
BETADIFF_LIB_HEADER = $(BETADIFF_PATH)/betadiff.h
DEVELOPMENT_PATH = .
DEVELOPMENT_HEADER = $(DEVELOPMENT_PATH)/development.h
DEPENDENCY = makefile GetPot/GetPot.hpp

# -I: folders to search for header files (.h), used when compiling
# -L: folders to search for libraries, used when linking
# -l: libraries to link: bd = betadiff, ad = ADOL-C, m = maths, stdc++ = standard C++
# -static: put the libraries inside the program, so it runs without extra files
I_BETADIFF =   -I$(BETADIFF_PATH)/ADOLC18/SRC -I$(BETADIFF_PATH)
L_BETADIFF = -L$(BETADIFF_PATH)/ADOLC18/SRC -L$(BETADIFF_PATH) -lbd -lad -lm -lstdc++ -static

# On Windows, also put the SeaBird icon in the program
ifeq ($(MINGW),TRUE) # MS-Windows MINGW compilation
  CREATE_ICON= windres -i seabird.rc -o icon.o
  MINGW_OPTIONS= -Lc:/winnt/system32 -static icon.o
else
  MINGW_OPTIONS=
  CREATE_ICON=
endif
# Extra compiler options. ATHLON64 is an old setting for one type of Linux machine.
ifeq ($(ATHLON64),TRUE) #Athlon64 processor (Linux)
  CXXFLAGS= -O2 -funroll-loops -mtune=athlon64 -m64 -fomit-frame-pointer # -O0
else
  # Notes: Flags of "-march=pentium4 -mfpmath=sse -fomit-frame-pointer -funroll-loops -ffastmath -O3"
  #                 much improved speed, but appears to create errors in calculating inverse matricies
  #        Flags of "-march=pentium4 -mfpmath=sse -fomit-frame-pointer -funroll-loops -O3"
  #                 no speed improvement over "-O2 -funroll-loops", but much larger file size
  CXXFLAGS= # -O2 -funroll-loops -fomit-frame-pointer # -O0
endif

# 'make' on its own builds this
all: seabird 

# 'make clean' deletes the object files, so the next build starts from scratch
clean:
	rm *.o

# Version label: date and short id of the latest Git commit, passed to model.cpp (see version.h).
# '-modified' is added when source files have changes that are not committed.
# SeaBird.exe is left out of that check because every build replaces it.
GIT_COMMIT := $(shell git log -1 --format=%h)
GIT_DATE := $(shell git log -1 --date=short --format=%cd)
GIT_MODIFIED := $(if $(shell git status --porcelain --untracked-files=no -- . :!SeaBird.exe),-modified)
ifneq ($(GIT_COMMIT),)
  VERSION_FLAGS = -DGIT_COMMIT=\"$(GIT_COMMIT)$(GIT_MODIFIED)\" -DGIT_DATE=\"$(GIT_DATE)\"
endif

# model.o depends on this so that it is always recompiled and the label is never out of date
.PHONY: FORCE
FORCE:

# STEP 1: compile each .cpp file into a .o file. The rules are all alike.
development.o: development.cpp development.h $(BETADIFF_LIB_HEADER) $(DEVELOPMENT_HEADER) $(DEPENDENCY)
	$(COMPILER) -c development.cpp \
	-ftemplate-depth-20 \
	$(I_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$(DEBUG)

parser.o: parser.cpp parser.h $(BETADIFF_LIB_HEADER) $(DEVELOPMENT_HEADER) $(DEPENDENCY)
	$(COMPILER) -c parser.cpp \
	-ftemplate-depth-20 \
	$(I_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$(DEBUG)

dictionary.o: dictionary.cpp dictionary.h $(BETADIFF_LIB_HEADER) $(DEVELOPMENT_HEADER) $(DEPENDENCY)
	$(COMPILER) -c dictionary.cpp \
	-ftemplate-depth-20 \
	$(I_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$ -O0 -fno-omit-frame-pointer\
	$(DEBUG)

parameter_set.o: parameter_set.cpp parameter_set.h $(BETADIFF_LIB_HEADER) $(DEVELOPMENT_HEADER) $(DEPENDENCY)
	$(COMPILER) -c parameter_set.cpp \
	-ftemplate-depth-20 \
	$(I_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$(DEBUG)

model.o: model.cpp version.h dictionary.h $(BETADIFF_LIB_HEADER) $(DEVELOPMENT_HEADER) $(DEPENDENCY) FORCE
	$(COMPILER) -c model.cpp -o model.o \
	$(VERSION_FLAGS) \
	-ftemplate-depth-20 \
	$(I_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$(DEBUG)

population_processes.o: population_processes.cpp population_processes.h $(BETADIFF_LIB_HEADER) $(DEVELOPMENT_HEADER) $(DEPENDENCY)
	$(COMPILER) -c population_processes.cpp \
	-ftemplate-depth-20 \
	$(I_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$(DEBUG)

population_section.o: population_section.cpp population_section.h $(BETADIFF_LIB_HEADER) $(DEVELOPMENT_HEADER) $(DEPENDENCY)
	$(COMPILER) -c population_section.cpp \
	-ftemplate-depth-20 \
	$(I_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$(DEBUG)

estimation_section.o: estimation_section.cpp estimation_section.h $(BETADIFF_LIB_HEADER) $(DEVELOPMENT_HEADER) $(DEPENDENCY)
	$(COMPILER) -c estimation_section.cpp \
	-ftemplate-depth-20 \
	$(I_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$(DEBUG)

observations.o: observations.cpp observations.h $(BETADIFF_LIB_HEADER) $(DEVELOPMENT_HEADER) $(DEPENDENCY)
	$(COMPILER) -c observations.cpp \
	-ftemplate-depth-20 \
	$(I_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$(DEBUG)

likelihoods.o: likelihoods.cpp likelihoods.h $(BETADIFF_LIB_HEADER) $(DEVELOPMENT_HEADER) $(DEPENDENCY)
	$(COMPILER) -c likelihoods.cpp \
	-ftemplate-depth-20 \
	$(I_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$(DEBUG)

priors.o: priors.cpp priors.h $(BETADIFF_LIB_HEADER) $(DEVELOPMENT_HEADER) $(DEPENDENCY)
	$(COMPILER) -c priors.cpp \
	-ftemplate-depth-20 \
	$(I_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$(DEBUG)

penalties.o: penalties.cpp penalties.h $(BETADIFF_LIB_HEADER) $(DEVELOPMENT_HEADER) $(DEPENDENCY)
	$(COMPILER) -c penalties.cpp \
	-ftemplate-depth-20 \
	$(I_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$(DEBUG)

output.o: output.cpp output.h $(BETADIFF_LIB_HEADER) $(DEVELOPMENT_HEADER) $(DEPENDENCY)
	$(COMPILER) -c output.cpp \
	-ftemplate-depth-20 \
	$(I_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$(DEBUG)


# STEP 2: link everything into the program
seabird: makefile development.o parser.o dictionary.o parameter_set.o population_processes.o population_section.o estimation_section.o output.o observations.o likelihoods.o priors.o penalties.o model.o 
	$(CREATE_ICON)
	mkdir -p $(dir $(PROGRAM))
	$(COMPILER) -o $(PROGRAM) development.o parser.o parameter_set.o dictionary.o population_processes.o population_section.o estimation_section.o output.o observations.o likelihoods.o priors.o penalties.o model.o \
	$(L_BETADIFF) \
	$(FAST) \
	$(CXXFLAGS) \
	$(MINGW_OPTIONS) \
	$(DEBUG)

