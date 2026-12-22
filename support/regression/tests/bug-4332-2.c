/* bug-4332-2.c
   Test compile-time folding of division and remainder on local variables
   that hold constant values. The cases cover signed long long,
   _BitInt(48), unsigned long remainders above 32-bit LONG_MAX, 32-bit
   LONG_MIN % -1, and long, unsigned int, and char operands.
 */

#include <testfwk.h>

#if !defined(__SDCC_pic14) && !defined(__SDCC_pic16) && !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !defined(__SDCC_pdk15) // Lack of memory
#define TEST_LONGLONG

/* Local y holds a constant in one of two long long remainders by 2^62. */
static long long
difference (long long a, long long b)
{
  long long x = a, y = b;

  y = -936112570201091111LL;
  return x % 4611686018427387904LL - y % 4611686018427387904LL;
}

static long long
quotientLongLong (void)
{
  long long y = -936112570201091111LL;

  return y / 1000000007LL;
}

static long long
remainderLongLong (void)
{
  long long y = -936112570201091111LL;

  return y % 1000000007LL;
}

static long long
remainderPositive (void)
{
  long long y = 936112570201091111LL;

  return y % -1000000007LL;
}

static long long
quotientSmall (void)
{
  long long y = -7;

  return y / 2;
}

#if defined(__SDCC) && __SDCC_BITINT_MAXWIDTH >= 48
static long long
remainderBitInt (void)
{
  _BitInt(48) y = -93611257020109LL, z = 1000000007LL;

  return y % z;
}
#endif
#endif

static unsigned long
remainderUnsignedLong (void)
{
  unsigned long y = 3000000000UL;

  return y % 4000000000UL;
}

static long
quotientLong (void)
{
  long y = -123456789L;

  return y / 1000L;
}

static long
remainderLong (void)
{
  long y = -123456789L;

  return y % 1000L;
}

static unsigned int
quotientUnsigned (void)
{
  unsigned int y = 60000u;

  return y / 7u;
}

static unsigned int
remainderUnsigned (void)
{
  unsigned int y = 60000u;

  return y % 50000u;
}

#ifdef __SDCC
/* Compiled only with SDCC because LONG_MIN % -1 is undefined in C and can
   trap at run time on the host. */
static long
remainderMinimum (void)
{
  long y = -2147483647L - 1L;

  return y % -1L;
}
#endif

static int
quotientChars (void)
{
  unsigned char y = 200;
  signed char z = -7;

  return y / z;
}

static int
remainderChars (void)
{
  signed char y = -100;
  unsigned char z = 200;

  return y % z;
}

void
testBug (void)
{
#ifdef TEST_LONGLONG
  ASSERT (difference (0, 0) == 936112570201091111LL);
  ASSERT (difference (-4611686018427387909LL, 0) == 936112570201091106LL);
  ASSERT (quotientLongLong () == -936112563LL);
  ASSERT (remainderLongLong () == -648303170LL);
  ASSERT (remainderPositive () == 648303170LL);
  ASSERT (quotientSmall () == -3);
#if defined(__SDCC) && __SDCC_BITINT_MAXWIDTH >= 48
  ASSERT (remainderBitInt () == -256364832LL);
#endif
#endif

  ASSERT (remainderUnsignedLong () == 3000000000UL);
  ASSERT (quotientLong () == -123456L);
  ASSERT (remainderLong () == -789L);
  ASSERT (quotientUnsigned () == 8571u);
  ASSERT (remainderUnsigned () == 10000u);
#ifdef __SDCC
  ASSERT (remainderMinimum () == 0L);
#endif
  ASSERT (quotientChars () == -28);
  ASSERT (remainderChars () == -100);
}
