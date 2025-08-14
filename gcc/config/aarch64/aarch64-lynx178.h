/* Machine description for AArch64 architecture.
   Copyright (C) 2025 Free Software Foundation, Inc.
   Contributed by Adacore.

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

#ifndef GCC_AARCH64_LYNX_H
#define GCC_AARCH64_LYNX_H

#define TARGET_LINKER_EMULATION "aarch64lynx"

#undef  SUBTARGET_EXTRA_LINK_SPEC
#define SUBTARGET_EXTRA_LINK_SPEC " -m" TARGET_LINKER_EMULATION

#undef CPP_SPEC
#define CPP_SPEC CPP_OS_LYNX_SPEC

#undef  CC1_SPEC
#define CC1_SPEC "%{G*} %{!fno-pic:%{!fno-PIC:%{!fpic:%{!fPIC: -fPIC}}}}"

#undef LINK_SPEC
#define LINK_SPEC				\
  LINK_OS_LYNX_SPEC				\
  "-X" SUBTARGET_EXTRA_LINK_SPEC		\
  AARCH64_ERRATA_LINK_SPEC

#undef LIB_SPEC
#define LIB_SPEC LIB_OS_LYNX_SPEC

#undef STARTFILE_SPEC
#define STARTFILE_SPEC STARTFILE_OS_LYNX_SPEC

#undef ENDFILE_SPEC
#define ENDFILE_SPEC ENDFILE_OS_LYNX_SPEC

#undef EXTRA_SPECS
#define EXTRA_SPECS				\
  { "asm_cpu_spec",             ASM_CPU_SPEC }


/* LynxOS doesn't support .init/fini_array sections that other aarch64
 * backends are usually creating.  Remove all associated defines produced
 * by aarch64-elf.h and restore the default methods, creating named
 * sections.
 */

#undef INIT_SECTION_ASM_OP
#undef FINI_SECTION_ASM_OP
#define INIT_SECTION_ASM_OP	"\t.section\t.init,\"ax\",\"progbits\""
#define FINI_SECTION_ASM_OP	"\t.section\t.fini,\"ax\",\"progbits\""

#undef INIT_ARRAY_SECTION_ASM_OP
#undef FINI_ARRAY_SECTION_ASM_OP

#undef CTORS_SECTION_ASM_OP
#undef DTORS_SECTION_ASM_OP

#undef CTOR_LIST_BEGIN
#undef DTOR_LIST_BEGIN
#undef CTOR_LIST_END
#undef DTOR_LIST_END

#undef TARGET_ASM_CONSTRUCTOR
#undef TARGET_ASM_DESTRUCTOR
#define TARGET_ASM_CONSTRUCTOR default_named_section_asm_out_constructor
#define TARGET_ASM_DESTRUCTOR default_named_section_asm_out_destructor

/* R18 is reserved by the Lynx178 kernel to handle interrupts.  */
#undef  STATIC_CHAIN_REGNUM
#define STATIC_CHAIN_REGNUM 9
#define TARGET_OS_USES_R18

#endif  /* GCC_AARCH64_LYNX_H */
