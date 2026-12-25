
#**************************************************************************
#
#  --------------------------------------------------------------
#  makefile (SRC) of ADOL-C version 1.8.0         as of Nov/30/98
#  --------------------------------------------------------------
#  makefile for the library libad.a of ADOL-C
#
#**************************************************************************


#**************************************************************************
# Path to drivers                                                 DRIVERS *
ADDRIVERS = ./DRIVERS


#**************************************************************************
# Path to sparsity exploring and exploating utilities              SPARSE *
ADSPARSE = ./SPARSE


#**************************************************************************
# Path to Tape Documentation Utility                              TAPEDOC *
ADTAPEDOC = ./TAPEDOC


#**************************************************************************
# Path to AD-library libad.a                                       ADLIB  *
ADLIB = .


#**************************************************************************
# Path to AD-headers adouble.h, avector.h, ...                  ADHEADERS *
ADHEADERS = .


#**************************************************************************
# Which compilers do you use?                                    COMPILER *
CC  = $(COMPILER) -w -Wall -x c++ # for C++: in ADOL-C this was CC -w
MCC = $(COMPILER) -w -Wall -x c++ # for C


#**************************************************************************
#                                                          COMPILER FLAGS *
# GENERAL FLAGS (e. g. optimization)
CFLAG = $(FAST)      # BB added: on Kupe I have -h aggress -h unroll -O2, on Lebowski -O

# INCLUDES
IFLAG = -I$(ADHEADERS)

# LIBRARIES (COMPILING)
LFLAG = -L$(ADLIB)

# LIBRARIES (LINKING)
LIBS  = -lad -lm -lstdc++

# PREPROCESSOR FLAGS
PPFLAGS = -E


#**************************************************************************
# ar/ranlib utility                                         LIBRARY TOOLS *
ARCHIVE = ar rcv
RANLIB  = ar ts   # in ADOL-C this was ar qs

#**************************************************************************
#                                              THE ADOL-C LIBRARY (libad) *
libad:    adouble.o avector.o taputilc.o taputilcc.o \
          hos_forward.o fos_forward.o zos_forward.o hov_forward.o \
          fov_forward.o hos_reverse.o fos_reverse.o hov_reverse.o \
          fov_reverse.o convolut.o fortutils.o tayutilc.o tayutilcc.o \
          interfacesC.o interfacesf.o \
          $(ADDRIVERS)/driversc.o $(ADDRIVERS)/driversf.o \
          $(ADDRIVERS)/odedriverscc.o $(ADDRIVERS)/odedriversc.o \
          $(ADDRIVERS)/odedriversf.o $(ADDRIVERS)/taylor.o \
          $(ADSPARSE)/int_forward_t.o $(ADSPARSE)/int_forward_s.o \
          $(ADSPARSE)/int_reverse_t.o $(ADSPARSE)/int_reverse_s.o \
          $(ADSPARSE)/jacutils.o $(ADSPARSE)/sparsec.o \
          $(ADSPARSE)/sparsecc.o $(ADTAPEDOC)/tapedoc.o \
          adallocc.o adalloccc.o
	$(RANLIB) libad.a
	@echo 'Library created'


#**************************************************************************
#                                                              INTERFACES *

#--------------------------------------------------------------------------
#                                                                     C++ -
interfacesC.o: interfacesC.C dvlparms.h usrparms.h interfaces.h adalloc.h
	$(CC) -c $(CFLAG) $(IFLAG) interfacesC.C
	$(ARCHIVE) libad.a interfacesC.o

#--------------------------------------------------------------------------
#                                                      Fortran callabel C -
interfacesf.o: interfacesf.c dvlparms.h usrparms.h interfaces.h \
               adalloc.h fortutils.h
	$(MCC) -c $(CFLAG) $(IFLAG) interfacesf.c
	$(ARCHIVE) libad.a interfacesf.o


#**************************************************************************
#                                                                 DRIVERS *

#--------------------------------------------------------------------------
#                                                            OPTIMIZATION -
$(ADDRIVERS)/driversc.o: $(ADDRIVERS)/driversc.cpp dvlparms.h adalloc.h \
                         $(ADDRIVERS)/drivers.h interfaces.h usrparms.h
	$(MCC) -c $(CFLAG) $(IFLAG) -o $(ADDRIVERS)/driversc.o \
		$(ADDRIVERS)/driversc.cpp
	$(ARCHIVE) libad.a $(ADDRIVERS)/driversc.o

$(ADDRIVERS)/driversf.o: $(ADDRIVERS)/driversf.c dvlparms.h adalloc.h \
                         $(ADDRIVERS)/drivers.h interfaces.h usrparms.h \
                         fortutils.h
	$(MCC) -c $(CFLAG) $(IFLAG) -o $(ADDRIVERS)/driversf.o \
		$(ADDRIVERS)/driversf.c
	$(ARCHIVE) libad.a $(ADDRIVERS)/driversf.o

#--------------------------------------------------------------------------
#                                                                     ODE -
$(ADDRIVERS)/odedriverscc.o: $(ADDRIVERS)/odedriverscc.cc dvlparms.h \
                            $(ADDRIVERS)/odedrivers.h usrparms.h
	$(CC) -c $(CFLAG) $(IFLAG) -o $(ADDRIVERS)/odedriverscc.o \
		$(ADDRIVERS)/odedriverscc.cc
	$(ARCHIVE) libad.a $(ADDRIVERS)/odedriverscc.o

$(ADDRIVERS)/odedriversc.o: $(ADDRIVERS)/odedriversc.c dvlparms.h \
                            $(ADDRIVERS)/odedrivers.h interfaces.h \
                            usrparms.h adalloc.h
	$(MCC) -c $(CFLAG) $(IFLAG) -o $(ADDRIVERS)/odedriversc.o \
		$(ADDRIVERS)/odedriversc.c
	$(ARCHIVE) libad.a $(ADDRIVERS)/odedriversc.o

$(ADDRIVERS)/odedriversf.o: $(ADDRIVERS)/odedriversf.c dvlparms.h \
                            $(ADDRIVERS)/odedrivers.h interfaces.h \
                            usrparms.h adalloc.h fortutils.h
	$(MCC) -c $(CFLAG) $(IFLAG) -o $(ADDRIVERS)/odedriversf.o \
		$(ADDRIVERS)/odedriversf.c
	$(ARCHIVE) libad.a $(ADDRIVERS)/odedriversf.o

#--------------------------------------------------------------------------
#                                                                  TAYLOR -
$(ADDRIVERS)/taylor.o: $(ADDRIVERS)/taylor.c dvlparms.h usrparms.h \
                       $(ADDRIVERS)/taylor.h adalloc.h interfaces.h
	$(MCC) -c $(CFLAG) $(IFLAG) -o $(ADDRIVERS)/taylor.o \
		$(ADDRIVERS)/taylor.c
	$(ARCHIVE) libad.a $(ADDRIVERS)/taylor.o


#**************************************************************************
#                                               NEW CLASSES - OVERLOADING *

#--------------------------------------------------------------------------
#                                                                 ADOUBLE -
adouble.o: adouble.cpp adouble.h avector.h oplate.h taputil.h \
           tayutil.h dvlparms.h usrparms.h
	$(CC) -c $(CFLAG) $(IFLAG) adouble.cpp
	$(ARCHIVE) libad.a adouble.o

#--------------------------------------------------------------------------
#                                                       AVECTOR / AMATRIX -
avector.o: avector.cpp adouble.h avector.h oplate.h taputil.h \
           tayutil.h usrparms.h dvlparms.h
	$(CC) -c $(CFLAG) $(IFLAG) avector.cpp
	$(ARCHIVE) libad.a avector.o


#**************************************************************************
#                                                                 FORWARD *

#--------------------------------------------------------------------------
#                                                                     HOS -
#hos_forward.c:    uni5_for.cpp dvlparms.h taputil.h tayutil.h \
#                  oplate.h usrparms.h interfaces.h adalloc.h
#	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_HOS_ -D_KEEP_ \
#		uni5_for.cpp > hos_forward.c

#hos_forward_nk.c: uni5_for.cpp dvlparms.h taputil.h tayutil.h \
#                  oplate.h usrparms.h interfaces.h adalloc.h
#	$(MCC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_HOS_ \
#		uni5_for.cpp > hos_forward_nk.c

hos_forward.o:    hos_forward.cpp dvlparms.h taputil.h tayutil.h \
                  oplate.h usrparms.h interfaces.h adalloc.h
	$(CC) -c $(CFLAG) $(IFLAG) -o hos_forward.o hos_forward.cpp
	$(ARCHIVE) libad.a hos_forward.o

#--------------------------------------------------------------------------
#                                                                     FOS -
#fos_forward.c:    uni5_for.cpp dvlparms.h taputil.h tayutil.h \
#                  oplate.h usrparms.h interfaces.h adalloc.h
#	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_FOS_ -D_KEEP_ \
#		uni5_for.cpp  > fos_forward.c

#fos_forward_nk.c: uni5_for.cpp dvlparms.h taputil.h tayutil.h \
#                  oplate.h usrparms.h interfaces.h adalloc.h
#	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_FOS_ \
#		uni5_for.cpp > fos_forward_nk.c

fos_forward.o:    fos_forward.cpp dvlparms.h taputil.h tayutil.h \
                  oplate.h usrparms.h interfaces.h adalloc.h
	$(CC) -c $(CFLAG) $(IFLAG) -o fos_forward.o fos_forward.cpp
	$(ARCHIVE) libad.a fos_forward.o

#--------------------------------------------------------------------------
#                                                                     ZOS -
#zos_forward.c:    uni5_for.cpp dvlparms.h taputil.h tayutil.h \
#                  oplate.h usrparms.h interfaces.h adalloc.h
#	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_ZOS_ -D_KEEP_ \
#		uni5_for.cpp > zos_forward.c

#zos_forward_nk.c: uni5_for.cpp dvlparms.h taputil.h tayutil.h \
#                  oplate.h usrparms.h interfaces.h adalloc.h
#	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_ZOS_ \
#		uni5_for.cpp  > zos_forward_nk.c

zos_forward.o:    zos_forward.cpp dvlparms.h taputil.h tayutil.h \
                  oplate.h usrparms.h interfaces.h adalloc.h
	$(CC) -c $(CFLAG) $(IFLAG) -o zos_forward.o zos_forward.cpp
	$(ARCHIVE) libad.a zos_forward.o

#--------------------------------------------------------------------------
#                                                                     HOV -
#hov_forward.c:    uni5_for.cpp dvlparms.h taputil.h tayutil.h \
#                  oplate.h usrparms.h interfaces.h adalloc.h
#	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_HOV_ \
#		uni5_for.cpp > hov_forward.c

hov_forward.o:    hov_forward.cpp dvlparms.h taputil.h tayutil.h \
                  oplate.h usrparms.h interfaces.h adalloc.h
	$(CC) -c $(CFLAG) $(IFLAG) -o hov_forward.o hov_forward.cpp
	$(ARCHIVE) libad.a hov_forward.o

#--------------------------------------------------------------------------
#                                                                     FOV -
#fov_forward.c:    uni5_for.cpp dvlparms.h taputil.h tayutil.h \
#                  oplate.h usrparms.h interfaces.h adalloc.h
#	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_FOV_ \
#		uni5_for.cpp > fov_forward.c

fov_forward.o:    fov_forward.cpp dvlparms.h taputil.h tayutil.h \
                  oplate.h usrparms.h interfaces.h adalloc.h
	$(CC) -c $(CFLAG) $(IFLAG) -o fov_forward.o fov_forward.cpp
	$(ARCHIVE) libad.a fov_forward.o


#**************************************************************************
#                                                                 REVERSE *

#--------------------------------------------------------------------------
#                                                                     HOS -
#hos_reverse.c: ho_rev.c dvlparms.h taputil.h tayutil.h \
#               oplate.h usrparms.h interfaces.h adalloc.h convolut.h
#	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_HOS_ \
#		ho_rev.c > hos_reverse.c

hos_reverse.o:  hos_reverse.cpp taputil.h tayutil.h \
                oplate.h usrparms.h interfaces.h adalloc.h convolut.h
	$(CC) -c $(CFLAG) $(IFLAG) -o hos_reverse.o -D_HOS_ \
		hos_reverse.cpp
	$(ARCHIVE) libad.a hos_reverse.o

#--------------------------------------------------------------------------
#                                                                     FOS -
#fos_reverse.c: fo_rev.c dvlparms.h taputil.h tayutil.h \
#               oplate.h usrparms.h interfaces.h adalloc.h
#	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_FOS_ \
#		fo_rev.c > fos_reverse.c

fos_reverse.o: fos_reverse.cpp dvlparms.h taputil.h tayutil.h \
               oplate.h usrparms.h interfaces.h adalloc.h
	$(CC) -c $(CFLAG) $(IFLAG) -o fos_reverse.o -D_FOS_ \
		fos_reverse.cpp
	$(ARCHIVE) libad.a fos_reverse.o

#--------------------------------------------------------------------------
#                                                                     HOV -
#hov_reverse.c: ho_rev.c dvlparms.h taputil.h tayutil.h \
#               oplate.h usrparms.h interfaces.h adalloc.h convolut.h
#	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_HOV_ \
#		ho_rev.c > hov_reverse.c

hov_reverse.o: hov_reverse.cpp dvlparms.h taputil.h tayutil.h \
               oplate.h usrparms.h interfaces.h adalloc.h convolut.h
	$(CC) -c $(CFLAG) $(IFLAG) -o hov_reverse.o -D_HOV_ \
		hov_reverse.cpp
	$(ARCHIVE) libad.a hov_reverse.o

#--------------------------------------------------------------------------
#                                                                     FOV -
#fov_reverse.c: fo_rev.c dvlparms.h taputil.h tayutil.h \
#               oplate.h usrparms.h interfaces.h adalloc.h
#	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_FOV_ \
#		fo_rev.c > fov_reverse.c

fov_reverse.o: fov_reverse.cpp dvlparms.h taputil.h tayutil.h \
               oplate.h usrparms.h interfaces.h adalloc.h
	$(CC) -c $(CFLAG) $(IFLAG) -o fov_reverse.o -D_FOV_ \
		fov_reverse.cpp
	$(ARCHIVE) libad.a fov_reverse.o


#**************************************************************************
#                                                             CONVOLUTION *
convolut.o: convolut.cpp convolut.h usrparms.h dvlparms.h
	$(CC) -c $(CFLAG) $(IFLAG) convolut.cpp
	$(ARCHIVE) libad.a convolut.o


#**************************************************************************
#                                                       FORTRAN UTILITIES *
fortutils.o: fortutils.c fortutils.h usrparms.h dvlparms.h
	$(CC) -c $(CFLAG) $(IFLAG) fortutils.c
	$(ARCHIVE) libad.a fortutils.o


#**************************************************************************
#                                                                 ADALLOC *
adallocc.o: adallocc.cpp adalloc.h usrparms.h dvlparms.h
	$(CC) -c $(CFLAG) $(IFLAG) adallocc.cpp
	$(ARCHIVE) libad.a adallocc.o

adalloccc.o: adalloccc.cc adalloc.h usrparms.h dvlparms.h
	$(CC) -c $(CFLAG) $(IFLAG) adalloccc.cc
	$(ARCHIVE) libad.a adalloccc.o


#**************************************************************************
#                                                           ALL UTILITIES *

#--------------------------------------------------------------------------
#                                                 TAYLOR STUFF (TAYUTILS) -
tayutilc.o: tayutilc.cpp dvlparms.h usrparms.h tayutil.h
	$(CC) -c $(CFLAG) $(IFLAG) tayutilc.cpp
	$(ARCHIVE) libad.a tayutilc.o

tayutilcc.o: tayutilcc.cc dvlparms.h usrparms.h tayutil.h
	$(CC) -c $(CFLAG) $(IFLAG) tayutilcc.cc
	$(ARCHIVE) libad.a tayutilcc.o

#--------------------------------------------------------------------------
#                                                   TAPE STUFF (TAPUTILS) -
taputilc.o: taputilc.cpp taputil.h tayutilcc.cc usrparms.h dvlparms.h oplate.h
	$(CC) -c $(CFLAG) $(IFLAG) taputilc.cpp
	$(ARCHIVE) libad.a taputilc.o

taputilcc.o: taputilcc.cc taputil.h usrparms.h dvlparms.h adouble.h
	$(CC) -c $(CFLAG) $(IFLAG) taputilcc.cc
	$(ARCHIVE) libad.a taputilcc.o


#**************************************************************************
#                                                      TAPE DOCUMENTATION *
$(ADTAPEDOC)/tapedoc.o: $(ADTAPEDOC)/tapedoc.c $(ADTAPEDOC)/tapedoc.h \
                        dvlparms.h taputil.h tayutil.h oplate.h usrparms.h \
                        adalloc.h
	$(CC) -c $(CFLAG) $(IFLAG) -o $(ADTAPEDOC)/tapedoc.o \
               $(ADTAPEDOC)/tapedoc.c
	$(ARCHIVE) libad.a $(ADTAPEDOC)/tapedoc.o


#**************************************************************************
#                                                                  SPARSE *

#--------------------------------------------------------------------------
#                                                             INT FORWARD -
$(ADSPARSE)/int_forward_t.c:  $(ADSPARSE)/int_for.c dvlparms.h taputil.h \
                              tayutil.h oplate.h usrparms.h adalloc.h \
                              $(ADSPARSE)/jacutils.h
	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_INT_FOR_TIGHT_ \
		$(ADSPARSE)/int_for.c > $(ADSPARSE)/int_forward_t.c

$(ADSPARSE)/int_forward_t.o:  $(ADSPARSE)/int_forward_t.c
	$(CC) -c $(CFLAG) $(IFLAG) -o $(ADSPARSE)/int_forward_t.o \
		$(ADSPARSE)/int_forward_t.c
	$(ARCHIVE) libad.a $(ADSPARSE)/int_forward_t.o

$(ADSPARSE)/int_forward_s.c:  $(ADSPARSE)/int_for.c dvlparms.h taputil.h \
                              tayutil.h oplate.h usrparms.h adalloc.h \
                              $(ADSPARSE)/jacutils.h
	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_INT_FOR_SAFE_ \
		$(ADSPARSE)/int_for.c > $(ADSPARSE)/int_forward_s.c

$(ADSPARSE)/int_forward_s.o:  $(ADSPARSE)/int_forward_s.c
	$(CC) -c $(CFLAG) $(IFLAG) -o $(ADSPARSE)/int_forward_s.o \
		$(ADSPARSE)/int_forward_s.c
	$(ARCHIVE) libad.a $(ADSPARSE)/int_forward_s.o

#--------------------------------------------------------------------------
#                                                             INT REVERSE -
$(ADSPARSE)/int_reverse_t.c:  $(ADSPARSE)/int_rev.c dvlparms.h taputil.h \
                              tayutil.h oplate.h usrparms.h adalloc.h \
                              $(ADSPARSE)/jacutils.h
	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_INT_REV_TIGHT_ \
		$(ADSPARSE)/int_rev.c > $(ADSPARSE)/int_reverse_t.c

$(ADSPARSE)/int_reverse_t.o:  $(ADSPARSE)/int_reverse_t.c
	$(CC) -c $(CFLAG) $(IFLAG) -o $(ADSPARSE)/int_reverse_t.o \
		$(ADSPARSE)/int_reverse_t.c
	$(ARCHIVE) libad.a $(ADSPARSE)/int_reverse_t.o

$(ADSPARSE)/int_reverse_s.c:  $(ADSPARSE)/int_rev.c dvlparms.h taputil.h \
                              tayutil.h oplate.h usrparms.h adalloc.h \
                              $(ADSPARSE)/jacutils.h
	$(CC) $(CFLAG) $(IFLAG) $(PPFLAGS) -D_INT_REV_SAFE_ \
		$(ADSPARSE)/int_rev.c > $(ADSPARSE)/int_reverse_s.c

$(ADSPARSE)/int_reverse_s.o:  $(ADSPARSE)/int_reverse_s.c
	$(CC) -c $(CFLAG) $(IFLAG) -o $(ADSPARSE)/int_reverse_s.o \
		$(ADSPARSE)/int_reverse_s.c
	$(ARCHIVE) libad.a $(ADSPARSE)/int_reverse_s.o

#--------------------------------------------------------------------------
#                                                      JACOBIAN UTILITIES -
$(ADSPARSE)/jacutils.o: $(ADSPARSE)/jacutils.c dvlparms.h usrparms.h \
                        $(ADSPARSE)/jacutils.h adalloc.h
	$(CC) -c $(CFLAG) $(IFLAG) -o $(ADSPARSE)/jacutils.o \
		$(ADSPARSE)/jacutils.c
	$(ARCHIVE) libad.a $(ADSPARSE)/jacutils.o

#--------------------------------------------------------------------------
#                                            EASY TO USE SPARSE INTERFACE -
$(ADSPARSE)/sparsec.o: $(ADSPARSE)/sparsec.c dvlparms.h usrparms.h \
                        $(ADSPARSE)/jacutils.h $(ADSPARSE)/sparse.h
	$(CC) -c $(CFLAG) $(IFLAG) -o $(ADSPARSE)/sparsec.o \
		$(ADSPARSE)/sparsec.c
	$(ARCHIVE) libad.a $(ADSPARSE)/sparsec.o

$(ADSPARSE)/sparsecc.o: $(ADSPARSE)/sparsecc.cc dvlparms.h usrparms.h \
                        $(ADSPARSE)/jacutils.h $(ADSPARSE)/sparse.h
	$(CC) -c $(CFLAG) $(IFLAG) -o $(ADSPARSE)/sparsecc.o \
		$(ADSPARSE)/sparsecc.cc
	$(ARCHIVE) libad.a $(ADSPARSE)/sparsecc.o


#**************************************************************************
#                                                                CLEAN UP *
clean:
	-/bin/rm *.o
	-/bin/rm *forward*.c
	-/bin/rm *reverse*.c
	-/bin/rm $(ADDRIVERS)/*.o
	-/bin/rm $(ADTAPEDOC)/*.o
	-/bin/rm $(ADSPARSE)/*.o
	-/bin/rm $(ADSPARSE)/*forward*.c
	-/bin/rm $(ADSPARSE)/*reverse*.c
	@echo clean of directory SRC finished

cleanall:
	-/bin/rm *.o
	-/bin/rm *forward*.c
	-/bin/rm *reverse*.c
	-/bin/rm $(ADDRIVERS)/*.o
	-/bin/rm $(ADTAPEDOC)/*.o
	-/bin/rm $(ADSPARSE)/*.o
	-/bin/rm $(ADSPARSE)/*forward*.c
	-/bin/rm $(ADSPARSE)/*reverse*.c
	-/bin/rm libad.a
	-/bin/rm *~
	-/bin/rm $(ADDRIVERS)/*~
	-/bin/rm $(ADTAPEDOC)/*~
	-/bin/rm $(ADSPARSE)/*~
	@echo cleanall of directory SRC finished





































