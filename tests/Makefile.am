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

AT_FILES =								\
	environment.at							\
	language.at							\
	numeric.at							\
	testsuite.at							\
	utils.at							\
									\
	environment/bad-filename.at					\
	environment/help-option.at					\
									\
	language/boundary-bad-use.at					\
	language/function-algebra.at					\
	language/normal-bad-use.at					\
	language/real-algebra.at					\
									\
	numeric/quadrature.at						\
									\
	numeric/pde/l2-projection-cartesian-q1.at			\
	numeric/pde/l2-projection-cartesian-q2.at			\
	numeric/pde/l2-projection-p1.at					\
	numeric/pde/l2-projection-p2.at					\
	numeric/pde/l2-derivative-projection-cartesian-q1.at		\
	numeric/pde/l2-derivative-projection-cartesian-q2.at		\
	numeric/pde/l2-derivative-projection-p1.at			\
	numeric/pde/l2-derivative-projection-p2.at			\
	numeric/pde/laplace-dirichlet-cartesian-q1.at			\
	numeric/pde/laplace-dirichlet-cartesian-q2.at			\
	numeric/pde/laplace-dirichlet-p1.at				\
	numeric/pde/laplace-dirichlet-p2.at				\
									\
	numeric/variational/l2-projection-cartesian-q1.at		\
	numeric/variational/l2-projection-cartesian-q2.at		\
	numeric/variational/l2-projection-lagrange.at			\
	numeric/variational/l2-projection-legendre.at			\
	numeric/variational/l2-projection-p1.at				\
	numeric/variational/l2-projection-p2.at				\
	numeric/variational/l2-derivative-projection-cartesian-q1.at	\
	numeric/variational/l2-derivative-projection-cartesian-q2.at	\
	numeric/variational/l2-derivative-projection-legendre.at	\
	numeric/variational/l2-derivative-projection-p1.at		\
	numeric/variational/l2-derivative-projection-p2.at		\
	numeric/variational/l2-rhs-f-grad-g-cartesian-q1.at		\
	numeric/variational/l2-rhs-f-grad-g-cartesian-q2.at		\
	numeric/variational/l2-rhs-f-grad-g-legendre.at			\
	numeric/variational/l2-rhs-f-grad-g-p1.at			\
	numeric/variational/l2-rhs-f-grad-g-p2.at			\
	numeric/variational/laplace-dirichlet-cartesian-q1.at		\
	numeric/variational/laplace-dirichlet-cartesian-q2.at		\
	numeric/variational/laplace-dirichlet-legendre.at		\
	numeric/variational/laplace-dirichlet-p1.at			\
	numeric/variational/laplace-dirichlet-p2.at			\
									\
	numeric/pde-system/laplacian-order1-cartesian-q1.at		\
	numeric/pde-system/laplacian-order1-cartesian-q2.at		\
	numeric/pde-system/laplacian-order1-p1.at			\
	numeric/pde-system/laplacian-order1-p2.at			\
									\
	numeric/variational-system/laplacian-order1-1-cartesian-q1.at	\
	numeric/variational-system/laplacian-order1-1-cartesian-q2.at	\
	numeric/variational-system/laplacian-order1-1-legendre.at	\
	numeric/variational-system/laplacian-order1-1-p1.at		\
	numeric/variational-system/laplacian-order1-1-p2.at		\
	numeric/variational-system/laplacian-order1-2-cartesian-q1.at	\
	numeric/variational-system/laplacian-order1-2-cartesian-q2.at	\
	numeric/variational-system/laplacian-order1-2-p1.at		\
	numeric/variational-system/laplacian-order1-2-p2.at		\
	numeric/variational-system/laplacian-order1-3-cartesian-q1.at	\
	numeric/variational-system/laplacian-order1-3-cartesian-q2.at	\
	numeric/variational-system/laplacian-order1-3-p1.at		\
									\
	numeric/utils/femfunction-simplification.at			\
	numeric/utils/function-affectation-cartesian-q1.at		\
	numeric/utils/function-affectation-cartesian-q2.at		\
	numeric/utils/function-affectation-legendre.at			\
	numeric/utils/function-affectation-p1.at			\
	numeric/utils/function-affectation-p2.at			\
	numeric/utils/function-derivative-legendre.at			\
	numeric/utils/function-integrale-cartesian-q1.at		\
	numeric/utils/function-reference-elements-p1.at			\
	numeric/utils/function-reference-elements-cartesian-q1.at	\
	numeric/utils/function-reference-vertices-p1.at			\
	numeric/utils/function-reference-vertices-cartesian-q1.at	\
									\
	utils/io-structured-mesh-medit.at				\
	utils/io-unstructured-tetra-mesh-medit.at			\
	utils/io-structured-q1-field-medit.at				\
	utils/io-structured-q1-function-medit.at			\
	utils/io-unstructured-p1-field-medit.at				\
	utils/io-unstructured-p1-function-medit.at			\
	utils/io-structured-q1-field-raw.at				\
	utils/io-structured-q1-function-raw.at				\
	utils/io-unstructured-p1-field-raw.at				\
	utils/io-unstructured-p1-function-raw.at			\
	utils/io-structured-q1-vtk.at					\
	utils/io-unstructured-p1-vtk.at					\
	utils/ostream.at

EXTRA_DIST =					\
	$(TESTSUITE_AT)				\
	atlocal.in				\
	$(AT_FILES)

CLEANFILES =  testsuite.log package.m4

BUILT_SOURCES=					\
	package.m4


clean-local:
	-rm -rf testsuite.dir

DISTCLEANFILES = atconfig atlocal $(TESTSUITE)

package.m4: $(top_srcdir)/configure.ac $(top_builddir)/CVSSTAMP
	{									\
	  echo '# Signature of the current package.';				\
	  echo 'm4_define([AT_PACKAGE_NAME],      [@PACKAGE_NAME@])';		\
	  echo 'm4_define([AT_PACKAGE_TARNAME],   [@PACKAGE_TARNAME@])';	\
	  echo 'm4_define([AT_PACKAGE_VERSION],   [@PACKAGE_VERSION@])';	\
	  echo 'm4_define([AT_PACKAGE_STRING],    [@PACKAGE_STRING@])';		\
	  echo 'm4_define([AT_PACKAGE_BUGREPORT], [@PACKAGE_BUGREPORT@])';	\
	  echo 'm4_define([EXEEXT], [@EXEEXT@])';				\
	  echo 'm4_define([CVSSTAMP], ['`cat $(top_builddir)/CVSSTAMP `'])';	\
	} > package.m4


TESTSUITE = testsuite
check-local: atconfig atlocal $(TESTSUITE)
	$(SHELL) $(TESTSUITE)

AUTOTEST = autom4te --language=autotest

$(TESTSUITE): package.m4 $(AT_FILES) $(check_PROGRAMS)
	$(AUTOTEST) -I$(srcdir) $(srcdir)/$@.at -o $@

SUBDIRS  =					\
	environment				\
	language				\
	numeric					\
	utils
