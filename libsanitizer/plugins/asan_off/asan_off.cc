/* GCC plugin to set ASAN shadow_offset

   Copyright 2026 AdaCore
   by Alexandre Oliva <oliva@adacore.com>

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.

 */

/* This plugin enables users to override the Address Sanitizer
   shadow_offset even in cases that -fasan-shadow-offset doesn't
   allow.

   It may enable combining code to be compiled by toolchains whose
   address sanitizers don't use the same ASAN shadow offset.

   First, find out the shadow offset used by the compiler whose ASAN
   runtime you wish to use.  Compile with -O -fsanitize=address -S
   some simple code such as: ``int f(int *p) { return *p; }``, using
   that compiler, then look for a large constant in the assembly
   output added to the shifted ``p``.  If the compiler is GCC, it may
   be easier to identify the constant in the -fdump-tree-optimized
   output.  There should be a sequence of statements roughly like:

     _5 = (<integral type>) p_2(D);
     _6 = _5 >> <shift constant>;
     _7 = _6 + <shadow offset>;      <--- this is the wanted constant
     _8 = (signed char *) _7;

   Then, for any other [target-]gcc you wish to use to compile ASAN
   code to link using the above compiler's ASAN runtime:

   - Build the plugin with [native-]g++ asan_off.cc -fPIC -shared -o \
     asan_off.so -I $([target-]gcc -print-file-name=plugin/include) \
     -Wl,-export-dynamic -g -O2

   - Then compile your code adding to the [target-]gcc command line \
     -fplugin=./asan_off.so -fplugin-arg-asan_off-shadow_offset=123456789
     replacing 123456789 by the ASAN runtime's <shadow offset>
     identified above.

   Note that using the ASAN runtime's offset may not always be enough
   to enable interoperation between different compilers's outputs.
*/

#include <gcc-plugin.h>
#include <plugin-version.h>
#include <diagnostic.h>

#include <tree.h>
#include <stringpool.h>
#include <attribs.h>
#include <asan.h>

int plugin_is_GPL_compatible = 1;

int plugin_init(struct plugin_name_args   *args,
		struct plugin_gcc_version *vers) {
  if (!plugin_default_version_check(vers, &gcc_version))
    warning (0, "plugin compiled for GCC %s, using with %s",
	     gcc_version.basever, vers->basever);

  const char *ofst = NULL;
  for (int i = 0; i < args->argc; i++)
    if (strcmp (args->argv[i].key, "shadow_offset") == 0)
      ofst = args->argv[i].value;
    else
      warning (0, "unsupported plugin argument %s", args->argv[i].key);

  if (ofst && !(sanitize_flags_p (SANITIZE_ADDRESS)
		|| sanitize_flags_p (SANITIZE_HWADDRESS)))
    warning (0, "plugin has no effect when address sanitizer is not enabled");
  else if (!ofst)
    warning (0, "plugin has no effect without -fplugin-arg-%s-shadow_offset=%<ofset%>",
	     args->base_name);

  if (ofst && !set_asan_shadow_offset (ofst))
    error ("address sanitizer rejected offset %s", ofst);

  return 0;
}
