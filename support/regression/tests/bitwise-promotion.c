/* bitwise-promotion.c
   The integer promotions of the operands of the bitwise operators &, |,
   and ^. SDCC gives the type signed char or unsigned char to a constant
   from -128 to 255 that an operator or a cast computes. The bitwise
   operators compute the result of two such constants in int.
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
