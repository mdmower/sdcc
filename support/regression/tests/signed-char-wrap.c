/* signed-char-wrap.c
   Results of type signed char that are above 127 before the conversion to
   the type, and negative after it. Generalized constant propagation has a
   range of 0 to 100 for each operand, and it must not take such a result as
   nonnegative.
 */

#include <testfwk.h>

#include <stdint.h>

static int8_t
add (uint8_t a)
{
  int8_t x = (int8_t)(a % 101u);
  int8_t y = (int8_t)(x + x);
  return (y >= 0) ? 1 : 0;
}

static int8_t
shift (uint8_t a)
{
  int8_t x = (int8_t)(a % 101u);
  int8_t y = (int8_t)(x << 1);
  return (y >= 0) ? 1 : 0;
}

static int8_t
multiply (uint8_t a)
{
  int8_t x = (int8_t)(a % 101u);
  int8_t y = (int8_t)(x * 2);
  return (y >= 0) ? 1 : 0;
}

static int8_t
subtract (uint8_t a)
{
  int8_t x = (int8_t)(a % 101u);
  int8_t y = (int8_t)(x - (-100));
  return (y >= 0) ? 1 : 0;
}

/* The operation has the type signed char when one operand has it. */
static int8_t
addMixed (uint8_t a, uint8_t b)
{
  uint8_t u = a % 101u;
  int8_t s = (int8_t)(b % 101u);
  int8_t y = (int8_t)(u + s);
  return (y >= 0) ? 1 : 0;
}

static int8_t
orMixed (uint8_t a, uint8_t b)
{
  int8_t s = (int8_t)(b % 101u);
  int8_t y = (int8_t)(a | s);
  return (y >= 0) ? 1 : 0;
}

static int8_t
xorMixed (uint8_t a, uint8_t b)
{
  int8_t s = (int8_t)(b % 101u);
  int8_t y = (int8_t)(a ^ s);
  return (y >= 0) ? 1 : 0;
}

/* The result is an operand of a conversion to a wider type, a
   multiplication with a wider result, a right shift, a division, and a
   remainder. */
static int8_t
widen (uint8_t a)
{
  int8_t x = (int8_t)(a % 101u);
  int8_t y = (int8_t)(x + x);
  int z = y;
  return (z + 1000 >= 1000) ? 1 : 0;
}

static int
multiplyWider (uint8_t a)
{
  int8_t x = (int8_t)(a % 101u);
  int8_t y = (int8_t)(x + x);
  return y * 3;
}

static int8_t
shiftRight (uint8_t a)
{
  int8_t x = (int8_t)(a % 101u);
  int8_t y = (int8_t)(x + x);
  int8_t z = y >> 1;
  return (z >= 0) ? 1 : 0;
}

static int8_t
divide (uint8_t a)
{
  int8_t x = (int8_t)(a % 101u);
  int8_t y = (int8_t)(x + x);
  return y / 2;
}

static int8_t
modulo (uint8_t a)
{
  int8_t x = (int8_t)(a % 101u);
  int8_t y = (int8_t)(x + x);
  return y % 3;
}

/* The second comparison follows a branch on the result. */
static int8_t
branch (uint8_t a)
{
  int8_t x = (int8_t)(a % 101u);
  int8_t y = (int8_t)(x + x);
  if (y > 50)
    return 2;
  return (y >= 0) ? 1 : 0;
}

/* The result of the addition is converted to unsigned char and stays 200. */
static uint8_t
addUnsigned (uint8_t a)
{
  int8_t x = (int8_t)(a % 101u);
  uint8_t y = (uint8_t)(x + x);
  return (y >= 128) ? 1 : 0;
}

void
testCompare (void)
{
  ASSERT (add (10) == 1);
  ASSERT (add (100) == 0);
  ASSERT (shift (10) == 1);
  ASSERT (shift (100) == 0);
  ASSERT (multiply (10) == 1);
  ASSERT (multiply (100) == 0);
  ASSERT (subtract (10) == 1);
  ASSERT (subtract (100) == 0);
}

void
testMixed (void)
{
  ASSERT (addMixed (10, 10) == 1);
  ASSERT (addMixed (100, 100) == 0);
  ASSERT (orMixed (0x01, 10) == 1);
  ASSERT (orMixed (0x80, 10) == 0);
  ASSERT (xorMixed (0x01, 10) == 1);
  ASSERT (xorMixed (0x80, 10) == 0);
}

void
testOperand (void)
{
  ASSERT (widen (10) == 1);
  ASSERT (widen (100) == 0);
  ASSERT (multiplyWider (10) == 60);
  ASSERT (multiplyWider (100) == -168);
  ASSERT (shiftRight (10) == 1);
  ASSERT (shiftRight (100) == 0);
  ASSERT (divide (10) == 10);
  ASSERT (divide (100) == -28);
  ASSERT (modulo (10) == 2);
  ASSERT (modulo (100) == -2);
}

void
testBranch (void)
{
  ASSERT (branch (10) == 1);
  ASSERT (branch (30) == 2);
  ASSERT (branch (100) == 0);
}

void
testUnsigned (void)
{
  ASSERT (addUnsigned (10) == 0);
  ASSERT (addUnsigned (100) == 1);
}
