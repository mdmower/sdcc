/** vaargs-no-named-parameter.c
    Tests C23 variadic functions declared with (...) and no named
    parameters, covering call-site return value handling with more than
    3 bytes of arguments as well as reading arguments via va_arg.
 */

#include <testfwk.h>

#include <stdarg.h>

/* Limit assertions to mcs51, ds390, stm8, and the host; z80 reads
   arguments of some (...) functions from the wrong address. */
#if defined (__SDCC_mcs51) || defined (__SDCC_ds390) \
    || defined (__SDCC_stm8) || defined (PORT_HOST)
#define TEST_VAARGS
#endif

#ifdef TEST_VAARGS
#ifdef __SDCC
#pragma std_c23
#endif

/* Pass a dummy second argument for host compilers that default to an
   earlier C standard; C23 ignores any argument after ap. */
#define VA_START(ap) va_start (ap, 0)

static unsigned char g;
static unsigned int gw;

static unsigned char
zero (...)
{
  return 0;
}

static unsigned char
one (...)
{
  return 1;
}

static unsigned int
zeroWord (...)
{
  return 0;
}

static unsigned int
oneWord (...)
{
  return 0x100;
}

/* Reads the first argument with no locals on the stack. */
static int
first (...)
{
  va_list ap;
  int x;

  VA_START (ap);
  x = va_arg (ap, int);
  va_end (ap);
  return x;
}

/* Reads the first argument with an array allocated on the stack. */
static int
firstFrame (...)
{
  va_list ap;
  volatile int pad[2];

  VA_START (ap);
  pad[1] = va_arg (ap, int);
  va_end (ap);
  return pad[1];
}

/* Test a callee-saves (...) function on mcs51 outside the huge model,
   where callee-saves functions are rejected. */
#if defined (__SDCC_mcs51) && !defined (__SDCC_MODEL_HUGE)
#pragma callee_saves addCalleeSaves
#endif

static int
addCalleeSaves (...)
{
  va_list ap;
  int x;

  VA_START (ap);
  x = va_arg (ap, int);
  x += va_arg (ap, int);
  va_end (ap);
  return x;
}

/* Sums n trailing int arguments, where n is passed first. */
static unsigned char
sum (...)
{
  va_list ap;
  unsigned char n, s = 0;

  VA_START (ap);
  n = va_arg (ap, int);
  while (n--)
    s += va_arg (ap, int);
  va_end (ap);
  return s;
}

static long
second (...)
{
  va_list ap;
  long x;

  VA_START (ap);
  x = va_arg (ap, int);
  x = va_arg (ap, long);
  va_end (ap);
  return x;
}

static unsigned char
ifZero (void)
{
  if (zero (1, 2))
    return 1;
  return 2;
}

static unsigned char
ifOne (void)
{
  if (one (0, 0))
    return 1;
  return 2;
}

static unsigned char
ifZeroLong (void)
{
  if (zero (0x11223344L))
    return 1;
  return 2;
}

static unsigned char
ifZeroWord (void)
{
  if (zeroWord (1, 2))
    return 1;
  return 2;
}

static unsigned char
ifOneWord (void)
{
  if (oneWord (0, 0))
    return 1;
  return 2;
}

static unsigned char
ifSum (void)
{
  if (sum (2, 3, -3))
    return 1;
  return 2;
}

static unsigned char
orZero (void)
{
  g = 0x80;
  return zero (1, 2) | g;
}

static unsigned int
orZeroWord (void)
{
  gw = 0x8040;
  return zeroWord (1, 2) | gw;
}

static unsigned char
addZero (void)
{
  return zero (1, 2) + 0x40;
}

static unsigned char
assignZero (void)
{
  unsigned char x = zero (1, 2);

  return x;
}

static unsigned char
twoBytes (void)
{
  if (zero (1))
    return 1;
  return 2;
}

static unsigned char
noArguments (void)
{
  if (one ())
    return 1;
  return 2;
}

static unsigned char
ifPointer (unsigned char (*f) (...))
{
  if (f (1, 2))
    return 1;
  return 2;
}
#endif

void
testResult (void)
{
#ifdef TEST_VAARGS
  ASSERT (ifZero () == 2);
  ASSERT (ifOne () == 1);
  ASSERT (ifZeroLong () == 2);
  ASSERT (ifZeroWord () == 2);
  ASSERT (ifOneWord () == 1);
  ASSERT (ifSum () == 2);
  ASSERT (orZero () == 0x80);
  ASSERT (orZeroWord () == 0x8040);
  ASSERT (addZero () == 0x40);
  ASSERT (assignZero () == 0);
  ASSERT (twoBytes () == 2);
  ASSERT (noArguments () == 1);
  ASSERT (ifPointer (zero) == 2);
  ASSERT (ifPointer (one) == 1);
#endif
}

void
testArguments (void)
{
#ifdef TEST_VAARGS
  int x;

  x = first (7);
  ASSERT (x == 7);
  x = first (0x1234, 5);
  ASSERT (x == 0x1234);
  x = firstFrame (8);
  ASSERT (x == 8);
  x = firstFrame (-2, 3, 4);
  ASSERT (x == -2);
  x = addCalleeSaves (0x0102, 0x1020);
  ASSERT (x == 0x1122);
  ASSERT (sum (2, 3, 4) == 7);
  ASSERT (sum (3, 10, 20, 30) == 60);
  ASSERT (sum (0) == 0);
  ASSERT (second (1, 0x12345678L) == 0x12345678L);
#endif
}
