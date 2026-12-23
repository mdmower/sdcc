/* bitfield-int-width.c
   Test integer promotion of unsigned int-width bit-fields (which promote
   to unsigned int) alongside narrower and signed bit-fields (which promote
   to int). Each bit-field expression is checked against the same expression
   using objects of the promoted types.
 */

#include <testfwk.h>

#include <limits.h>

#define INT_BITS (sizeof (int) * CHAR_BIT)

/* BIG exceeds INT_MAX for every int width (40000 when int is 16 bits). */
#define BIG (UINT_MAX - 25535u)

volatile struct
{
  unsigned int a : 3;
  unsigned int full : INT_BITS;
  unsigned int w15 : INT_BITS - 1;
  signed int s : 4;
  unsigned int full2 : INT_BITS;
  signed int sfull : INT_BITS;
  unsigned int b : 2;
} bf = {5, BIG, 20000, -3, 3, -2, 3};

volatile unsigned int ufull = BIG;
volatile unsigned int ufull2 = 3;
volatile int ia = 5;
volatile int iw15 = 20000;
volatile int is = -3;
volatile int isfull = -2;
volatile unsigned char c1 = 1;
volatile unsigned char c0 = 0;

/* Widening to long exposes signedness mismatches on 16-bit int targets. */
#define SAME(e, r) ASSERT ((long) (e) == (long) (r))

/* Test an unsigned int-width bit-field with a narrower unsigned bit-field. */
void
testNarrowUnsigned (void)
{
  ASSERT (bf.full % bf.a == 0);
  ASSERT (bf.full / bf.a == BIG / 5);
  SAME (bf.full % bf.a, ufull % ia);
  SAME (bf.full / bf.a, ufull / ia);
  SAME (bf.full | bf.a, ufull | ia);
  SAME (bf.full ^ bf.a, ufull ^ ia);
  SAME (bf.full & bf.a, ufull & ia);
  SAME (bf.full * bf.a, ufull * ia);
  SAME (bf.full + bf.a, ufull + ia);
  SAME (bf.full - bf.a, ufull - ia);
  SAME (c1 ? bf.full : bf.a, c1 ? ufull : ia);
  SAME (c0 ? bf.full : bf.a, c0 ? ufull : ia);
  SAME (bf.a % bf.full, ia % ufull);
  SAME (bf.a / bf.full, ia / ufull);
  SAME (bf.a | bf.full, ia | ufull);
  SAME (bf.a ^ bf.full, ia ^ ufull);
  SAME (bf.a & bf.full, ia & ufull);
  SAME (bf.a * bf.full, ia * ufull);
  SAME (bf.a + bf.full, ia + ufull);
  SAME (bf.a - bf.full, ia - ufull);
  SAME (c0 ? bf.a : bf.full, c0 ? ia : ufull);
  SAME (c1 ? bf.a : bf.full, c1 ? ia : ufull);
  SAME (bf.full >> bf.a, ufull >> ia);
  SAME (bf.full << bf.a, ufull << ia);
  SAME (bf.full >> 1, ufull >> 1);
  ASSERT (bf.full > bf.a);
  ASSERT (bf.a < bf.full);
}

/* Test bf.full % bf.b in conditions (1 unsigned vs. 0 in signed 16-bit int). */
void
testCondition (void)
{
  unsigned char n = 0;
  unsigned int u;
  int i;

  ASSERT (bf.full % bf.b);
  if (bf.full % bf.b)
    n++;
  ASSERT (n == 1);
  ASSERT (!(bf.full % bf.b) == 0);
  ASSERT ((bf.full % bf.b) && c1);
  ASSERT (bf.full / bf.b > 0);

  i = bf.full % bf.b;
  ASSERT (i == 1);
  u = bf.full / bf.b;
  ASSERT (u == BIG / 3);
}

/* Test an unsigned int-width bit-field with a narrower signed bit-field. */
void
testNarrowSigned (void)
{
  SAME (bf.full % bf.s, ufull % is);
  SAME (bf.full / bf.s, ufull / is);
  SAME (bf.full | bf.s, ufull | is);
  SAME (bf.full ^ bf.s, ufull ^ is);
  SAME (bf.full & bf.s, ufull & is);
  SAME (bf.full * bf.s, ufull * is);
  SAME (bf.full + bf.s, ufull + is);
  SAME (bf.full - bf.s, ufull - is);
  SAME (c1 ? bf.full : bf.s, c1 ? ufull : is);
  SAME (c0 ? bf.full : bf.s, c0 ? ufull : is);
  SAME (bf.s % bf.full, is % ufull);
  SAME (bf.s / bf.full, is / ufull);
  SAME (bf.s | bf.full, is | ufull);
  SAME (bf.s ^ bf.full, is ^ ufull);
  SAME (bf.s & bf.full, is & ufull);
  SAME (bf.s * bf.full, is * ufull);
  SAME (bf.s + bf.full, is + ufull);
  SAME (bf.s - bf.full, is - ufull);
  SAME (c0 ? bf.s : bf.full, c0 ? is : ufull);
  SAME (c1 ? bf.s : bf.full, c1 ? is : ufull);
  SAME (bf.s >> bf.full2, is >> ufull2);
  ASSERT (bf.full < bf.s);
  ASSERT (bf.s > bf.full);
  ASSERT (!(bf.full > bf.s));
  ASSERT (!(bf.s < bf.full));
}

/* Test two int-width bit-fields, both unsigned and mixed signedness. */
void
testIntWidth (void)
{
  SAME (bf.full % bf.full2, ufull % ufull2);
  SAME (bf.full / bf.full2, ufull / ufull2);
  SAME (bf.full | bf.full2, ufull | ufull2);
  SAME (bf.full ^ bf.full2, ufull ^ ufull2);
  SAME (bf.full & bf.full2, ufull & ufull2);
  SAME (bf.full * bf.full2, ufull * ufull2);
  SAME (bf.full + bf.full2, ufull + ufull2);
  SAME (bf.full - bf.full2, ufull - ufull2);
  SAME (bf.full2 - bf.full, ufull2 - ufull);
  SAME (c1 ? bf.full : bf.full2, c1 ? ufull : ufull2);
  SAME (c0 ? bf.full2 : bf.full, c0 ? ufull2 : ufull);
  ASSERT (bf.full > bf.full2);

  SAME (bf.full % bf.sfull, ufull % isfull);
  SAME (bf.full / bf.sfull, ufull / isfull);
  SAME (bf.full | bf.sfull, ufull | isfull);
  SAME (bf.full ^ bf.sfull, ufull ^ isfull);
  SAME (bf.full & bf.sfull, ufull & isfull);
  SAME (bf.full * bf.sfull, ufull * isfull);
  SAME (bf.full + bf.sfull, ufull + isfull);
  SAME (bf.full - bf.sfull, ufull - isfull);
  SAME (c1 ? bf.full : bf.sfull, c1 ? ufull : isfull);
  SAME (c0 ? bf.full : bf.sfull, c0 ? ufull : isfull);
  SAME (bf.sfull % bf.full, isfull % ufull);
  SAME (bf.sfull / bf.full, isfull / ufull);
  SAME (bf.sfull | bf.full, isfull | ufull);
  SAME (bf.sfull ^ bf.full, isfull ^ ufull);
  SAME (bf.sfull & bf.full, isfull & ufull);
  SAME (bf.sfull * bf.full, isfull * ufull);
  SAME (bf.sfull + bf.full, isfull + ufull);
  SAME (bf.sfull - bf.full, isfull - ufull);
  SAME (c0 ? bf.sfull : bf.full, c0 ? isfull : ufull);
  SAME (c1 ? bf.sfull : bf.full, c1 ? isfull : ufull);
  SAME (bf.sfull >> bf.full2, isfull >> ufull2);
  ASSERT (bf.full < bf.sfull);
  ASSERT (bf.sfull > bf.full);
}

/* Test standalone bit-fields and unary '-', '~', and '+' operators. */
void
testUnary (void)
{
  SAME (bf.full, ufull);
  SAME (-bf.full, -ufull);
  SAME (~bf.full, ~ufull);
  SAME (+bf.full, +ufull);
  SAME (-bf.full2, -ufull2);
  SAME (~bf.full2, ~ufull2);
  SAME (-bf.sfull, -isfull);
  SAME (~bf.sfull, ~isfull);
  SAME (-bf.a, -ia);
  SAME (~bf.a, ~ia);
}

/* Test operations where all bit-field operands promote to signed int. */
void
testInt (void)
{
  SAME (bf.s % bf.a, is % ia);
  SAME (bf.s / bf.a, is / ia);
  SAME (bf.s | bf.a, is | ia);
  SAME (bf.s ^ bf.a, is ^ ia);
  SAME (bf.s * bf.a, is * ia);
  SAME (c1 ? bf.s : bf.a, c1 ? is : ia);
  SAME (bf.w15 % bf.s, iw15 % is);
  SAME (bf.w15 / bf.s, iw15 / is);
  SAME (bf.w15 | bf.s, iw15 | is);
  SAME (bf.w15 ^ bf.s, iw15 ^ is);
  SAME (bf.w15 & bf.s, iw15 & is);
  SAME (bf.w15 - bf.s, iw15 - is);
  SAME (c0 ? bf.w15 : bf.s, c0 ? iw15 : is);
  SAME (bf.s % bf.w15, is % iw15);
  SAME (bf.s / bf.w15, is / iw15);
  SAME (bf.s - bf.w15, is - iw15);
  SAME (bf.sfull % bf.a, isfull % ia);
  SAME (bf.sfull / bf.a, isfull / ia);
  SAME (bf.sfull | bf.a, isfull | ia);
  SAME (bf.sfull ^ bf.a, isfull ^ ia);
  SAME (bf.sfull * bf.a, isfull * ia);
  SAME (bf.sfull - bf.a, isfull - ia);
  SAME (c1 ? bf.sfull : bf.a, c1 ? isfull : ia);
  SAME (c0 ? bf.sfull : bf.a, c0 ? isfull : ia);
  SAME (bf.a % bf.sfull, ia % isfull);
  SAME (bf.a / bf.sfull, ia / isfull);
  SAME (bf.sfull % bf.s, isfull % is);
  SAME (bf.sfull / bf.s, isfull / is);
  SAME (bf.sfull >> 1, isfull >> 1);
  ASSERT (bf.sfull < bf.a);
  ASSERT (bf.a > bf.sfull);
  ASSERT (bf.sfull > bf.s);
}

/* Verify promoted expression types with _Generic under C11 and later. */
void
testTypes (void)
{
#if defined (__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
  ASSERT (_Generic (bf.full % bf.a, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.full / bf.a, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.full | bf.a, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.full ^ bf.a, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.full & bf.a, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.full * bf.a, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.full + bf.a, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.full - bf.a, unsigned int: 1, default: 0));
  ASSERT (_Generic (c1 ? bf.full : bf.a, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.a % bf.full, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.s | bf.full, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.full % bf.full2, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.full + bf.full2, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.sfull / bf.full, unsigned int: 1, default: 0));
  ASSERT (_Generic (-bf.full, unsigned int: 1, default: 0));
  ASSERT (_Generic (+bf.full, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.full << 1, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.full >> 1, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.full << bf.sfull, unsigned int: 1, default: 0));
  ASSERT (_Generic (bf.w15 % bf.a, int: 1, default: 0));
  ASSERT (_Generic (bf.w15 | bf.a, int: 1, default: 0));
  ASSERT (_Generic (bf.sfull % bf.a, int: 1, default: 0));
  ASSERT (_Generic (bf.sfull | bf.a, int: 1, default: 0));
  ASSERT (_Generic (c1 ? bf.sfull : bf.a, int: 1, default: 0));
  ASSERT (_Generic (-bf.sfull, int: 1, default: 0));
  ASSERT (_Generic (-bf.w15, int: 1, default: 0));
  ASSERT (_Generic (~bf.a, int: 1, default: 0));
  ASSERT (_Generic (bf.sfull << bf.full2, int: 1, default: 0));
  ASSERT (_Generic (bf.sfull >> bf.full2, int: 1, default: 0));
  ASSERT (_Generic (bf.w15 << bf.full2, int: 1, default: 0));
#endif
}
