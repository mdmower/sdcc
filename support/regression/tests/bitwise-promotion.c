/* bitwise-promotion.c
   The integer promotions of the operands of the bitwise operators &, |,
   and ^. SDCC gives the type signed char or unsigned char to a constant
   from -128 to 255 that an operator or a cast computes. The result of
   two such constants, and of such a constant and an 8-bit object, is the
   result for the operands as int.
 */

#include <testfwk.h>

int gAnd = -1 & (30 * 8);
const int gXor = (30 * 8) ^ -1;
long gLong = -1 & (30 * 8);

enum
{
  E_AND = -1 & (30 * 8),
  E_XOR = -1 ^ (30 * 8)
};

unsigned char arr[(-1 & (30 * 8)) == 240 ? 3 : 5];

int vm1 = -1;
int v240 = 240;

void
testAnd (void)
{
  int i;

  /* a negative constant and a constant from 128 to 255 */
  i = -1 & (30 * 8);
  ASSERT (i == 240);
  i = (30 * 8) & -1;
  ASSERT (i == 240);
  ASSERT ((-1 & (15 << 4)) == 240);
  ASSERT ((-1 & (255 - 15)) == 240);
  ASSERT ((-1 & (16 * 8)) == 128);
  ASSERT ((-127 & (51 * 5)) == 129);
  ASSERT (((100 + 100) & (-(1 + 0))) == 200);
  ASSERT ((-1 & (unsigned char)240) == 240);
  ASSERT (((signed char)-1 & (unsigned char)240) == 240);
  ASSERT (((signed char)-1 & (unsigned char)(30 * 8)) == 240);

  /* the result is not negative */
  ASSERT ((-1 & (30 * 8)) > 0);
  ASSERT (((-1 & (30 * 8)) >> 4) == 15);
  ASSERT (((-1 & (30 * 8)) + 1000) == 1240);

  /* constants that have the type int */
  ASSERT ((-1 & 240) == 240);
  ASSERT ((-129 & (30 * 8)) == 112);
  ASSERT ((-1 & (30 * 9)) == 270);
}

void
testXor (void)
{
  int i;

  i = -1 ^ (30 * 8);
  ASSERT (i == -241);
  ASSERT ((-128 ^ (16 * 8)) == -256);
  ASSERT (((1 - 2) ^ (100 + 100)) == -201);
  ASSERT (((30 * 8) ^ -1) < 0);

  /* a signed char constant that is not negative */
  ASSERT (((signed char)5 ^ (unsigned char)240) == 245);
  ASSERT (((signed char)127 ^ (unsigned char)200) == 183);
  ASSERT (((unsigned char)240 ^ (signed char)5) > -1);
  ASSERT (((signed char)5 ^ (unsigned char)240) > -1);

  ASSERT ((-1 ^ -16) == 15);
  ASSERT (((100 + 100) ^ (100 + 28)) == 72);
  ASSERT ((-256 ^ (30 * 8)) == -16);
}

void
testOr (void)
{
  int i;

  i = (signed char)5 | (unsigned char)240;
  ASSERT (i == 245);
  ASSERT (((signed char)5 | (30 * 8)) == 245);
  ASSERT (((30 * 8) | (signed char)5) == 245);
  ASSERT (((unsigned char)240 | (signed char)5) > -1);
  ASSERT (((signed char)5 | (unsigned char)240) > -1);

  /* 0 and 1 from an operator */
  ASSERT (((unsigned char)0x80 | (2 - 1)) == 129);
  ASSERT (((2 - 1) | (100 + 100)) == 201);
  ASSERT (((2 - 1) | (100 + 100)) > -1);
  ASSERT (((1 << 0) | (1 << 7)) == 129);

  ASSERT ((-1 | (30 * 8)) == -1);
  ASSERT ((-16 | (100 + 100)) == -8);
  ASSERT (((unsigned char)0x80 | ~(1 << 7)) == -1);
}

void
testContext (void)
{
  int i;
  long l;

  /* initializers of objects at file scope */
  ASSERT (gAnd == 240);
  ASSERT (gXor == -241);
  ASSERT (gLong == 240);

  ASSERT (E_AND == 240);
  ASSERT (E_XOR == -241);
  ASSERT (sizeof (arr) == 3);

  l = -1 & (30 * 8);
  ASSERT (l == 240);
  l = -1 ^ (30 * 8);
  ASSERT (l == -241);

  switch (v240)
    {
    case -1 & (30 * 8):
      i = 1;
      break;
    default:
      i = 2;
      break;
    }
  ASSERT (i == 1);

  /* two constants with an object as the third operand */
  ASSERT ((vm1 & (-1 & (30 * 8))) == 240);
  ASSERT ((vm1 & -1 & (30 * 8)) == 240);
  ASSERT ((v240 ^ -1 ^ (30 * 8)) == -1);
  ASSERT ((v240 ^ (-1 & (30 * 8))) == 0);

  /* the type is int without a constant of char size in the result */
  ASSERT (sizeof ((signed char)-1 & (unsigned char)240) == sizeof (int));
  ASSERT (sizeof ((unsigned char)1 | (unsigned char)2) == sizeof (int));
  ASSERT (sizeof ((signed char)1 ^ (signed char)2) == sizeof (int));
}

volatile signed char sm1 = -1;
volatile signed char s5 = 5;
volatile unsigned char u240 = 240;

static int
retAnd (void)
{
  return sm1 & (30 * 8);
}

static int
retXor (void)
{
  return u240 ^ -1;
}

static int
pass (int a)
{
  return a;
}

/* A signed char object and an unsigned char constant above 127 */
void
testSignedObject (void)
{
  long l;
  unsigned char d;

  ASSERT ((sm1 & (30 * 8)) == 240);
  ASSERT ((sm1 & (unsigned char)240) == 240);
  ASSERT ((sm1 & (1 << 7)) == 128);
  ASSERT ((sm1 & (30 * 8)) > 0);
  ASSERT (((sm1 & (30 * 8)) >> 4) == 15);
  ASSERT (retAnd () == 240);
  ASSERT (pass (sm1 & (30 * 8)) == 240);
  l = sm1 & (30 * 8);
  ASSERT (l == 240);

  ASSERT ((sm1 ^ 240) == -241);
  ASSERT ((sm1 ^ (30 * 8)) == -241);
  ASSERT ((s5 ^ 0x80) > 0);

  ASSERT ((s5 | 240) == 245);
  ASSERT ((s5 | (30 * 8)) == 245);
  ASSERT ((s5 | (unsigned char)240) == 245);
  ASSERT ((sm1 | 240) == -1);
  ASSERT ((s5 | 0x40 | 0x80) == 197);

  /* the result in 8 bits */
  d = sm1 & (30 * 8);
  ASSERT (d == 240);
  d = s5 | 240;
  ASSERT (d == 245);
  d = sm1 ^ 240;
  ASSERT (d == 15);

  /* constants that have the same value in both char types */
  ASSERT ((sm1 & (10 * 10)) == 100);
  ASSERT ((s5 | 0x40) == 69);
  ASSERT ((sm1 ^ 15) == -16);
  ASSERT ((sm1 | -16) == -1);
}

/* An unsigned char object and a negative signed char constant */
void
testUnsignedObject (void)
{
  long l;
  unsigned char d;

  ASSERT ((u240 ^ -1) == -241);
  ASSERT ((u240 ^ (1 - 2)) == -241);
  ASSERT ((u240 ^ (signed char)-1) == -241);
  ASSERT ((u240 ^ -1) < 0);
  ASSERT (((u240 ^ -1) + 1) == -240);
  ASSERT (retXor () == -241);
  l = u240 ^ -1;
  ASSERT (l == -241);

  ASSERT ((u240 | -16) == -16);
  ASSERT ((u240 | (signed char)-128) == -16);
  ASSERT (pass (u240 | -16) == -16);

  ASSERT ((u240 & -16) == 240);
  ASSERT ((u240 & (signed char)-128) == 128);

  /* the result in 8 bits */
  d = u240 ^ -1;
  ASSERT (d == 15);
  d = u240 | -16;
  ASSERT (d == 240);

  /* constants that have the same value in both char types */
  ASSERT ((u240 | (signed char)5) == 245);
  ASSERT ((u240 ^ (signed char)0x7f) == 143);
  ASSERT ((u240 ^ 255) == 15);
  ASSERT ((u240 | 15) == 255);
}

volatile _Bool b1 = 1;

/* A bool object and an unsigned char constant above 127 */
void
testBoolObject (void)
{
  ASSERT ((b1 | (30 * 8)) == 241);
  ASSERT ((b1 | (unsigned char)240) == 241);
  ASSERT ((b1 ^ (30 * 8)) == 241);
  ASSERT ((b1 | -16) == -15);
  ASSERT ((b1 ^ -1) == -2);
}
