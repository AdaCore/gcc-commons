/* { dg-do compile } */
/* { dg-require-effective-target ilp32 } */
/* { dg-options "-O1 -mvis3 -mcpu=ultrasparc" } */

float fnegs (float a)
{
  return -a;
}

double fnegd (double a)
{
  return -a;
}

float fmuls (float a, float b)
{
  return a * b;
}

double fmuld (double a, double b)
{
  return a * b;
}

double fsmuld (float a, float b)
{
#if FIX_UT699 /* This macro is local to AdaCore.  The workaround disables
		 fsmuld entirely and irrevocably.  This workaround enables the
		 test to find what it is looking for, without disabling it
		 entirely.  We could just xfail the test for fsmuld below on
		 leon3-*-elf, but this is more precise.  */
  double out;
  asm ("fsmuld\t%1, %2, %0" : "=f" (out) : "f" ((double)a), "f" ((double)b));
  return out;
#else
  return (double)a * (double)b;
#endif
}

double fnsmuld (float a, float b)
{
  return -((double)a * (double)b);
}

/* { dg-final { scan-assembler-times "movwtos\t%" 13 } } */
/* { dg-final { scan-assembler "fnegs\t%" } } */
/* { dg-final { scan-assembler "fnegd\t%" } } */
/* { dg-final { scan-assembler "fmuls\t%" } } */
/* { dg-final { scan-assembler "fmuld\t%" } } */
/* { dg-final { scan-assembler "fsmuld\t%" } } */
/* { dg-final { scan-assembler "fnsmuld\t%" } } */
