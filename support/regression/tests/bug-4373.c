/* Byte operands are promoted to int for remainder. */

#include <testfwk.h>

static volatile unsigned char u, v;
static volatile signed char s, t;

static void
checkSizes (void)
{
  ASSERT (sizeof (u % v) == sizeof (int));
  ASSERT (sizeof (s % t) == sizeof (int));
  ASSERT (sizeof (u % s) == sizeof (int));
  ASSERT (sizeof (s % u) == sizeof (int));
  ASSERT (sizeof ((unsigned char) 240 % (unsigned char) 250) == sizeof (int));
}

static void
checkValues (void)
{
  u = 240;
  v = 250;
  s = -3;
  t = -120;

  ASSERT (u % v == 240);
  ASSERT (u % (unsigned char) 16 == 0);
  /* A negative dividend does not turn a zero remainder negative. */
  ASSERT (t % s == 0);
  ASSERT (s % u == -3);
  ASSERT (v % s == 1);
  ASSERT (t % (signed char) 7 == -1);
}

#if defined (__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
static void
checkBool (void)
{
  volatile _Bool b = 1, d = 1;
  ASSERT (sizeof (b % d) == sizeof (int));
  ASSERT (u % b == 0);
  ASSERT (b % v == 1);
  ASSERT (b % d == 0);
#if __STDC_VERSION__ >= 201112L
  ASSERT (_Generic (b % d, int: 1, default: 0));
#endif
}
#endif

#if defined (__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
static void
checkTypes (void)
{
  ASSERT (_Generic (u % v, int: 1, default: 0));
  ASSERT (_Generic (s % t, int: 1, default: 0));
  ASSERT (_Generic (u % s, int: 1, default: 0));
  ASSERT (_Generic (s % u, int: 1, default: 0));
  ASSERT (_Generic ((unsigned char) 240 % (unsigned char) 250, int: 1, default: 0));
}
#endif

void
testBug (void)
{
  checkSizes ();
  checkValues ();
#if defined (__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
  checkBool ();
#if __STDC_VERSION__ >= 201112L
  checkTypes ();
#endif
#endif
}
