//===-- asan_qnx.cpp ------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file is a part of AddressSanitizer, an address sanity checker.
//
// QNX-specific details.
//===----------------------------------------------------------------------===//

#include "sanitizer_common/sanitizer_platform.h"
#if SANITIZER_QNX

#include "asan_interceptors.h"
#include "asan_internal.h"
#include "asan_mapping.h"
#include "asan_report.h"
#include "asan_stack.h"
#include "asan_thread.h"
#include "sanitizer_common/sanitizer_atomic.h"
#include "sanitizer_common/sanitizer_libc.h"

#include <dlfcn.h>
#include <signal.h>
#include <sys/link.h>
#include <sys/elf.h>

namespace __asan {
void AsanApplyToGlobals(globals_op_fptr op, const void *needle) {
  UNIMPLEMENTED();
}

void InitializePlatformInterceptors() {}

void InitializePlatformExceptionHandlers() {

}

#if ASAN_DYNAMIC_SHADOW_ALLOCATION

static int AllocateShmImportedSymbol(const struct dl_phdr_info *info, size_t size,
			       void *data) {
  VReport(2, "Allocate shadow memory of imported symbols for %s (at %p)\n",
	  info->dlpi_name, (void *)info->dlpi_addr);

  // Address of .dynsym and .dynstr.
  Elf64_Addr dynsym_addr = 0;
  Elf64_Addr dynstr_addr = 0;

  // Iterate over program headers to find the .dynamic section.
  for (int i = 0; i < info->dlpi_phnum; i++) {
    const Elf64_Phdr *phdr = &info->dlpi_phdr[i];
    if (phdr->p_type != PT_DYNAMIC)
      continue;

    VReport(3, "  Found .dynamic section at: 0x%lx\n", phdr->p_vaddr);
    Elf64_Dyn *dynamic = (Elf64_Dyn *)(info->dlpi_addr + phdr->p_vaddr);

    // Iterate over the .dynamic array to find .dynsym and .dynstr_addr.
    for (Elf64_Dyn *dyn = dynamic; dyn->d_tag != DT_NULL; dyn++) {
      switch (dyn->d_tag) {
      case DT_SYMTAB:
	dynsym_addr = info->dlpi_addr + dyn->d_un.d_ptr;
	break;
      case DT_STRTAB:
	dynstr_addr = info->dlpi_addr + dyn->d_un.d_ptr;
	break;
      }
    }
  }

  // Return if not .dynsym or .dynstr are not present (unlikely).
  if (!dynsym_addr || !dynstr_addr) {
    VReport(2, "  .dynsym or .dynstr not found... Skipping\n");
    return 0;
  }

  Elf64_Sym *symtab = (Elf64_Sym*)dynsym_addr;

  // XXX: This assumes .dynsym is always followed by .dynstr.
  for (Elf64_Sym *sym = symtab; (Elf64_Addr)sym < dynstr_addr; sym++) {
    // Skip empty entries, non-global symbol and non-data symbol
    if (!sym->st_name
	|| !(ELF64_ST_BIND(sym->st_info) & STB_GLOBAL)
	|| !(ELF64_ST_TYPE(sym->st_info) & STT_OBJECT))
      continue;

    char *symname = (char *)(dynstr_addr + sym->st_name);
    VReport(3, "  Found imported global data symbol: %s\n", symname);

    uptr symaddr = (uptr) dlsym(RTLD_NEXT, symname);
    if (!symaddr) {
      // If the lookup using RTLD_NEXT failed, the sanitizer runtime library is
      // later in the library search order than the DSO that we are trying to
      // get the symbol from.
      symaddr = (uptr) dlsym(RTLD_DEFAULT, symname);
    }

    if (!symaddr) {
      VReport(3, "  Cannot fetch imported symbol address... Skipping\n");
    } else {
      AllocShadow(MEM_TO_SHADOW(symaddr));
    }
  }

  return 0;
}
#endif

void AsanLateInitPlatform() {
#if ASAN_DYNAMIC_SHADOW_ALLOCATION
  // Symbol imported from libraries made without ASAN are not registered
  // by __asan_report_globals and thus will likely have their shadow memory
  // unallocated.
  // Since GCC generated read access to this shadow memory, a pass must be
  // made to ensure its has been allocated.
  dl_iterate_phdr(AllocateShmImportedSymbol, NULL);
#endif
}

// No-op. QNX does not support static linkage anyway.
void AsanCheckDynamicRTPrereqs() {}

// No-op. QNX does not support static linkage anyway.
void AsanCheckIncompatibleRT() {}

// No-op. QNX does not support static linkage anyway.
void *AsanDoesNotSupportStaticLinkage() {
  return 0;
}

void FlushUnneededASanShadowMemory(uptr p, uptr size) {
  // Since asan's mapping is compacting, the shadow chunk may be
  // not page-aligned, so we only flush the page-aligned portion.
  ReleaseMemoryPagesToOS(MemToShadow(p), MemToShadow(p + size));
}

}  // namespace __asan

#endif  // SANITIZER_QNX
