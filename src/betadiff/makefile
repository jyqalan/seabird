# const char* time_stamp = "$Date: 2009-04-28 17:09:02 +1200 (Tue, 28 Apr 2009) $\n";

# Defaults, so that 'make' works without any settings. They are passed on to the ADOL-C and newran makefiles.
COMPILER ?= g++ -std=gnu++98
FAST ?= -O2
NEWRAN ?= newran_02C
export COMPILER FAST

# default
MINGW_OPTIONS=
CXXFLAGS= -O1 -Wall -Wno-unused
# otherwise ..
ifeq ($(MINGW),TRUE) # MS-Windows MINGW compilation
  MINGW_OPTIONS=-lgw32c -lwsock32
  # Notes: Flags of "-march=pentium4 -mfpmath=sse -fomit-frame-pointer -funroll-loops -ffastmath -O3"
  #                 much improved speed, but appears to create errors in calculating inverse matricies on 32 bit linux
  #        Flags of "-march=pentium4 -mfpmath=sse -fomit-frame-pointer -funroll-loops -O3"
  #                 no speed improvement over "-O2 -funroll-loops", but much larger file size
  CXXFLAGS= -O2 -funroll-loops -fomit-frame-pointer
endif
ifeq ($(ATHLON64),TRUE) #Athlon64 processor (Linux)
  MINGW_OPTIONS=
  CXXFLAGS= -O2 -funroll-loops -mtune=athlon64 -m64 -fomit-frame-pointer
endif

AD = ADOLC18/SRC
ADDRIVERS = ADOLC18/SRC/DRIVERS
ADSPARSE = ADOLC18/SRC/SPARSE
ADTAPEDOC = ADOLC18/SRC/TAPEDOC
NEWRAN_PATH = $(NEWRAN)/src
NPROC = 6
SHELL = /bin/bash
# the bash shell provides redirection of standard error, used in make test


all: libbd.a libbd_unchecked.a

libbd.a: makefile betadiff.o libad.a
	cd $(NEWRAN_PATH); \
	make -f makefile.gnu newran.o extreal.o myexcept.o
	make libad.a
	ar rcv libbd.a betadiff.o $(NEWRAN_PATH)/newran.o $(NEWRAN_PATH)/extreal.o $(NEWRAN_PATH)/myexcept.o
	chmod og+r libbd.a

libbd_unchecked.a: makefile betadiff_unchecked.o libad.a
	cd $(NEWRAN_PATH); \
	make -f makefile.gnu newran.o extreal.o myexcept.o
	make libad.a
	ar rcv libbd_unchecked.a betadiff_unchecked.o $(NEWRAN_PATH)/newran.o $(NEWRAN_PATH)/extreal.o $(NEWRAN_PATH)/myexcept.o
	chmod og+r libbd_unchecked.a

#test: makefile betadiff.test
#	(./betadiff.test > test.out) >& test.err
#	diff -b test.out betadiff.test.output

betadiff.o: makefile betadiff.cpp betadiff.h
	$(COMPILER) -c betadiff.cpp \
	-I. -I./ADOLC18/SRC \
	-I$(NEWRAN_PATH) \
	$(MINGW_OPTIONS) \
	$(FAST) \
	$(CXXFLAGS)

betadiff_unchecked.o: makefile betadiff.cpp betadiff.h
	$(COMPILER) -c betadiff.cpp -o betadiff_unchecked.o \
	-D_UNCHECKED_ \
	-I. -I./ADOLC18/SRC \
	-I$(NEWRAN_PATH) \
	$(MINGW_OPTIONS) \
	$(FAST) \
	$(CXXFLAGS)

#betadiff.test: makefile betadiff.test.C libbd.a libbd_unchecked.a
#	$(COMPILER) -o betadiff.test betadiff.test.C \
#	-I. -I./ADOLC18/SRC \
#	-L. -L./ADOLC18/SRC \
#	-lbd -lad -lm -lstdc++ -static \
#	$(MINGW_OPTIONS) \
#	$(FAST) \
#	$(CXXFLAGS)

#hessian: makefile hessian.C libbd.a
#	$(COMPILER) -o hessian hessian.C \
#        -I. -I./ADOLC18/SRC \
#        -L. -L./ADOLC18/SRC \
#        -lbd -lad -lm -lstdc++ -static \
#	$(MINGW_OPTIONS) \
#	$(FAST) \
#	$(CXXFLAGS)

#hessian2: makefile hessian2.C libbd.a
#	$(COMPILER) -o hessian2 hessian2.C \
#        -I. -I./ADOLC18/SRC \
#        -L. -L./ADOLC18/SRC \
#        -lbd -lad -lm -lstdc++ -static \
#	$(MINGW_OPTIONS) \
#	$(FAST) \
#	$(CXXFLAGS)

libad.a: $(AD)/interfacesC.C $(AD)/dvlparms.h $(AD)/usrparms.h $(AD)/interfaces.h $(AD)/adalloc.h \
         $(AD)/adalloc.h $(AD)/fortutils.h $(ADDRIVERS)/driversc.cpp $(ADDRIVERS)/drivers.h \
         $(ADDRIVERS)/driversf.c $(ADDRIVERS)/odedriverscc.cc $(ADDRIVERS)/odedrivers.h \
         $(ADDRIVERS)/odedriversc.c $(ADDRIVERS)/odedrivers.h $(ADDRIVERS)/odedriversf.c \
         $(ADDRIVERS)/taylor.c $(ADDRIVERS)/taylor.h $(AD)/adouble.cpp $(AD)/adouble.h \
         $(AD)/taputilcc.cc $(AD)/avector.h $(AD)/oplate.h $(AD)/taputil.h $(AD)/tayutil.h \
         $(AD)/avector.cpp $(AD)/uni5_for.cpp $(AD)/ho_rev.c $(AD)/fo_rev.c $(AD)/convolut.h \
         $(AD)/adallocc.cpp $(AD)/adalloc.h $(AD)/convolut.cpp $(AD)/tayutilc.cpp $(AD)/tayutilcc.cc \
         $(AD)/taputilc.cpp $(ADTAPEDOC)/tapedoc.c $(ADTAPEDOC)/tapedoc.h $(ADSPARSE)/int_for.c \
         $(ADSPARSE)/jacutils.h $(ADSPARSE)/int_rev.c $(ADSPARSE)/jacutils.c \
         $(ADSPARSE)/sparsec.c $(ADSPARSE)/sparse.h
	cd $(AD); make libad
	cp $(AD)/libad.a .
	chmod og+r libad.a

clean:
	cd ADOLC18/SRC; \
	make clean; \
	rm -f *.a; \
	rm -f *.o
	cd $(NEWRAN_PATH); \
	rm -f *.o; \
	rm -f tryrand \
	rm -f tryrand.exe
	rm -f *.o
	rm -f *.a

