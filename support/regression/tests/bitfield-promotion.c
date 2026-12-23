/* bitfield-promotion.c
   The integer promotions of a bit-field that is narrower than int in an
   operation with a char or with a second bit-field. C promotes both
   operands to int, so the result is an int, and an operand below 0 keeps
   its value in an operation with an unsigned operand.
 */

#include <testfwk.h>

volatile struct
{
  unsigned int w15 : 15;
  unsigned int w9 : 9;
  unsigned int b8 : 8;
  unsigned int a5 : 5;
  unsigned int n4 : 4;
  unsigned int a : 3;
  signed int s4 : 4;
  signed int s8 : 8;
  signed int s9 : 9;
} bf = {12000, 300, 200, 21, 15, 5, -3, -56, -200};

volatile unsigned char u = 200;
volatile unsigned char u7 = 7;
volatile signed char sc = -7;
volatile signed char sc56 = -56;
volatile unsigned char c1 = 1;

/* An unsigned bit-field of 9 to 15 bits and an unsigned char */
void
testUnsignedChar (void)
{
  long l;

  ASSERT ((bf.w15 % u7) - 30000 < 0);
  ASSERT ((bf.w15 / u7) - 30000 < 0);
  ASSERT ((bf.w15 | u7) - 30000 < 0);
  ASSERT ((bf.w15 ^ u7) - 30000 < 0);
  ASSERT ((bf.w15 & u7) - 30000 < 0);
  ASSERT ((c1 ? bf.w15 : u7) - 30000 < 0);
  ASSERT ((bf.w9 * u7) - 30000 < 0);
  ASSERT (-(bf.w15 % u7) < 0);

  ASSERT ((u7 % bf.w15) - 30000 < 0);
  ASSERT ((u7 / bf.w15) - 30000 < 0);
  ASSERT ((u7 | bf.w15) - 30000 < 0);
  ASSERT ((u7 & bf.w15) - 30000 < 0);
  ASSERT ((c1 ? u7 : bf.w15) - 30000 < 0);

  l = (bf.w15 % u7) - 30000;
  ASSERT (l == -29998L);
  l = (bf.w15 / u7) - 30000;
  ASSERT (l == -28286L);
  l = (bf.w9 ^ u7) - 30000;
  ASSERT (l == -29701L);
  ASSERT (((bf.w15 & u7) - 1) / 2 == 0);

  /* the values */
  ASSERT (bf.w15 % u7 == 2);
  ASSERT (bf.w15 / u7 == 1714);
  ASSERT ((bf.w15 | u7) == 12007);
  ASSERT (bf.w9 * u7 == 2100);
  ASSERT (bf.w15 > u);
  ASSERT (u < bf.w9);
}

/* A comparison of an unsigned operand with a signed operand that is
   below 0 */
void
testCompare (void)
{
  /* two bit-fields */
  ASSERT (bf.a5 > bf.s4);
  ASSERT (bf.s4 < bf.a5);
  ASSERT (bf.n4 > bf.s4);
  ASSERT (!(bf.n4 <= bf.s4));
  ASSERT (bf.b8 > bf.s4);
  ASSERT (bf.b8 > bf.s8);
  ASSERT (bf.s8 < bf.b8);
  ASSERT (bf.w15 > bf.s4);
  ASSERT (bf.s4 < bf.w15);
  ASSERT (bf.w15 > bf.s9);
  ASSERT (bf.w9 > bf.s9);
  ASSERT (bf.s9 <= bf.w9);

  /* a bit-field and a char */
  ASSERT (bf.b8 > sc);
  ASSERT (sc < bf.b8);
  ASSERT (bf.s4 < u);
  ASSERT (u > bf.s4);
  ASSERT (bf.s8 < u);
  ASSERT (u >= bf.s8);

  /* 200 and -56 have the same low 8 bits */
  ASSERT (bf.b8 != bf.s8);
  ASSERT (!(bf.b8 == bf.s8));
  ASSERT (bf.s8 != u);
  ASSERT (!(bf.b8 == sc56));

  /* a constant */
  ASSERT (bf.b8 > -1);
  ASSERT (!(bf.b8 == -56));

  /* the type of the signed operand holds the unsigned operand */
  ASSERT (bf.a > bf.s4);
  ASSERT (bf.s9 < bf.a);
  ASSERT (bf.b8 > bf.s9);
  ASSERT (bf.a > sc);
  ASSERT (bf.s4 < 3);
}

/* The remainder */
void
testRemainder (void)
{
  int i;

  i = bf.b8 % sc;
  ASSERT (i == 4);
  i = sc % bf.b8;
  ASSERT (i == -7);
  i = u % bf.s4;
  ASSERT (i == 2);
  i = bf.s8 % u;
  ASSERT (i == -56);
  i = bf.b8 % -7;
  ASSERT (i == 4);

  ASSERT (bf.b8 % sc == 4);
  ASSERT (sc % bf.b8 < 0);
  ASSERT ((bf.b8 % sc) - 10 == -6);
}

/* The result as a condition */
void
testCondition (void)
{
  unsigned char c;

  /* 200 ^ -56 is not 0 for an int */
  c = 0;
  if (bf.b8 ^ bf.s8)
    c = 1;
  ASSERT (c == 1);
  c = (bf.b8 ^ sc56) ? 1 : 0;
  ASSERT (c == 1);

  bf.b8 = 203;
  c = 1;
  if (bf.b8 % sc)
    c = 0;
  ASSERT (c == 1);
  bf.b8 = 200;

  /* the truth value of '&' and '|' */
  ASSERT (bf.b8 & sc);
  ASSERT (bf.s4 | u);
  ASSERT (!(bf.a & bf.s8));
}

void
testTypes (void)
{
#if defined (__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
  ASSERT (_Generic (bf.w15 % u7, int: 1, default: 0));
  ASSERT (_Generic (bf.w15 / u7, int: 1, default: 0));
  ASSERT (_Generic (bf.w15 | u7, int: 1, default: 0));
  ASSERT (_Generic (bf.w15 ^ u7, int: 1, default: 0));
  ASSERT (_Generic (bf.w15 & u7, int: 1, default: 0));
  ASSERT (_Generic (bf.w9 * u7, int: 1, default: 0));
  ASSERT (_Generic (c1 ? bf.w15 : u7, int: 1, default: 0));
  ASSERT (_Generic (u7 % bf.w15, int: 1, default: 0));
  ASSERT (_Generic (bf.b8 % sc, int: 1, default: 0));
  ASSERT (_Generic (bf.s4 % u, int: 1, default: 0));
#endif
}
