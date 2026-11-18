/* bug-4254.c
   Test branching on an int return value for zero while registers are
   live across the call. On mcs51, the zero test keeps the result in A
   and B, and --xstack register restores overwrite A (inline) or both A
   and B (via sdcc_xpop_regs under --opt-code-size).
 */

#include <testfwk.h>

static unsigned int table[3] = {0x0100, 0, 0x0001};
static unsigned int usedA, usedB;

static unsigned int
get (unsigned char k)
{
  return table[k];
}

static void
use (unsigned int a, unsigned int b)
{
  usedA = a;
  usedB = b;
}

/* Keep 16-bit parameter a live in two registers across the call to get(). */
static unsigned char
test (unsigned int a, unsigned int b, unsigned char k)
{
  if (!get (k))
    return 0;
  use (a, b);
  return 1;
}

#pragma opt_code_size

/* Exercise the sdcc_xpop_regs restore path, which clobbers both A and B. */
static unsigned char
testSize (unsigned int a, unsigned int b, unsigned char k)
{
  if (!get (k))
    return 0;
  use (a, b);
  return 1;
}

void
testBug (void)
{
  ASSERT (test (0x1234, 0x5678, 1) == 0);
  ASSERT (usedA == 0);
  ASSERT (test (0, 0x5678, 2) == 1);
  ASSERT (usedA == 0 && usedB == 0x5678);
  ASSERT (test (0x1234, 0, 0) == 1);
  ASSERT (usedA == 0x1234 && usedB == 0);

  usedA = 0;
  ASSERT (testSize (0x1234, 0x5678, 1) == 0);
  ASSERT (usedA == 0);
  ASSERT (testSize (0, 0x5678, 2) == 1);
  ASSERT (usedA == 0 && usedB == 0x5678);
  ASSERT (testSize (0x1234, 0, 0) == 1);
  ASSERT (usedA == 0x1234 && usedB == 0);
}
