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

m4_include([m4/compile.m4])
m4_include([m4/vtk.m4])
m4_include([m4/qt.m4])
m4_include([m4/gui.m4])
m4_include([m4/pthread.m4])

m4_include([m4/libtool.m4])