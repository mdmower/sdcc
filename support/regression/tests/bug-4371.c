/* Arithmetic results do not inherit top-level qualifiers. */

#include <testfwk.h>

#ifdef __SDCC
#pragma std_c23
#endif

#if defined (__SDCC) || (defined (__STDC_VERSION__) && __STDC_VERSION__ >= 202311L)
static const int a = 7, b = 11;
static const volatile int x = 13, y = 17;
static volatile int selectArm;
#endif

void
testBug (void)
{
#if defined (__SDCC) || (defined (__STDC_VERSION__) && __STDC_VERSION__ >= 202311L)
  /* typeof preserves qualifiers, so inspect the types before assigning. */
  typeof (selectArm ? a : b) chosen = 0;
  typeof (x + y) sum = 0;

  ASSERT (_Generic (&chosen, int *: 1, default: 0));
  ASSERT (_Generic (&sum, int *: 1, default: 0));
  selectArm = 0;
  chosen = selectArm ? a : b;
  ASSERT (chosen == 11);
  selectArm = 1;
  chosen = selectArm ? a : b;
  ASSERT (chosen == 7);
  sum = x + y;
  ASSERT (sum == 30);
#endif
}
