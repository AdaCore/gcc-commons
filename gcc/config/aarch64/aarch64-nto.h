/* Definitions for AArch64 architecture running QNX/Neutrino.
   Copyright (C) 2015-2023 Free Software Foundation, Inc.

This file is part of GCC.

GCC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 3, or (at your option)
any later version.

GCC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GCC; see the file COPYING3.  If not see
<http://www.gnu.org/licenses/>.  */

#undef SYSROOT_SUFFIX_SPEC
#define SYSROOT_SUFFIX_SPEC "/aarch64%{mbig-endian:be;:le}"

#undef SYSROOT_HEADERS_SUFFIX_SPEC
#define SYSROOT_HEADERS_SUFFIX_SPEC "/usr/include"

#undef STARTFILE_PREFIX_SPEC
#define STARTFILE_PREFIX_SPEC "/lib /usr/lib /opt/lib"

#undef STARTFILE_SPEC
#define STARTFILE_SPEC \
"%{!shared: -l:%{pg:m}%{p:m}crt1.o%s} \
 -l:crti.o%s -l:crtbegin.o%s"

#undef ENDFILE_SPEC
#define ENDFILE_SPEC \
  "-l:crtend.o%s -l:crtn.o%s"

#undef LINK_SPEC
#define LINK_SPEC \
"%{h*} %{v:-V} \
 %{b} %{Wl,*:%*} \
 %{!r:--build-id=md5} \
 --warn-shared-textrel \
 " QNX_RELRO_SPEC " \
 %{static:-Bstatic} \
 %{shared} \
 %{symbolic:-Bsymbolic} \
 %{G:-G} %{MAP:-Map mapfile} \
 %{!shared: \
   %{!static: \
     %{rdynamic:-export-dynamic}} \
   --dynamic-linker /usr/lib/ldqnx-64.so.2 \
  } \
 -X %{mbig-endian:-EB;:-EL}" \
 AARCH64_ERRATA_LINK_SPEC

#undef  CPP_SPEC
#define CPP_SPEC \
 "%{!nostdinc:%{!fself-test=*: \
   %{isystem*}}} \
 %(cpp_cpu) \
 %{mbig-endian:-D__BIGENDIAN__ -D__AARCH64EB__;: \
	       -D__LITTLEENDIAN__ -D__AARCH64EL__} \
 %{posix:-D_POSIX_SOURCE} \
 %{pthread:}"

#undef CC1_SPEC
#define CC1_SPEC AARCH64_ERRATA_COMPILE_SPEC

#undef CC1PLUS_SPEC
#define CC1PLUS_SPEC AARCH64_ERRATA_COMPILE_SPEC

#undef TARGET_OS_CPP_BUILTINS
#define TARGET_OS_CPP_BUILTINS()                \
do {                                            \
        NTO_TARGET_OS_CPP_BUILTINS();           \
} while (0)

/* optimized stack checking */
#define STACK_CHECK_STATIC_BUILTIN 1
