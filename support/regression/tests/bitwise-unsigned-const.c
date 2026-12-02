/* bitwise-unsigned-const.c
   Test bitwise &, |, and ^ combining a signed operand with a same-sized
   unsigned constant, where usual arithmetic conversions make the result
   unsigned.
 */

#include <testfwk.h>

volatile int vi = -1;
volatile int vmin = -32767 - 1;
volatile short vs = -1;
volatile long vl = -1;
volatile unsigned int vu = 0xf000;
volatile unsigned long vul = 0xf0000000ul;
int ni = -1;

#define IS_UINT(e) _Generic ((e), unsigned int : 1, default : 0)
#define IS_INT(e) _Generic ((e), int : 1, default : 0)
#define IS_ULONG(e) _Generic ((e), unsigned long : 1, default : 0)

static long
passLong (long a)
{
  return a;
}

static long
retAnd (void)
{
  return vi & 0xf000u;
}

static int
shiftParam (int a)
{
  return (a & 0xf000u) >> 4;
}

void
testInt (void)
{
  int i;
  long l;
  unsigned char c;

  ASSERT ((vi & 0xf000u) > 0);
  ASSERT ((vi | 0xf000u) > 0);
  ASSERT ((vi ^ 0x0fffu) > 0);
  ASSERT ((0xf000u & vi) > 0);
  ASSERT ((vmin & 0x8000u) > 0);

  ASSERT (((vi & 0xf000u) >> 4) == 0x0f00);
  ASSERT (((vi & 0xff00u) >> 8) == 0x00ff);
  ASSERT (((0xff00u & vi) >> 8) == 0x00ff);
  ASSERT (((vi & 0xf000u) / 16) == 0x0f00);
  ASSERT (((vi & 0xf000u) % 7) == 1);
  ASSERT (((vi & 0xff00u & 0xf000u) >> 4) == 0x0f00);

  /* Unsuffixed hex literals outside the range of signed int are unsigned. */
  ASSERT (((vi & 0xff00) >> 8) == 0x00ff);
  ASSERT ((vmin & 0x8000) > 0);

  /* Test non-volatile int operands, including a function parameter. */
  ASSERT (((ni & 0xf000u) >> 4) == 0x0f00);
  ASSERT ((ni ^ 0x0fffu) > 0);
  ASSERT (shiftParam (-1) == 0x0f00);

  /* Test a volatile short operand. */
  ASSERT (((vs & 0xf000u) >> 4) == 0x0f00);
  ASSERT ((vs & 0xf000u) > 0);

  /* Verify zero-extension when the bitwise result widens to long. */
  l = vi & 0xf000u;
  ASSERT (l == 0xf000L);
  ASSERT (retAnd () == 0xf000L);
  ASSERT (passLong (vi & 0xf000u) == 0xf000L);
  ASSERT (passLong (vi ^ 0x0fffu) > 0);

  /* Store the expression result into int and unsigned char variables. */
  i = (vi & 0xf000u) >> 4;
  ASSERT (i == 0x0f00);
  c = (vi & 0xff00u) >> 8;
  ASSERT (c == 0xff);
  c = vi & 0x00f0u;
  ASSERT (c == 0xf0);

  ASSERT (IS_UINT (vi & 0xf000u));
  ASSERT (IS_UINT (vi | 0x0001u));
  ASSERT (IS_UINT (vi ^ 0x0fffu));
  ASSERT (IS_UINT (vs & 0xf000u));
}

void
testLong (void)
{
  ASSERT ((vl & 0xf0000000ul) > 0);
  ASSERT ((vl | 0xf0000000ul) > 0);
  ASSERT ((vl ^ 0x0ffffffful) > 0);
  ASSERT (((vl & 0xf0000000ul) >> 4) == 0x0f000000ul);
  ASSERT (((vl & 0xf0000000ul) / 16) == 0x0f000000ul);

  ASSERT (IS_ULONG (vl & 0xf0000000ul));
  ASSERT (IS_ULONG (vl | 1ul));
  ASSERT (IS_ULONG (vl ^ 1ul));
}

void
testLongLong (void)
{
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !defined(__SDCC_pdk15) // Lack of memory
  volatile long long vll = -1;

  ASSERT ((vll & 0xf000000000000000ull) > 0);
  ASSERT (((vll & 0xf000000000000000ull) >> 4) == 0x0f00000000000000ull);
  ASSERT ((vll ^ 0x0fffffffffffffffull) > 0);
#endif
}

/* Non-volatile locals hold values known at compile time. */
void
testKnownValue (void)
{
  int i = -1;
  long l = -1;

  ASSERT ((i & 0xf000u) > 0);
  ASSERT (((i & 0xff00u) >> 8) == 0x00ff);
  ASSERT ((i | 0x0001u) > 0);
  ASSERT ((i ^ 0x0fffu) > 0);
  ASSERT (((l & 0xf0000000ul) >> 4) == 0x0f000000ul);
  ASSERT ((l ^ 0x0ffffffful) > 0);
}

/* Signed operands combined with signed constants keep a signed type. */
void
testSignedConst (void)
{
  ASSERT (((vi & 0x7000) >> 4) == 0x0700);
  ASSERT ((vi | 0x7000) < 0);
  ASSERT ((vi ^ 0x0fff) < 0);
  ASSERT (((vi ^ 0x0fff) >> 4) < 0);
  ASSERT ((vl | 0x70000000l) < 0);

  ASSERT (IS_INT (vi & 0x7000));
  ASSERT (IS_INT (vi | 0x7000));
  ASSERT (IS_INT (vi ^ 0x0fff));
}

/* Unsigned operands combined with negative constants stay unsigned. */
void
testUnsignedObject (void)
{
  ASSERT (!((vu & -4096) < 0));
  ASSERT (!((vu | -4096) < 0));
  ASSERT (((vu & -4096) >> 4) == 0x0f00);
  ASSERT (!((vul | -1l) < 0));
  ASSERT (((vul & -268435456l) >> 4) == 0x0f000000ul);

  ASSERT (IS_UINT (vu & -4096));
  ASSERT (IS_UINT (vu | -4096));
  ASSERT (IS_UINT (vu ^ -1));
  ASSERT (IS_ULONG (vul | -1l));
}
