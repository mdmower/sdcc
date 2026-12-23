/* bitfield-unary.c
   Tests unary '-' and '~' on bit-field operands under C integer promotions.
   Bit-fields narrower than int promote to int, and int-width bit-fields
   promote to int or unsigned int.
 */

#include <testfwk.h>

#include <limits.h>

#define INT_BITS (sizeof (int) * CHAR_BIT)

volatile struct
{
  unsigned int w15 : 15;
  unsigned int w9 : 9;
  signed int s9 : 9;
  signed int s15 : 15;
  unsigned int m15 : 15;
  unsigned int z15 : 15;
  signed int min9 : 9;
  unsigned int a : 3;
  signed int s4 : 4;
  unsigned int one : 1;
  unsigned int full : INT_BITS;
  signed int sfull : INT_BITS;
} bf = {20000, 300, -3, -5, 0x7fff, 0, -256, 5, -3, 1, UINT_MAX - 25535u, -2};

volatile unsigned int ufull = UINT_MAX - 25535u;
volatile unsigned char c1 = 1;

long
negate (void)
{
  return -bf.w15;
}

long
complement (void)
{
  return ~bf.s9;
}

void
testMinus (void)
{
  long l;
  int i;
  unsigned char c;

  ASSERT (-bf.w15 < 0);
  ASSERT (-bf.w15 == -20000);
  ASSERT (-bf.w15 > -30000);
  ASSERT ((long) -bf.w15 == -20000L);
  ASSERT ((long) -bf.w9 == -300L);
  ASSERT ((long) -bf.m15 == -32767L);
  ASSERT (-bf.w15 / 2 == -10000);
  ASSERT (-bf.w15 % 7 == -1);
  ASSERT (-bf.w15 * 2L == -40000L);
  ASSERT (-bf.w15 + bf.w15 == 0);
  ASSERT ((c1 ? -bf.w15 : 1) == -20000);
  ASSERT (- -bf.w15 == 20000);
  ASSERT (-(+bf.w15) == -20000);
  ASSERT (!-bf.z15);
  ASSERT (negate () == -20000L);

  l = -bf.w15;
  ASSERT (l == -20000L);
  i = -bf.w15;
  ASSERT (i == -20000);
  c = -bf.w15;
  ASSERT (c == 224);

  ASSERT ((long) -bf.s9 == 3L);
  ASSERT ((long) -bf.s15 == 5L);
  ASSERT (-bf.s9 > bf.s9);
  ASSERT ((long) -bf.full == (long) -ufull);
  ASSERT ((long) -bf.sfull == 2L);

  /* Negating -256 yields 256, beyond a 9-bit signed bit-field's range. */
  ASSERT (-bf.min9 > 255);
  ASSERT (-bf.min9 == 256);
  ASSERT ((long) -bf.min9 == 256L);
}

void
testComplement (void)
{
  long l;
  int i;
  unsigned char c;

  ASSERT (~bf.w15 < 0);
  ASSERT (~bf.w15 == -20001);
  ASSERT ((long) ~bf.w15 == -20001L);
  ASSERT ((long) ~bf.w9 == -301L);
  ASSERT ((long) ~bf.z15 == -1L);
  ASSERT (~bf.w15 / 2 == -10000);
  ASSERT (~bf.w15 + 1L == -20000L);
  ASSERT (~bf.w15 + bf.w15 == -1);
  ASSERT ((~bf.w15 & 0x8000) != 0);
  ASSERT ((unsigned char) (~bf.w15 >> 8) == 0xb1);
  ASSERT (~~bf.w15 == 20000);
  ASSERT (-~bf.w15 == 20001);
  ASSERT (~-bf.w15 == 19999);

  /* After promotion to int, ~0x7fff is non-zero (not 0 as in 15 bits). */
  ASSERT (~bf.m15);
  ASSERT (!~bf.m15 == 0);
  c = ~bf.m15 ? 1 : 0;
  ASSERT (c == 1);

  l = ~bf.w15;
  ASSERT (l == -20001L);
  i = ~bf.w9;
  ASSERT (i == -301);
  c = ~bf.w15;
  ASSERT (c == 223);

  ASSERT (~bf.s9 == 2);
  ASSERT ((long) ~bf.s9 == 2L);
  ASSERT (~bf.s15 == 4);
  ASSERT (!(~bf.s9 < 0));
  ASSERT (~(int) bf.s9 == 2);
  ASSERT (~bf.min9 == 255);
  ASSERT (complement () == 2L);
  ASSERT ((long) ~bf.full == (long) ~ufull);
  ASSERT ((long) ~bf.sfull == 1L);
}

/* Narrow bit-fields evaluated for 8-bit char results and widened to long. */
void
testChar (void)
{
  unsigned char c;
  signed char sc;

  c = ~bf.a;
  ASSERT (c == 250);
  sc = ~bf.a;
  ASSERT (sc == -6);
  c = ~bf.s4;
  ASSERT (c == 2);
  c = ~bf.one;
  ASSERT (c == 254);
  c = ~bf.a ^ 1;
  ASSERT (c == 251);
  ASSERT ((unsigned char) ~bf.a == 250);
  ASSERT ((unsigned char) ~bf.a > 100);
  ASSERT ((signed char) ~bf.s4 == 2);

  c = -bf.a;
  ASSERT (c == 251);
  sc = -bf.s4;
  ASSERT (sc == 3);
  ASSERT ((unsigned char) -bf.a == 251);
  ASSERT ((unsigned char) -bf.a > 100);

  ASSERT ((long) ~bf.a == -6L);
  ASSERT ((long) -bf.a == -5L);
  ASSERT ((long) ~bf.one == -2L);
  ASSERT ((long) -bf.one == -1L);
}

/* Unary '-' and '~' results stored back into the bit-field. */
void
testAssign (void)
{
  bf.w15 = ~bf.w15;
  ASSERT (bf.w15 == 12767);
  bf.w15 = ~bf.w15;
  ASSERT (bf.w15 == 20000);
  bf.w9 = -bf.w9;
  ASSERT (bf.w9 == 212);
  bf.w9 = -bf.w9;
  ASSERT (bf.w9 == 300);
  bf.s9 = -bf.s9;
  ASSERT (bf.s9 == 3);
  bf.s9 = ~bf.s9;
  ASSERT (bf.s9 == -4);
  bf.s9 = -3;
  bf.a = ~bf.a;
  ASSERT (bf.a == 2);
  bf.a = ~bf.a;
  ASSERT (bf.a == 5);
}

/* Unary '+' and '!' on bit-field operands. */
void
testPlusNot (void)
{
  ASSERT (+bf.w15 == 20000);
  ASSERT ((+bf.w15) - 30000 < 0);
  ASSERT ((long) +bf.s9 == -3L);
  ASSERT (!bf.w15 == 0);
  ASSERT (!bf.z15 == 1);
  ASSERT (!bf.s9 == 0);
}

void
testTypes (void)
{
#if defined (__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
  ASSERT (_Generic (-bf.w15, int: 1, default: 0));
  ASSERT (_Generic (~bf.w15, int: 1, default: 0));
  ASSERT (_Generic (+bf.w15, int: 1, default: 0));
  ASSERT (_Generic (!bf.w15, int: 1, default: 0));
  ASSERT (_Generic (-bf.s9, int: 1, default: 0));
  ASSERT (_Generic (~bf.s9, int: 1, default: 0));
  ASSERT (_Generic (-bf.a, int: 1, default: 0));
  ASSERT (_Generic (~bf.a, int: 1, default: 0));
  ASSERT (_Generic (-bf.full, unsigned int: 1, default: 0));
  ASSERT (_Generic (~bf.full, unsigned int: 1, default: 0));
  ASSERT (_Generic (+bf.full, unsigned int: 1, default: 0));
  ASSERT (_Generic (-bf.sfull, int: 1, default: 0));
  ASSERT (_Generic (~bf.sfull, int: 1, default: 0));
#endif
  ASSERT (sizeof (-bf.w15) == sizeof (int));
  ASSERT (sizeof (~bf.w15) == sizeof (int));
  ASSERT (sizeof (+bf.w15) == sizeof (int));
  ASSERT (sizeof (!bf.w15) == sizeof (int));
}
