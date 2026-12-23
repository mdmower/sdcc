/* A standard integer type outranks an equally wide _BitInt. */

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
#if defined (TEST_BITINT_MAXWIDTH) && TEST_BITINT_MAXWIDTH >= 16 && INT_MAX == 32767
  volatile int i = -4;
  volatile unsigned int u = 1;
  volatile _BitInt(16) n = 2;
  volatile unsigned _BitInt(16) m = 1;
  volatile int c = 0;

  ASSERT (_Generic (i + n, int: 1, default: 0));
  ASSERT (_Generic (n + i, int: 1, default: 0));
  ASSERT (_Generic (i + m, unsigned int: 1, default: 0));
  ASSERT (_Generic (m + i, unsigned int: 1, default: 0));
  ASSERT (_Generic (u + n, unsigned int: 1, default: 0));
  ASSERT (_Generic (n + u, unsigned int: 1, default: 0));
  ASSERT (_Generic (u + m, unsigned int: 1, default: 0));
  ASSERT (_Generic (m + u, unsigned int: 1, default: 0));
  ASSERT (_Generic (c ? i : n, int: 1, default: 0));
  ASSERT (_Generic (c ? n : i, int: 1, default: 0));
  ASSERT (i + n == -2);
  ASSERT (n + i == -2);
  ASSERT (i + m == UINT_MAX - 2);
  ASSERT (m + i == UINT_MAX - 2);
  ASSERT ((c ? i : n) == 2);
  ASSERT ((c ? n : i) == -4);

  /* Equal widths do not make an integer shift use a common type. */
  c = 1;
  ASSERT (_Generic (n << c, _BitInt(16): 1, default: 0));
  ASSERT ((n << c) == 4);
#endif
}
