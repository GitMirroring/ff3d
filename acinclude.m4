dnl -*- Mode: Autoconf -*- 
dnl	$Id$	

AC_DEFUN([AC_CHECK_LIBOPTS],
[
  AC_ARG_ENABLE(
  libopts,
  AC_HELP_STRING([--enable-libopts],[uses autogen as a command line parser]),
  [ ac_libopts=$enableval ],
  [ ac_libopts="auto"])
  AH_TEMPLATE(HAVE_LIBOPTS,
   [Defined to 1 if the autogen is used to parse command line options])
  AC_CHECK_LIB([opts], [optionRestore],have_libopts=true,have_libopts=false)
  AM_CONDITIONAL(LIBOPTS,test x$have_libopts = xtrue -a x$ac_libopts != xno)

  AC_MSG_CHECKING([if libopts is to be used or not])

  if test x$have_libopts = xtrue
  then
	case $ac_libopts in
	("yes"|"auto")
	    AC_DEFINE(HAVE_LIBOPTS)
	    AC_MSG_RESULT(yes)
	  ;;
	"no")
	    AC_MSG_RESULT(yes (but not activated as it was request))
	  ;;
	  *)
	    AC_MSG_ERROR(acinclude error! Should not reach that case.)
          ;;
	esac
  else
	case $ac_libopts in
	"yes")
	    AC_MSG_RESULT(no)
	    AC_MSG_ERROR(You requiered vtk which is not present on your system!)
	  ;;
	("auto"|"no")
	    AC_MSG_RESULT(no)
	  ;;
	  *)
	    AC_MSG_ERROR(acinclude error! Should not reach that case.)
          ;;
	esac
  fi
])

AC_DEFUN([AC_CHECK_COMPILE_OPTS],
[

dnl Checking which definition to use for real_t.
  AC_ARG_ENABLE(
  real_t,
  AC_HELP_STRING([--enable-real_t],[sets real_t to float or double (default=double)]),
  [ ac_real_t=$enableval ],
  [ ac_real_t="double"])

  AH_TEMPLATE(HAVE_REAL_TYPE,
   [Defined real_t (1:double, 2:float)])

  case $ac_real_t in
  "double")
    AC_DEFINE(HAVE_REAL_TYPE,1)
    ;;
  "float")
    AC_DEFINE(HAVE_REAL_TYPE,2)
    ;;
  *)
    AC_MSG_ERROR(real_t can only be defined as "double" or "float")
    ;;
  esac

dnl Enalbe or not system "exec" command
  AH_TEMPLATE(ALLOW_EXEC,
   [allow use of exec command])

  AC_ARG_ENABLE(
  exec,
  AC_HELP_STRING([--enable-exec],[allows use of exec command (default=yes)]),
  [
   if test $enableval = "no";
     then ac_use_exec_code="no"
     else ac_use_exec_code="yes"
   fi
  ], [ac_use_exec_code="yes"])

  if test $ac_use_exec_code = "yes"
  then
	AC_DEFINE(ALLOW_EXEC)
  fi

dnl Check debugging mode for compilation.
  AC_ARG_ENABLE(
  debug,
  AC_HELP_STRING([--enable-debug],[creates debugging code (default=no)]),
  [
   if test $enableval = "no";
     then ac_use_debug_code="no"
     else ac_use_debug_code="yes"
   fi
  ], [ac_use_debug_code="no"])

  AC_ARG_ENABLE(
  optimize,
  AC_HELP_STRING([--enable-optimize],[creates optimized code (default=no)]),
  [
   if test $enableval = "no";
     then ac_use_opt_code="no"
     else ac_use_opt_code="yes"
   fi
  ], [ac_use_opt_code="no"])

  if test $ac_use_debug_code = "yes" -a $ac_use_opt_code = "yes"
  then
    AC_MSG_ERROR(Cannot use --enable-debug and --enable-optimize together!)
  fi

  if test $ac_use_debug_code = "yes"
  then
    CXXFLAGS="-g -Wall"
    CFLAGS="-g -Wall"
    CXXLANGUAGEFLAGS="-g -Wall"
  else
    if test $ac_use_opt_code = "yes"
    then
      CXXFLAGS="-Wall -DNDEBUG -O2 -funroll-all-loops -fargument-noalias-global -fno-gcse"
      CFLAGS="-Wall -DNDEBUG -O2 -funroll-all-loops -fargument-noalias-global -fno-gcse"
      CXXLANGUAGEFLAGS="-Wall -DNDEBUG -O1 -funroll-all-loops -fargument-noalias-global -fno-gcse"
    else
      CXXFLAGS="$CXXFLAGS -Wall -DNDEBUG"
      CFLAGS="$CFLAGS -Wall -DNDEBUG"
      CXXLANGUAGEFLAGS="-g -Wall -DNDEBUG"
    fi
  fi

  AC_SUBST(CXXLANGUAGEFLAGS)

])


AC_DEFUN([AC_CHECK_VTK],
[
  REQUIRED_VTK_MAJOR=4
  REQUIRED_VTK_MINOR=2

  REQUIRED_VTK=`echo "$REQUIRED_VTK_MAJOR.$REQUIRED_VTK_MINOR"`

  AC_MSG_CHECKING([for VTK library (>= $REQUIRED_VTK)])

  vtkinclude=""
dnl look for vtk in standard pathes
  for i in /usr/include /usr/local/include
  do
    if test -e "$i/vtk/vtkConfigure.h"
    then
      VTK_VERSION=`grep VTK_VERSION $i/vtk/vtkConfigure.h`
      VTK_VERSION=`expr "$VTK_VERSION" : '.*"\(.*\)"' '|' "$VTK_VERSION"`
      vtkinclude=$i/vtk

      VTK_MAJOR=`expr "$VTK_VERSION" : '\(.*\)\..*\..*' '|' "$VTK_VERSION"`
      VTK_MINOR=`expr "$VTK_VERSION" : '.*\.\(.*\)\..*' '|' "$VTK_VERSION"`
      if test $VTK_MAJOR -lt $REQUIRED_VTK_MAJOR
      then
        FOUND_VTK=false
      else
        if test $VTK_MINOR -lt $REQUIRED_VTK_MINOR
        then
          FOUND_VTK=false
        else 
          FOUND_VTK=true
        fi
      fi
    fi
  done

  if test x$FOUND_VTK != xtrue
  then
     AC_MSG_RESULT(no)
  else
     AC_MSG_RESULT(yes)
     VTK_CXXFLAGS="-I$vtkinclude"
     VTK_LDADD="-lvtkRendering -lvtkGraphics -lvtkImaging -lvtkCommon"
  fi
  AC_SUBST(VTK_CXXFLAGS)
  AC_SUBST(VTK_LDADD)

])

dnl Checking for Qt libraries (original script picked at http://autoqt.sf.net)
dnl From Jim Meyering

# Check for Qt compiler flags, linker flags, and binary packages
AC_DEFUN([AC_CHECK_QT],
[
AC_REQUIRE([AC_PROG_CXX])
AC_REQUIRE([AC_PATH_X])

# FOUND_QT will be set to false if important componants are missing
FOUND_QT=true

AC_MSG_CHECKING([QTINCLUDE_DIR])
AC_ARG_WITH([qtdir], [  --with-qtinlude=DIR     Qt include directory [default=$QTINCLUDE_DIR]], QTINCLUDE_DIR=$withval)
# Check that QTINCLUDE_DIR is defined or that --with-qtinclude given
if test x"$QTINCLUDE_DIR" = x ; then
    QT_SEARCH="/usr/lib/qt31 /usr/local/qt31 /usr/lib/qt3 /usr/local/qt3 /usr/lib/qt2 /usr/local/qt2 /usr/lib/qt /usr/local/qt"
    for i in $QT_SEARCH; do
        if test -f $i/include/qglobal.h -a x$QTINCLUDE_DIR = x;
	then
	  QTDIR="$i"  # Qt includes found at a non standard location
	  QTINCLUDE_DIR="$i/include"
	fi
    done
fi

# second pass. Now looking for Debian-like 
if test x"$QTINCLUDE_DIR" = x ; then
    if test -f /usr/include/qt3/qglobal.h -a x$QTINCLUDE_DIR = x;
    then
	QTINCLUDE_DIR="/usr/include/qt3"
    fi
fi

if test x"$QTINCLUDE_DIR" = x ; then
    FOUND_QT=false
    AC_MSG_WARN([*** Could not find Qt headers.])
fi
AC_MSG_RESULT([$QTINCLUDE_DIR])

# If some Qt library were found:
if test x"$QTINCLUDE_DIR" != x ; then

  # Change backslashes in QTDIR to forward slashes to prevent escaping
  # problems later on in the build process, mainly for Cygwin build
  # environment using MSVC as the compiler
  # TODO: Use sed instead of perl
  QTINCLUDE_DIR=`echo $QTINCLUDE_DIR | perl -p -e 's/\\\\/\\//g'`

  # Figure out which version of Qt we are using
  AC_MSG_CHECKING([Qt version])
  QT_VER=`grep 'define.*QT_VERSION_STR\W' $QTINCLUDE_DIR/qglobal.h | perl -p -e 's/\D//g'`
  case "${QT_VER}" in
    2*)
        QT_MAJOR="2"
    ;;
    3*)
        QT_MAJOR="3"
    ;;
    *)
	FOUND_QT=false
        AC_MSG_WARN([*** Don't know how to handle this Qt major version])
    ;;
  esac
  AC_MSG_RESULT([$QT_VER ($QT_MAJOR)])

  # Check that moc is in path
  AC_CHECK_PROG(MOC, moc, moc)
  if test x$MOC = x ; then
        FOUND_QT=false
        AC_MSG_WARN([*** moc must be in path])
  fi

  # uic is the Qt user interface compiler
  AC_CHECK_PROG(UIC, uic, uic)
  if test x$UIC = x ; then
          FOUND_QT=false
          AC_MSG_WARN([*** uic must be in path])
  fi

  # qembed is the Qt data embedding utility.
  # It is located in $QTDIR/tools/qembed, and must be compiled and installed
  # manually, we'll let it slide if it isn't present
  AC_CHECK_PROG(QEMBED, qembed, qembed)


  # Calculate Qt include path
  QT_CXXFLAGS="-I$QTINCLUDE_DIR"

  QT_IS_EMBEDDED="no"

  QT_SEARCH="/usr/lib/qt31 /usr/local/qt31 /usr/lib/qt3 /usr/local/qt3 /usr/lib/qt2 /usr/local/qt2 /usr/lib/qt /usr/local/qt /usr"

  # On unix, figure out if we're doing a static or dynamic link
  case "${host}" in
    *-cygwin)
        for i in $QT_SEARCH; do
	    if test x$QT_LIB = x; then
	        AC_DEFINE_UNQUOTED(WIN32, "", Defined if on Win32 platform)
                if test -f "$i/lib/qt.lib" ; then
                    QT_LIB="qt.lib"
                    QT_IS_STATIC="yes"
                    QT_IS_MT="no"
		    QTLIB_DIR="$i/lib"
                elif test -f "$i/lib/qt-mt.lib" ; then
                    QT_LIB="qt-mt.lib" 
                    QT_IS_STATIC="yes"
                    QT_IS_MT="yes"
		    QTLIB_DIR="$i/lib"
                elif test -f "$i/lib/qt$QT_VER.lib" ; then
                    QT_LIB="qt$QT_VER.lib"
                    QT_IS_STATIC="no"
                    QT_IS_MT="no"
		    QTLIB_DIR="$i/lib"
                elif test -f "$i/lib/qt-mt$QT_VER.lib" ; then
                    QT_LIB="qt-mt$QT_VER.lib"
                    QT_IS_STATIC="no"
                    QT_IS_MT="yes"
		    QTLIB_DIR="$i/lib"
                fi
	    fi
	done
        ;;

    *)
        for i in $QT_SEARCH; do
	    if test x$QT_LIB = x; then
                QT_IS_STATIC=`ls $i/lib/*.a 2> /dev/null`
                if test "x$QT_IS_STATIC" = x; then
                    QT_IS_STATIC="no"
                else
                    QT_IS_STATIC="yes"
                fi

	        if test "x`ls $i/lib/libqt-mt.* 2> /dev/null`" != x ; then
                    QT_LIB="-lqt-mt"
                    QT_IS_MT="yes"
		    QTLIB_DIR="$i/lib"
                elif test "x`ls $i/lib/libqt.* 2> /dev/null`" != x ; then
                    QT_LIB="-lqt"
                    QT_IS_MT="no"
		    QTLIB_DIR="$i/lib"
                elif test "x`ls $i/lib/libqte.* 2> /dev/null`" != x ; then
                    QT_LIB="-lqte"
                    QT_IS_MT="no"
                    QT_IS_EMBEDDED="yes"
		    QTLIB_DIR="$i/lib"
                elif test "x`ls $i/lib/libqte-mt.* 2> /dev/null`" != x ; then
                    QT_LIB="-lqte-mt"
                    QT_IS_MT="yes"
                    QT_IS_EMBEDDED="yes"
		    QTLIB_DIR="$i/lib"
                fi
            fi
        done
        if test x$QT_LIB = x ; then
	  FOUND_QT=false
        fi
        ;;
  esac
  AC_MSG_CHECKING([if Qt is static])
  AC_MSG_RESULT([$QT_IS_STATIC])
  AC_MSG_CHECKING([if Qt is multithreaded])
  AC_MSG_RESULT([$QT_IS_MT])
  AC_MSG_CHECKING([if Qt is embedded])
  AC_MSG_RESULT([$QT_IS_EMBEDDED])

  QT_GUILINK=""
  QASSISTANTCLIENT_LDADD="-lqassistantclient"
  case "${host}" in
    *irix*)
        QT_LIBS="$QT_LIB"
        if test $QT_IS_STATIC = yes ; then
            QT_LIBS="$QT_LIBS -L$x_libraries -lXext -lX11 -lm -lSM -lICE"
        fi
        ;;

    *linux*)
        QT_LIBS="$QT_LIB"
        if test $QT_IS_STATIC = yes && test $QT_IS_EMBEDDED = no; then
            QT_LIBS="$QT_LIBS -L$x_libraries -lXext -lX11 -lm -lSM -lICE -ldl -ljpeg"
        fi
        ;;


    *osf*) 
        # Digital Unix (aka DGUX aka Tru64)
        QT_LIBS="$QT_LIB"
        if test $QT_IS_STATIC = yes ; then
            QT_LIBS="$QT_LIBS -L$x_libraries -lXext -lX11 -lm -lSM -lICE"
        fi
        ;;

    *solaris*)
        QT_LIBS="$QT_LIB"
        if test $QT_IS_STATIC = yes ; then
            QT_LIBS="$QT_LIBS -L$x_libraries -lXext -lX11 -lm -lSM -lICE -lresolv -lsocket -lnsl"
        fi
        ;;


    *win*)
        # linker flag to suppress console when linking a GUI app on Win32
        QT_GUILINK="/subsystem:windows"

	if test $QT_MAJOR = "3" ; then
	    if test $QT_IS_MT = yes ; then
        	QT_LIBS="/nodefaultlib:libcmt"
            else
            	QT_LIBS="/nodefaultlib:libc"
            fi
        fi

        if test $QT_IS_STATIC = yes ; then
            QT_LIBS="$QT_LIBS $QT_LIB kernel32.lib user32.lib gdi32.lib comdlg32.lib ole32.lib shell32.lib imm32.lib advapi32.lib wsock32.lib winspool.lib winmm.lib netapi32.lib"
            if test $QT_MAJOR = "3" ; then
                QT_LIBS="$QT_LIBS qtmain.lib"
            fi
        else
            QT_LIBS="$QT_LIBS $QT_LIB"        
            if test $QT_MAJOR = "3" ; then
                QT_CXXFLAGS="$QT_CXXFLAGS -DQT_DLL"
                QT_LIBS="$QT_LIBS qtmain.lib qui.lib user32.lib netapi32.lib"
            fi
        fi
        QASSISTANTCLIENT_LDADD="qassistantclient.lib"
        ;;

  esac


  if test x"$QT_IS_EMBEDDED" = "xyes" ; then
        QT_CXXFLAGS="-DQWS $QT_CXXFLAGS"
  fi

  if test x"$QT_IS_MT" = "xyes" ; then
        QT_CXXFLAGS="$QT_CXXFLAGS -D_REENTRANT -DQT_THREAD_SUPPORT"
  fi

  QT_LDADD="-L$QTLIB_DIR $QT_LIBS"

  AC_MSG_CHECKING([QT_CXXFLAGS])
  AC_MSG_RESULT([$QT_CXXFLAGS])
  AC_MSG_CHECKING([QT_LDADD])
  AC_MSG_RESULT([$QT_LDADD])

  AC_SUBST(QT_CXXFLAGS)
  AC_SUBST(QT_LDADD)
  AC_SUBST(QT_GUILINK)
  AC_SUBST(QASSISTANTCLIENT_LDADD)

fi
])


AC_DEFUN([AC_CHECK_GUI],
[

  AH_TEMPLATE(HAVE_GUI_LIBS,
   [Defined to 1 if VTK sources (>= $REQUIRED_VTK) are present on the system])

  AC_ARG_ENABLE(
    gui,
  AC_HELP_STRING([--enable-gui],[Builts ff3d with its Qt-Vtk based gui]),
  [ ac_gui=$enableval ],
  [ ac_gui="auto"])

  AC_REQUIRE([AC_CHECK_VTK])
  AC_REQUIRE([AC_CHECK_QT])
  AC_MSG_CHECKING([for ff3d's Vtk/Qt graphic interface contruction])

  if test x$FOUND_QT = xtrue && test x$FOUND_VTK = xtrue
  then
    CAN_BUILT_GUI=true
  fi

  AM_CONDITIONAL(BUILT_GUI,test x$CAN_BUILT_GUI = xtrue -a x$ac_gui != xno)
  if test x$CAN_BUILT_GUI = xtrue
  then
	case $ac_gui in
	("yes"|"auto")
	    AC_DEFINE(HAVE_GUI_LIBS)
	    AC_MSG_RESULT(yes)
	  ;;
	"no")
	    AC_MSG_RESULT(NO *** possible but desactivated ***)
	  ;;
	  *)
	    AC_MSG_ERROR(acinclude error! Should not reach that case.)
          ;;
	esac
  else
	case $ac_gui in
	"yes")
	    AC_MSG_RESULT(no)
	    AC_MSG_ERROR(Building GUI requieres Qt (3.0) and Vtk (4.2) libraries )
	  ;;
	("auto"|"no")
	    AC_MSG_RESULT(no)
	  ;;
	  *)
	    AC_MSG_ERROR(acinclude error! Should not reach that case.)
          ;;
	esac
  fi

])

dnl Available from the GNU Autoconf Macro Archive at:
dnl http://www.gnu.org/software/ac-archive/htmldoc/acx_pthread.html
dnl
AC_DEFUN([ACX_PTHREAD], [
AC_ARG_ENABLE(
  pthread,
  AC_HELP_STRING([--enable-pthread],[Enables use of Posix Thread]),
  [ ac_pthread=$enableval ],
  [ ac_acpthread="auto"])
AC_REQUIRE([AC_CANONICAL_HOST])
AC_LANG_SAVE
AC_LANG_C
acx_pthread_ok=no

# We used to check for pthread.h first, but this fails if pthread.h
# requires special compiler flags (e.g. on True64 or Sequent).
# It gets checked for in the link test anyway.

# First of all, check if the user has set any of the PTHREAD_LIBS,
# etcetera environment variables, and if threads linking works using
# them:
if test x"$PTHREAD_LIBS$PTHREAD_CFLAGS" != x; then
        save_CFLAGS="$CFLAGS"
        CFLAGS="$CFLAGS $PTHREAD_CFLAGS"
        save_LIBS="$LIBS"
        LIBS="$PTHREAD_LIBS $LIBS"
        AC_MSG_CHECKING([for pthread_join in LIBS=$PTHREAD_LIBS with CFLAGS=$PTHREAD_CFLAGS])
        AC_TRY_LINK_FUNC(pthread_join, acx_pthread_ok=yes)
        AC_MSG_RESULT($acx_pthread_ok)
        if test x"$acx_pthread_ok" = xno; then
                PTHREAD_LIBS=""
                PTHREAD_CFLAGS=""
        fi
        LIBS="$save_LIBS"
        CFLAGS="$save_CFLAGS"
fi

# We must check for the threads library under a number of different
# names; the ordering is very important because some systems
# (e.g. DEC) have both -lpthread and -lpthreads, where one of the
# libraries is broken (non-POSIX).

# Create a list of thread flags to try.  Items starting with a "-" are
# C compiler flags, and other items are library names, except for "none"
# which indicates that we try without any flags at all, and "pthread-config"
# which is a program returning the flags for the Pth emulation library.

acx_pthread_flags="pthreads none -Kthread -kthread lthread -pthread -pthreads -mthreads pthread --thread-safe -mt pthread-config"

# The ordering *is* (sometimes) important.  Some notes on the
# individual items follow:

# pthreads: AIX (must check this before -lpthread)
# none: in case threads are in libc; should be tried before -Kthread and
#       other compiler flags to prevent continual compiler warnings
# -Kthread: Sequent (threads in libc, but -Kthread needed for pthread.h)
# -kthread: FreeBSD kernel threads (preferred to -pthread since SMP-able)
# lthread: LinuxThreads port on FreeBSD (also preferred to -pthread)
# -pthread: Linux/gcc (kernel threads), BSD/gcc (userland threads)
# -pthreads: Solaris/gcc
# -mthreads: Mingw32/gcc, Lynx/gcc
# -mt: Sun Workshop C (may only link SunOS threads [-lthread], but it
#      doesn't hurt to check since this sometimes defines pthreads too;
#      also defines -D_REENTRANT)
# pthread: Linux, etcetera
# --thread-safe: KAI C++
# pthread-config: use pthread-config program (for GNU Pth library)

case "${host_cpu}-${host_os}" in
        *solaris*)

        # On Solaris (at least, for some versions), libc contains stubbed
        # (non-functional) versions of the pthreads routines, so link-based
        # tests will erroneously succeed.  (We need to link with -pthread or
        # -lpthread.)  (The stubs are missing pthread_cleanup_push, or rather
        # a function called by this macro, so we could check for that, but
        # who knows whether they'll stub that too in a future libc.)  So,
        # we'll just look for -pthreads and -lpthread first:

        acx_pthread_flags="-pthread -pthreads pthread -mt $acx_pthread_flags"
        ;;
esac

if test x"$acx_pthread_ok" = xno; then
for flag in $acx_pthread_flags; do

        case $flag in
                none)
                AC_MSG_CHECKING([whether pthreads work without any flags])
                ;;

                -*)
                AC_MSG_CHECKING([whether pthreads work with $flag])
                PTHREAD_CFLAGS="$flag"
                ;;

		pthread-config)
		AC_CHECK_PROG(acx_pthread_config, pthread-config, yes, no)
		if test x"$acx_pthread_config" = xno; then continue; fi
		PTHREAD_CFLAGS="`pthread-config --cflags`"
		PTHREAD_LIBS="`pthread-config --ldflags` `pthread-config --libs`"
		;;

                *)
                AC_MSG_CHECKING([for the pthreads library -l$flag])
                PTHREAD_LIBS="-l$flag"
                ;;
        esac

        save_LIBS="$LIBS"
        save_CFLAGS="$CFLAGS"
        LIBS="$PTHREAD_LIBS $LIBS"
        CFLAGS="$CFLAGS $PTHREAD_CFLAGS"

        # Check for various functions.  We must include pthread.h,
        # since some functions may be macros.  (On the Sequent, we
        # need a special flag -Kthread to make this header compile.)
        # We check for pthread_join because it is in -lpthread on IRIX
        # while pthread_create is in libc.  We check for pthread_attr_init
        # due to DEC craziness with -lpthreads.  We check for
        # pthread_cleanup_push because it is one of the few pthread
        # functions on Solaris that doesn't have a non-functional libc stub.
        # We try pthread_create on general principles.
        AC_TRY_LINK([#include <pthread.h>],
                    [pthread_t th; pthread_join(th, 0);
                     pthread_attr_init(0); pthread_cleanup_push(0, 0);
                     pthread_create(0,0,0,0); pthread_cleanup_pop(0); ],
                    [acx_pthread_ok=yes])

        LIBS="$save_LIBS"
        CFLAGS="$save_CFLAGS"

        AC_MSG_RESULT($acx_pthread_ok)
        if test "x$acx_pthread_ok" = xyes; then
                break;
        fi

        PTHREAD_LIBS=""
        PTHREAD_CFLAGS=""
done
fi

# Various other checks:
if test "x$acx_pthread_ok" = xyes; then
        save_LIBS="$LIBS"
        LIBS="$PTHREAD_LIBS $LIBS"
        save_CFLAGS="$CFLAGS"
        CFLAGS="$CFLAGS $PTHREAD_CFLAGS"

        # Detect AIX lossage: threads are created detached by default
        # and the JOINABLE attribute has a nonstandard name (UNDETACHED).
        AC_MSG_CHECKING([for joinable pthread attribute])
        AC_TRY_LINK([#include <pthread.h>],
                    [int attr=PTHREAD_CREATE_JOINABLE;],
                    ok=PTHREAD_CREATE_JOINABLE, ok=unknown)
        if test x"$ok" = xunknown; then
                AC_TRY_LINK([#include <pthread.h>],
                            [int attr=PTHREAD_CREATE_UNDETACHED;],
                            ok=PTHREAD_CREATE_UNDETACHED, ok=unknown)
        fi
        if test x"$ok" != xPTHREAD_CREATE_JOINABLE; then
                AC_DEFINE(PTHREAD_CREATE_JOINABLE, $ok,
                          [Define to the necessary symbol if this constant
                           uses a non-standard name on your system.])
        fi
        AC_MSG_RESULT(${ok})
        if test x"$ok" = xunknown; then
                AC_MSG_WARN([we do not know how to create joinable pthreads])
        fi

        AC_MSG_CHECKING([if more special flags are required for pthreads])
        flag=no
        case "${host_cpu}-${host_os}" in
                *-aix* | *-freebsd* | *-darwin*) flag="-D_THREAD_SAFE";;
                *solaris* | *-osf* | *-hpux*) flag="-D_REENTRANT";;
        esac
        AC_MSG_RESULT(${flag})
        if test "x$flag" != xno; then
                PTHREAD_CFLAGS="$flag $PTHREAD_CFLAGS"
        fi

        LIBS="$save_LIBS"
        CFLAGS="$save_CFLAGS"

        # More AIX lossage: must compile with cc_r
        AC_CHECK_PROG(PTHREAD_CC, cc_r, cc_r, ${CC})
else
        PTHREAD_CC="$CC"
fi

if test x"$ac_pthread" = xno; then
   PTHREAD_LIBS=""
   PTHREAD_CFLAGS=""
   PTHREAD_CC=""   
fi

AC_SUBST(PTHREAD_LIBS)
AC_SUBST(PTHREAD_CFLAGS)
AC_SUBST(PTHREAD_CC)

# Finally, execute ACTION-IF-FOUND/ACTION-IF-NOT-FOUND:
if test x"$acx_pthread_ok" = xyes -a x"$ac_pthread" = xyes; then
   ifelse([$1],,AC_DEFINE(HAVE_PTHREAD,1,[Define if you have POSIX threads libraries and header files.]),[$1])
   :
else
   acx_pthread_ok=no
   $2
fi
AC_LANG_RESTORE
])dnl ACX_PTHREAD
