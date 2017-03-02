# Process this file with autoconf to produce a configure script.
AC_INIT([freefem3d],[1.0pre12],[stephane.delpino@math.jussieu.fr])
AC_COPYRIGHT(gpl)
AC_CONFIG_SRCDIR([config.h.in])

AC_CONFIG_MACRO_DIR(m4)

AM_INIT_AUTOMAKE
dnl create a config.h file (Automake will add -DHAVE_CONFIG_H)
AC_CONFIG_HEADERS([config.h])

AC_PROG_LIBTOOL

# check for cvs sources
AC_CHECK_CVSSOURCES

# My options
AC_CHECK_COMPILE_OPTS

# Checks for programs.
AC_PROG_CXX

# check for bison
AC_PROG_YACC

# ensure that yacc is bison
if test "x$YACC" != "xbison -y"
then
  AC_MSG_ERROR(bison is mandatory)
fi

AC_PROG_CC
AC_PROG_CPP
AC_PROG_INSTALL
AC_PROG_LN_S
AC_PROG_MAKE_SET

# Checks if documentation can be built
AC_CHECK_DOCUMENTATION

# Checks for Graphic interface tools
AC_CHECK_GUI
# Checks for Pthread presence
ACX_PTHREAD

#checks for PETSc presence
AC_CHECK_PETSC

# Checks for header files.
AC_HEADER_DIRENT
AC_HEADER_STDC
AC_HEADER_MAJOR
AC_CHECK_HEADERS([fcntl.h libintl.h locale.h malloc.h memory.h stddef.h stdlib.h string.h strings.h sys/file.h sys/param.h sys/time.h unistd.h])

AC_CHECK_HEADERS(utime.h)

CPPFLAGS="$CPPFLAGS -I\$(top_srcdir) -I\$(top_srcdir)/solver -I\$(top_srcdir)/algebra -I\$(top_srcdir)/geometry -I\$(top_srcdir)/utils -I\$(top_srcdir)/language -I\$(top_srcdir)/graphics"

# Checks for typedefs, structures, and compiler characteristics.
AC_HEADER_STAT
AC_C_CONST
AC_C_INLINE
AC_TYPE_OFF_T
AC_TYPE_SIZE_T
AC_CHECK_MEMBERS([struct stat.st_blksize])

# Checks for library functions.
AC_FUNC_ERROR_AT_LINE
AC_CHECK_FUNCS([floor])
AC_CHECK_FUNCS([memchr])
AC_CHECK_FUNCS([memset])
AC_CHECK_FUNCS([pow])
AC_CHECK_FUNCS([rint])
AC_CHECK_FUNCS([sqrt])

AC_CONFIG_TESTDIR([tests])

AC_C_BIGENDIAN

AC_CONFIG_FILES([Makefile
		 scripts/Makefile
                 algebra/Makefile
                 geometry/Makefile
                 graphics/Makefile
                 language/Makefile
                 solver/Makefile
                 utils/Makefile
		 examples/Makefile
		 doc/Makefile
		 doc/doc-tests/Makefile])
AC_CONFIG_FILES([tests/atlocal
	         tests/Makefile
		 tests/environment/Makefile
		 tests/language/Makefile
		 tests/numeric/Makefile
		 tests/numeric/pde/Makefile
		 tests/numeric/variational/Makefile
		 tests/numeric/pde-system/Makefile
		 tests/numeric/variational-system/Makefile
		 tests/numeric/utils/Makefile
		 tests/utils/Makefile])

AC_OUTPUT
