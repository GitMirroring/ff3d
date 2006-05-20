bin_PROGRAMS=ff3d

if BUILT_GUI

AM_CXXFLAGS=@QT_CXXFLAGS@
LIBGUI_LDADD=@VTK_LDADD@ @QT_LDADD@ graphics/libffgraphics.a

BUILT_SOURCES= \
	moc_FFThread.cpp

else # BUILT_GUI

BUILT_SOURCES=

endif # BUILT_GUI

if USES_PETSC
LIBPETSC_LDADD=@MPI_LDADD@ @PETSC_LDADD@
endif # USES_PETSC

TRAPFPESOURCES = trapFPE.c

ff3d_SOURCES = \
	$(TRAPFPESOURCES)\
	main.cpp \
	FFThread.cpp \
	utils/ThreadStaticCenter.cpp \
	$(BUILT_SOURCES)

noinst_HEADERS = FFThread.hpp

moc_%.cpp: %.hpp
	$(MOC) $< -o $@ || echo "" > $@

#libraries are inter-dependent should try to separate them.
ff3d_LDADD = \
	utils/libffutils.a \
	language/libpovlanguage.a \
	language/libfflanguage.a \
	solver/libffsolve.a \
	language/libpovlanguage.a \
	geometry/libffgeometry.a \
	algebra/libffalgebra.a \
	utils/libffutils.a \
	$(LIBGUI_LDADD) \
	$(LIBPETSC_LDADD) \
	@PTHREAD_CFLAGS@ @PTHREAD_LIBS@

EXTRA_DIST=Makefile.dist ff3d.lsm.in ff3d.spec.in # ff3d.1  manpage.tpl

#  if you write a self-test script named `chk', uncomment the
#  following and add `chk' to the EXTRA_DIST list
#TESTS=chk

# info_TEXINFOS = ff3d.texinfo

#  install the man page
# man_MANS=ff3d.1


SUBDIRS  = \
	scripts \
	algebra \
	geometry \
	graphics \
	language \
	solver \
	utils \
	examples \
	doc \
	tests

