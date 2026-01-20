/* { dg-do compile } */
/* { dg-options "-march=rv64gcv -mabi=lp64d -O3 -fno-schedule-insns -fno-schedule-insns2" } */
/* { dg-final { check-function-bodies "**" "" } } */

extern int wsize;

typedef unsigned short Posf;
#define NIL 0

/*
** foo:
** ...
** addi\s+\s*[a-x0-9]+,\s*[a-x0-9]+,\s*-1
** ...
** vid\.v\s+v[0-9]+
** ...
** vrsub\.vx\s+[a-x0-9]+,\s*[a-x0-9]+,\s*[a-x0-9]+
** ...
*/
void foo (Posf *p)
{
  register unsigned n, m;
  do {
      m = *--p;
      *p = (Posf)(m >= wsize ? m-wsize : NIL);
  } while (--n);
}
