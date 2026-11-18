/* bug-4253.c
   Test branching on a char return value while registers are live across
   the call. On mcs51 under --xstack, restoring saved registers from the
   external stack uses A and must not clobber a return value kept in A
   for the branch.
 */

#include <testfwk.h>

static unsigned char digits[4] = {0, 0, 5, 7};

static unsigned char
digitAt (unsigned char k)
{
  return digits[k];
}

/* Branch on a char return value with one register live across the call. */
static unsigned char
first (void)
{
  unsigned char i;

  for (i = 0; i < 3; i++)
    {
      unsigned char d = digitAt (i);
      if (d)
        break;
    }
  return i;
}

/* Test a negated char return value directly in the loop condition. */
static unsigned char
firstWhile (void)
{
  unsigned char i = 0;

  while (i < 3 && !digitAt (i))
    i++;
  return i;
}

/* Branch on a char return value with multiple registers live across the call. */
static unsigned int
sumOfIndexes (unsigned char from, unsigned char to)
{
  unsigned char i;
  unsigned int sum = 0x100;

  for (i = from; i < to; i++)
    if (digitAt (i))
      sum += i;
  return sum;
}

#pragma opt_code_size

/* Exercise the sdcc_xpop_regs restore path with multiple live registers. */
static unsigned int
sumOfIndexesSize (unsigned char from, unsigned char to)
{
  unsigned char i;
  unsigned int sum = 0x100;

  for (i = from; i < to; i++)
    if (digitAt (i))
      sum += i;
  return sum;
}

void
testBug (void)
{
  ASSERT (first () == 2);
  ASSERT (firstWhile () == 2);
  ASSERT (sumOfIndexes (0, 4) == 0x105);
  ASSERT (sumOfIndexes (1, 3) == 0x102);
  ASSERT (sumOfIndexesSize (0, 4) == 0x105);
  ASSERT (sumOfIndexesSize (1, 3) == 0x102);
}
