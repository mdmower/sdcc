/* bitwise-bitfield.c
   Test integer promotions for &, |, ^, and the conditional operator when
   combining a bit-field of at most 8 bits with a char object or a
   char-typed constant.
 */

#include <testfwk.h>

#include <stdbool.h>

volatile struct
{
  unsigned f4 : 4;
  signed g4 : 4;
  unsigned f8 : 8;
  signed g8 : 8;
  unsigned f7 : 7;
  bool b : 1;
} bf = {5, -3, 200, -16, 100, 1};

volatile unsigned char u240 = 240;
volatile signed char sm16 = -16;
volatile signed char s5 = 5;
volatile unsigned char c0 = 0;
volatile unsigned char c1 = 1;

/* Test bit-fields with unsigned char constants above 127. */
void
testConstAbove127 (void)
{
  int i;

  i = bf.f4 | (30 * 8);
  ASSERT (i == 245);
  ASSERT ((bf.f4 ^ (30 * 8)) == 245);
  ASSERT ((bf.f4 | (unsigned char)240) == 245);
  ASSERT ((bf.f7 | (30 * 8)) == 244);
  ASSERT ((bf.f7 ^ (30 * 8)) == 148);
  ASSERT ((bf.f8 | (30 * 8)) == 248);
  ASSERT ((bf.f8 ^ (30 * 8)) == 56);
  ASSERT ((bf.f8 & (30 * 8)) == 192);

  i = bf.g4 & (30 * 8);
  ASSERT (i == 240);
  i = bf.g4 ^ (30 * 8);
  ASSERT (i == -243);
  ASSERT ((bf.g4 | (30 * 8)) == -3);
  ASSERT ((bf.g8 & (30 * 8)) == 240);
  ASSERT ((bf.g8 ^ (30 * 8)) == -256);
  ASSERT ((bf.g8 | (30 * 8)) == -16);

  /* Check with the constant as the left operand. */
  ASSERT (((30 * 8) | bf.f4) == 245);
  ASSERT (((30 * 8) ^ bf.g4) == -243);
  ASSERT (((30 * 8) & bf.g4) == 240);
}

/* Test bit-fields with negative signed char constants. */
void
testConstNegative (void)
{
  int i;

  i = bf.f8 | -16;
  ASSERT (i == -8);
  i = bf.f8 ^ -1;
  ASSERT (i == -201);
  ASSERT ((bf.f8 & -16) == 192);
  ASSERT ((bf.f8 ^ (signed char)-1) == -201);
  ASSERT ((bf.f7 ^ -1) == -101);
  ASSERT ((bf.f7 | -128) == -28);
  ASSERT ((bf.f4 | -16) == -11);
  ASSERT ((bf.f4 ^ -16) == -11);
  ASSERT ((bf.f4 & -16) == 0);

  ASSERT ((bf.g4 | -16) == -3);
  ASSERT ((bf.g4 ^ -16) == 13);
  ASSERT ((bf.g4 & -16) == -16);
  ASSERT ((bf.g8 ^ -1) == 15);

  /* Check with the constant as the left operand. */
  ASSERT ((-16 | bf.f8) == -8);
  ASSERT ((-1 ^ bf.f8) == -201);
}

/* Test bit-fields with constants in 0 to 127 and int constants. */
void
testConstOther (void)
{
  ASSERT ((bf.f4 | (10 * 10)) == 101);
  ASSERT ((bf.f8 | (10 * 10)) == 236);
  ASSERT ((bf.g4 | (10 * 10)) == -3);
  ASSERT ((bf.g4 ^ (10 * 10)) == -103);
  ASSERT ((bf.g4 & (10 * 10)) == 100);
  ASSERT ((bf.g8 ^ (10 * 10)) == -108);

  ASSERT ((bf.f4 | 0x80) == 133);
  ASSERT ((bf.g4 ^ 0xf0) == -243);
  ASSERT ((bf.g4 & 0xf0) == 240);
  ASSERT ((bf.f8 | -256) == -56);
  ASSERT ((bf.f8 ^ 0x1ff) == 311);
}

/* Test bit-fields with an unsigned char object. */
void
testUnsignedChar (void)
{
  int i;

  i = bf.f4 | u240;
  ASSERT (i == 245);
  ASSERT ((bf.f4 ^ u240) == 245);
  ASSERT ((u240 | bf.f4) == 245);
  ASSERT ((bf.f7 | u240) == 244);
  ASSERT ((u240 ^ bf.f7) == 148);
  ASSERT ((bf.f8 | u240) == 248);
  ASSERT ((bf.f8 ^ u240) == 56);

  i = bf.g4 | u240;
  ASSERT (i == -3);
  i = bf.g4 ^ u240;
  ASSERT (i == -243);
  ASSERT ((bf.g4 & u240) == 240);
  ASSERT ((u240 | bf.g4) == -3);
  ASSERT ((u240 ^ bf.g4) == -243);
  ASSERT ((u240 & bf.g4) == 240);
  ASSERT ((bf.g8 | u240) == -16);
  ASSERT ((bf.g8 ^ u240) == -256);
  ASSERT ((u240 ^ bf.g8) == -256);
  ASSERT ((bf.g8 & u240) == 240);
}

/* Test bit-fields with a signed char object. */
void
testSignedChar (void)
{
  int i;

  i = bf.f8 | sm16;
  ASSERT (i == -8);
  i = bf.f8 ^ sm16;
  ASSERT (i == -200);
  ASSERT ((bf.f8 & sm16) == 192);
  ASSERT ((sm16 | bf.f8) == -8);
  ASSERT ((sm16 ^ bf.f8) == -200);
  ASSERT ((sm16 & bf.f8) == 192);
  ASSERT ((bf.f7 | sm16) == -12);
  ASSERT ((bf.f7 ^ sm16) == -108);
  ASSERT ((sm16 ^ bf.f7) == -108);
  ASSERT ((bf.f4 | sm16) == -11);
  ASSERT ((bf.f4 ^ sm16) == -11);
  ASSERT ((sm16 | bf.f4) == -11);
  ASSERT ((sm16 ^ bf.f4) == -11);
  ASSERT ((bf.f4 & sm16) == 0);
  ASSERT ((bf.f8 | s5) == 205);

  ASSERT ((bf.g4 | sm16) == -3);
  ASSERT ((bf.g4 ^ sm16) == 13);
  ASSERT ((bf.g4 & sm16) == -16);
  ASSERT ((bf.g8 | s5) == -11);
  ASSERT ((bf.g8 ^ s5) == -11);
}

/* Test a bool bit-field with char constants and objects. */
void
testBool (void)
{
  ASSERT ((bf.b | (30 * 8)) == 241);
  ASSERT ((bf.b ^ (30 * 8)) == 241);
  ASSERT ((bf.b | -16) == -15);
  ASSERT ((bf.b ^ -1) == -2);
  ASSERT ((bf.b | u240) == 241);
  ASSERT ((u240 ^ bf.b) == 241);
  ASSERT ((bf.b | sm16) == -15);
  ASSERT ((sm16 ^ bf.b) == -15);
}

/* Test the conditional operator with a bit-field and a char. */
void
testConditional (void)
{
  int i;

  i = c1 ? bf.g4 : u240;
  ASSERT (i == -3);
  i = c0 ? bf.g4 : u240;
  ASSERT (i == 240);
  ASSERT ((c0 ? u240 : bf.g4) == -3);
  ASSERT ((c1 ? bf.f8 : sm16) == 200);
  ASSERT ((c0 ? bf.f8 : sm16) == -16);
  ASSERT ((c1 ? bf.f4 : sm16) == 5);
  ASSERT ((c0 ? bf.f4 : sm16) == -16);
  ASSERT ((c1 ? bf.f4 : u240) == 5);
  ASSERT ((c0 ? bf.f4 : u240) == 240);

  ASSERT ((c1 ? bf.g4 : (30 * 8)) == -3);
  ASSERT ((c0 ? bf.g4 : (30 * 8)) == 240);
  ASSERT ((c0 ? bf.f4 : (30 * 8)) == 240);
  ASSERT ((c1 ? bf.f8 : -16) == 200);
  ASSERT ((c0 ? bf.f8 : -16) == -16);
  ASSERT ((c0 ? bf.f4 : -16) == -16);
}

static int
retOr (void)
{
  return bf.f8 | -16;
}

static int
retXor (void)
{
  return bf.g4 ^ u240;
}

static int
pass (int a)
{
  return a;
}

/* Test bitwise and conditional results across expression contexts. */
void
testContext (void)
{
  long l;
  unsigned char d;

  ASSERT ((bf.f8 ^ -1) < 0);
  ASSERT ((bf.f4 | (30 * 8)) > 0);
  ASSERT ((bf.f4 | u240) > 0);
  ASSERT ((bf.f8 | sm16) < 0);
  ASSERT (((bf.g4 & (30 * 8)) >> 4) == 15);
  ASSERT (((bf.g4 ^ u240) + 1) == -242);
  ASSERT (retOr () == -8);
  ASSERT (retXor () == -243);
  ASSERT (pass (bf.f8 ^ sm16) == -200);
  l = bf.f8 | -16;
  ASSERT (l == -8);
  l = bf.g4 ^ (30 * 8);
  ASSERT (l == -243);

  /* Check results stored in an 8-bit unsigned char. */
  d = bf.f8 | -16;
  ASSERT (d == 248);
  d = bf.g4 ^ (30 * 8);
  ASSERT (d == 13);
  d = bf.g4 & u240;
  ASSERT (d == 240);
  d = c1 ? bf.g4 : u240;
  ASSERT (d == 253);
}
