/* Integer promotion precedes conversion of char and _BitInt to a common type. */

#include <limits.h>
#include <testfwk.h>

#if defined (__SDCC)
#pragma std_c23
#define TEST_BITINT_MAXWIDTH __SDCC_BITINT_MAXWIDTH
#elif defined (BITINT_MAXWIDTH)
#define TEST_BITINT_MAXWIDTH BITINT_MAXWIDTH
#endif

void
testBug (void)
{
#if defined (TEST_BITINT_MAXWIDTH) && TEST_BITINT_MAXWIDTH >= 4 && INT_MAX >= UCHAR_MAX
  volatile unsigned _BitInt(4) n = 3;
  volatile _BitInt(4) s = -1;
  volatile unsigned char u = 240;
  volatile _Bool c = 0;
  volatile unsigned char count = 1;

  ASSERT (_Generic (c ? n : u, int: 1, default: 0));
  ASSERT (_Generic (c ? u : n, int: 1, default: 0));
  ASSERT (_Generic (n | u, int: 1, default: 0));
  ASSERT (_Generic (u | n, int: 1, default: 0));
  ASSERT (_Generic (n + c, int: 1, default: 0));
  ASSERT (_Generic (c + n, int: 1, default: 0));
  ASSERT ((c ? n : u) == 240);
  ASSERT ((c ? u : n) == 3);
  ASSERT ((n | u) == 243);
  ASSERT ((u | n) == 243);
  ASSERT ((u | s) == -1);
  ASSERT ((s | u) == -1);
  c = 1;
  ASSERT ((c ? n : u) == 3);
  ASSERT ((c ? u : n) == 240);
  ASSERT (n + c == 4);
  ASSERT (c + n == 4);

  /* A shift keeps the bit-precise type of its left operand. */
  ASSERT (_Generic (n << count, unsigned _BitInt(4): 1, default: 0));
  ASSERT ((n << count) == 6);
#endif
}
