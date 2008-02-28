AC_DEFUN([AC_CHECK_CVSSOURCES],[
  AH_TEMPLATE(HAVE_GUI_LIBS,
   [Defined to 1 if GUI libraries are present on the system])

  AC_REQUIRE([AC_PROG_CUT])
  AC_REQUIRE([AC_PROG_FIND])
  AC_REQUIRE([AC_PROG_GREP])
  AC_REQUIRE([AC_PROG_SORT])
  AC_REQUIRE([AC_PROG_TAIL])

  HAS_CVS_RELEASE_TOOLS=true

  if test x"$CUT" = xno ; then
	HAS_CVS_RELEASE_TOOLS=false
        CVS_TOOLS_MISSING="$CVS_TOOLS_MISSING cut"
  fi
  if test x"$FIND" = xno ; then
	HAS_CVS_RELEASE_TOOLS=false
        CVS_TOOLS_MISSING="$CVS_TOOLS_MISSING find"
  fi
  if test x"$GREP" = xno ; then
	HAS_CVS_RELEASE_TOOLS=false
        CVS_TOOLS_MISSING="$CVS_TOOLS_MISSING grep"
  fi
  if test x"$SORT" = xno ; then
	HAS_CVS_RELEASE_TOOLS=false
        CVS_TOOLS_MISSING="$CVS_TOOLS_MISSING sort"
  fi
  if test x"$TAIL" = xno ; then
	HAS_CVS_RELEASE_TOOLS=false
        CVS_TOOLS_MISSING="$CVS_TOOLS_MISSING tail"
  fi

  if test x"$HAS_CVS_RELEASE_TOOLS" != x"true"
  then
	AC_MSG_WARN([Cannot check if these are cvs sources. Install:$CVS_TOOLS_MISSING]);
  else
        for i in $srcdir/CVS/Entries $srcdir/*/CVS/Entries $srcdir/*/*/CVS/Entries $srcdir/*/*/*/CVS/Entries $srcdir/*/*/*/*/CVS/Entries  $srcdir/*/*/*/*/*/CVS/Entries
        do
           if test -f "$i"
           then
             j=`echo $i | sed 's,'${srcdir}\/',,'`
             CVS_STAMP_DEPENDENCIES="$CVS_STAMP_DEPENDENCIES $j"
           fi
        done
  fi

 AC_SUBST(CVS_STAMP_DEPENDENCIES)
 AM_CONDITIONAL(GENERATE_CVS_STAMP,test x"$CVS_STAMP_DEPENDENCIES" != x)
])
