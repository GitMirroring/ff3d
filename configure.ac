# Process this file with autoconf to produce a configure script.
AC_INIT(ff3d, 1.0-pre2, stephane.delpino@math.jussieu.fr)
AC_COPYRIGHT(gpl)
AC_CONFIG_SRCDIR([config.h.in])
#AC_CONFIG_HEADER([config.h])

AM_INIT_AUTOMAKE
dnl create a config.h file (Automake will add -DHAVE_CONFIG_H)
AM_CONFIG_HEADER(config.h)

AC_PROG_LIBTOOL

# My options
AC_CHECK_COMPILE_OPTS

# Checks for programs.
AC_PROG_CXX(g++-3.3 g++-3.2 g++-3.1 g++-3.0)
AC_PROG_AWK
AC_PROG_YACC
AC_PROG_CC
AC_PROG_CPP
AC_PROG_INSTALL
AC_PROG_LN_S
AC_PROG_MAKE_SET

# Checks for autogen options mecanism.
AC_CHECK_LIBOPTS
# Checks for VTK
AC_CHECK_LIBVTK

# Checks for header files.
AC_FUNC_ALLOCA
AC_HEADER_DIRENT
AC_HEADER_STDC
AC_HEADER_MAJOR
AC_CHECK_HEADERS([fcntl.h libintl.h locale.h malloc.h memory.h stddef.h stdlib.h string.h strings.h sys/file.h sys/param.h sys/time.h unistd.h])

AC_CHECK_HEADERS(utime.h)

CXXFLAGS="$CXXFLAGS -I\$(top_srcdir) -I\$(top_srcdir)/solver -I\$(top_srcdir)/algebra -I\$(top_srcdir)/geometry -I\$(top_srcdir)/utils -I\$(top_srcdir)/language -I\$(top_srcdir)/graphics"
CFLAGS="$CFLAGS -I\$(top_srcdir) -I\$(top_srcdir)/solver -I\$(top_srcdir)/algebra -I\$(top_srcdir)/geometry -I\$(top_srcdir)/utils -I\$(top_srcdir)/language -I\$(top_srcdir)/graphics"

# Checks for typedefs, structures, and compiler characteristics.
AC_HEADER_STAT
AC_C_CONST
AC_C_INLINE
AC_TYPE_OFF_T
AC_TYPE_SIZE_T
AC_CHECK_MEMBERS([struct stat.st_blksize])

# Checks for library functions.
AC_FUNC_ERROR_AT_LINE
AC_FUNC_MALLOC
#AC_FUNC_REALLOC
AC_CHECK_FUNCS([floor])
AC_CHECK_FUNCS([memchr])
AC_CHECK_FUNCS([memset])
AC_CHECK_FUNCS([pow])
AC_CHECK_FUNCS([rint])
AC_CHECK_FUNCS([sqrt])

AC_CONFIG_FILES([Makefile
                 algebra/Makefile
                 geometry/Makefile
                 graphics/Makefile
                 language/Makefile
                 solver/Makefile
                 utils/Makefile
 		 checkopt.def])
AC_OUTPUT
