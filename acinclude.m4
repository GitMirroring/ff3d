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
     AC_MSG_WARN(VTK Version $REQUIRED_VTK_MAJOR.$REQUIRED_VTK_MINOR)
  else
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

if test x$QT_IS_STATIC = xyes ; then
    OLDLIBS="$LIBS"
    LIBS="$QT_LDADD"
    AC_CHECK_LIB(Xft, XftFontOpen, QT_LDADD="$QT_LDADD -lXft")
    LIBS="$LIBS"
fi

AC_MSG_CHECKING([QT_CXXFLAGS])
AC_MSG_RESULT([$QT_CXXFLAGS])
AC_MSG_CHECKING([QT_LDADD])
AC_MSG_RESULT([$QT_LDADD])

AC_SUBST(QT_CXXFLAGS)
AC_SUBST(QT_LDADD)
AC_SUBST(QT_GUILINK)
AC_SUBST(QASSISTANTCLIENT_LDADD)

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
