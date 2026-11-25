/* bitwise-promotion.c
   Test integer promotions for &, |, and ^ when folding two constants of
   char size or smaller produced by operators or casts.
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

  /* Mask a negative char-sized constant with one from 128 to 255. */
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

  /* Verify that the folded result stays positive in further operations. */
  ASSERT ((-1 & (30 * 8)) > 0);
  ASSERT (((-1 & (30 * 8)) >> 4) == 15);
  ASSERT (((-1 & (30 * 8)) + 1000) == 1240);

  /* Check cases where one operand already has type int. */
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

  /* Combine a non-negative signed char with an unsigned char above 127. */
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

  /* Combine an unsigned char constant with a folded bool constant. */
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

  /* Check file-scope initializers. */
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

  /* Combine two char-sized constants with an int variable. */
  ASSERT ((vm1 & (-1 & (30 * 8))) == 240);
  ASSERT ((vm1 & -1 & (30 * 8)) == 240);
  ASSERT ((v240 ^ -1 ^ (30 * 8)) == -1);
  ASSERT ((v240 ^ (-1 & (30 * 8))) == 0);

  /* Check that sizeof sees the promoted int type without type reduction. */
  ASSERT (sizeof ((signed char)-1 & (unsigned char)240) == sizeof (int));
  ASSERT (sizeof ((unsigned char)1 | (unsigned char)2) == sizeof (int));
  ASSERT (sizeof ((signed char)1 ^ (signed char)2) == sizeof (int));
}
