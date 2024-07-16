/* Machine description for AArch64 architecture.
   Copyright (C) 2009-2024 Free Software Foundation, Inc.
   Contributed by ARM Ltd.

   This file is part of GCC.

   GCC is free software; you can redistribute it and/or modify it
   under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3, or (at your option)
   any later version.

   GCC is distributed in the hope that it will be useful, but
   WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with GCC; see the file COPYING3.  If not see
   <http://www.gnu.org/licenses/>.  */

#ifndef GCC_AARCH64_ANDROID_H
#define GCC_AARCH64_ANDROID_H

/* The Android/Bionic "NDK" (Native Development Kit) provides a multiarch
   sysroot with an "aarch64-linux-android" subdir in usr/lib and usr/include.

   $ANDROID_SYSROOT/usr/lib/aarch64-linux-android/...

   $ANDROID_SYSROOT/usr/include/aarch64-linux-android/...

   The generic --enable-multiarch support handles a lot, but a couple of
   particularities require some almost harcoded treatment here:

   - While the static libc/libm are provided in the multiarch folder,
     crtbegin/end objects are provided within a subdir thereof, named
     after the targetted API level, as in:

     $ANDROID_SYSROOT/usr/lib/aarch64-linux-android/libc.a
                                                   /libm.a
                                                   /34/crtend_android.o

     "34" is the API level in this example, conveyed by way of a
     ANDROID_API_LEVEL environment variable. We use a STARTFILE_PREFIX_SPEC
     to handle this.

   - Shared libs for libc/libm are also located there but -L isn't used
     to locate DT_NEEDED dependencies. A --rpath-link in LIB_SPEC takes care
     of this.

   - Android comes with a libstdc++ of its own. Arrange for ours to take
     precedence by appending the sysroot -L late on the command line through a
     LIB_SPEC component.  */

/* Assuming we are given a --sysroot switch designating $ANDROID_SYSROOT,
   arrange for %R to designate the multiarch subdir, then state how to reach
   the startfiles from there.  */
#undef  SYSROOT_SUFFIX_SPEC
#define SYSROOT_SUFFIX_SPEC "/usr/lib/aarch64-linux-android"

#undef  STARTFILE_PREFIX_SPEC
#define STARTFILE_PREFIX_SPEC "/%:getenv(ANDROID_API_LEVEL /)"

#undef  LINK_SPEC
#define LINK_SPEC \
  LINUX_TARGET_LINK_SPEC LINUX_OR_ANDROID_LD ("", ANDROID_LINK_SPEC) \
  AARCH64_ERRATA_LINK_SPEC

#undef  LIB_SPEC
#define LIB_SPEC							\
  LINUX_OR_ANDROID_LD (GNU_USER_TARGET_LIB_SPEC,			\
       GNU_USER_TARGET_NO_PTHREADS_LIB_SPEC \
       " %{!static:-rpath-link=%R/" STARTFILE_PREFIX_SPEC "}" \
       " %{static:-L%R} " ANDROID_LIB_SPEC)

#undef	STARTFILE_SPEC
#define STARTFILE_SPEC \
  LINUX_OR_ANDROID_LD (GNU_USER_TARGET_STARTFILE_SPEC, ANDROID_STARTFILE_SPEC)

#undef ENDFILE_SPEC
#define ENDFILE_SPEC   \
  GNU_USER_TARGET_MATHFILE_SPEC \
  LINUX_OR_ANDROID_LD (GNU_USER_TARGET_ENDFILE_SPEC, ANDROID_ENDFILE_SPEC)

#undef  CC1_SPEC
#define CC1_SPEC \
  GNU_USER_TARGET_CC1_SPEC ASAN_CC1_SPEC \
  LINUX_OR_ANDROID_CC ("", ANDROID_CC1_SPEC)

#undef CC1PLUS_SPEC
#define CC1PLUS_SPEC \
  AARCH64_ERRATA_COMPILE_SPEC \
  LINUX_OR_ANDROID_CC ("", ANDROID_CC1PLUS_SPEC)

#undef TARGET_OS_CPP_BUILTINS
#define TARGET_OS_CPP_BUILTINS()		\
  do {						\
	GNU_USER_TARGET_OS_CPP_BUILTINS();	\
	ANDROID_TARGET_OS_CPP_BUILTINS();      	\
    } while (0)

/* libgcc for BIONIC relies on PT_GNU_EH_FRAME as soon as the linker supports
   it, regardless of -static.  Redefine LINK_EH_SPEC to make sure the sections
   are there unconditionally.  */

#if defined(HAVE_LD_EH_FRAME_HDR)
#undef  LINK_EH_SPEC
#define LINK_EH_SPEC "--eh-frame-hdr"
#endif

#endif  /* GCC_AARCH64_ANDROID_H */
