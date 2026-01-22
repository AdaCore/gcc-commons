/* { dg-do run } */
/* We want a gc_zbs architecture, but this is a run test, so accept whatever is
   available.  */
#include <stdint-gcc.h>
int32_t a, b;
int32_t d;
int64_t f = (int64_t)695372 * 1000000 + 830942;
int main() {
  int64_t h;
  d = 0;
  for (; d < 1; d = 1)
    --f;
  d |= b = f;
  h = d;
  a = h >> 40;
  if (a != -1)
    __builtin_abort ();
  __builtin_exit (0);
}
