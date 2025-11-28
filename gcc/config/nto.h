/* Base configuration for all QNX Neutrino targets
   Copyright (C) 2006-2023
   Free Software Foundation, Inc.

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
along with GCC; see the file COPYING.  If not, write to
the Free Software Foundation, 51 Franklin Street, Fifth Floor,
Boston, MA 02110-1301, USA.  */

#undef TARGET_NEUTRINO
#define TARGET_NEUTRINO 1


#define QNX_RELRO_SPEC "-zrelro -znow"

#define DEFAULT_STDLIB_SPEC "|!stdlib=*"

/* Allow stabs and dwarf, and make dwarf the default for Neutrino */
#undef PREFERRED_DEBUGGING_TYPE
#undef DWARF_DEBUGGING_INFO
#undef DWARF2_DEBUGGING_INFO

#define PREFERRED_DEBUGGING_TYPE DWARF2_DEBUG
#define DWARF_DEBUGGING_INFO 1
#define DWARF2_DEBUGGING_INFO 1

#define SUPPORTS_WEAK 1

#undef MD_EXEC_PREFIX
#undef MD_STARTFILE_PREFIX

#ifdef HAVE_GNU_INDIRECT_FUNCTION
#define GNU_INDIRECT_FUNCTION if (HAVE_GNU_INDIRECT_FUNCTION) \
				 builtin_define ("__GNU_INDIRECT_FUNCTION__");
#else
#define GNU_INDIRECT_FUNCTION
#endif

#define NTO_TARGET_OS_CPP_BUILTINS()		\
do {                                            \
        builtin_define ("__QNX__");             \
        builtin_define ("__QNXNTO__");          \
        builtin_define ("__ELF__");             \
        builtin_define ("_QNX_SOURCE");         \
        builtin_assert ("system=posix");        \
        builtin_assert ("system=qnx");          \
        builtin_assert ("system=nto");          \
        builtin_assert ("system=qnxnto");       \
        builtin_define ("__PRAGMA_PACK_PUSH_POP__");	\
	GNU_INDIRECT_FUNCTION			\
    } while (0)

/* Don't set libgcc.a's gthread/pthread symbols to weak, as our
   libc has them as well, and we get problems when linking static,
   as libgcc.a will get a symbol value of 0.  */
#define GTHREAD_USE_WEAK 0

#undef THREAD_MODEL_SPEC
#define THREAD_MODEL_SPEC "posix"

/* Under Neutrino, there is one set of header files for all targets. wchar_t is
   defined as a 32 bit unsigned integer */
#undef WCHAR_TYPE
#define WCHAR_TYPE "unsigned int"

#undef WCHAR_TYPE_SIZE
#define WCHAR_TYPE_SIZE 32

#undef WINT_TYPE
#define WINT_TYPE "int"

#undef WINT_TYPE_SIZE
#define WINT_TYPE_SIZE 32

#define TARGET_POSIX_IO

/* Determine what functions are present at the runtime;
   all new versions of QNX have C99 functions.  */
#undef TARGET_LIBC_HAS_FUNCTION
#define TARGET_LIBC_HAS_FUNCTION default_libc_has_function

#undef GOMP_SELF_SPECS
#define GOMP_SELF_SPECS ""

#undef LINK_GCC_C_SEQUENCE_SPEC
#define LINK_GCC_C_SEQUENCE_SPEC \
  "%{static:--start-group} %G %{!nolibc:%L} %{static:--end-group}%{!static:%G}"

#if defined(HAVE_LD_EH_FRAME_HDR)
#undef LINK_EH_SPEC
#define LINK_EH_SPEC "%{!static:--eh-frame-hdr} "
#endif

#undef LIB_SPEC
#define LIB_SPEC \
  "%{!symbolic: -lc %{shared:-lcS} %{" PIE_SPEC ":-lcS;:-lc}}"
