/* Various Solaris versions have been known to have problems with the
 * pthread initialization macros when __STDC__ is defined.
 *
 * Origin: Kaveh Ghazi (ghazi@caip.rutgers.edu) 9/27/2006.
 */

/* { dg-do compile } */
/* { dg-require-effective-target pthread_h } */
/* { dg-options "-Wextra -Wall -ansi" } */
/* We need to define _HPUX_SOURCE on hpux11.11 for id_t and spu_t types.  */
/* { dg-options "-Wextra -Wall -ansi -D_HPUX_SOURCE" { target { *-*-hpux* } } } */
/* { dg-options "-Wextra -Wall -ansi -D_XOPEN_SOURCE=500" { target { powerpc-ibm-aix* } } } */
/* The definition of PTHREAD_MUTEX_INITIALIZER is missing an initializer for
   mutexAttr.mutexAttrType in kernel mode for various VxWorks versions.  */
/* { dg-xfail-if "missing initializer" { vxworks_kernel } } */
/* QNX headers use 'inline' under __EXT_QNX, which _QNX_SOURCE=1 (predefined) always enables;
   undefine _QNX_SOURCE to suppress __EXT_QNX and keep strict C89 mode.  */
/* { dg-options "-Wextra -Wall -ansi -U_QNX_SOURCE" { target { *-*-nto-qnx* } } } */

#include "pthread-init-common.h"

