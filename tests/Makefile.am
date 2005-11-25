# This file is part of ff3d - http://www.freefem.org/ff3d
# Copyright (C) 2005 Stéphane Del Pino

# This program is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 2, or (at your option)
# any later version.

# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.

# You should have received a copy of the GNU General Public License
# along with this program; if not, write to the Free Software Foundation,
# Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.  

# $Id$

EXTRA_DIST = \
	$(TESTSUITE_AT) \
	atlocal.in \
	package.m4

CLEANFILES =  testsuite.log

clean-local:
	-rm -rf testsuite.dir

DISTCLEANFILES = atconfig atlocal $(TESTSUITE)

$(srcdir)/package.m4: $(top_srcdir)/configure.ac
	{					\
	  @echo '# Signature of the current package.'; \
	  @echo 'm4_define([AT_PACKAGE_NAME],      [@PACKAGE_NAME@])'; \
	  @echo 'm4_define([AT_PACKAGE_TARNAME],   [@PACKAGE_TARNAME@])'; \
	  @echo 'm4_define([AT_PACKAGE_VERSION],   [@PACKAGE_VERSION@])'; \
	  @echo 'm4_define([AT_PACKAGE_STRING],    [@PACKAGE_STRING@])'; \
	  @echo 'm4_define([AT_PACKAGE_BUGREPORT], [@PACKAGE_BUGREPORT@])'; \
	} >$(srcdir)/package.m4



TESTSUITE = $(srcdir)/testsuite
check-local: atconfig atlocal $(TESTSUITE)
	$(SHELL) $(TESTSUITE)

AUTOTEST = autom4te --language=autotest
$(TESTSUITE): $(srcdir)/*.at
	$(AUTOTEST) -I$(srcdir) $@.at -o $@.tmp
	mv $@.tmp $@

SUBDIRS  = \
	environment \
	language \
	numeric
