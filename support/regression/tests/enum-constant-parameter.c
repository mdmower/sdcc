/* enum-constant-parameter.c
   Verify that enumeration constants declared in a function definition's
   parameter list are visible throughout the body, including the outermost
   block, declarations around statements, and nested blocks with shadowing.
 */

#include <testfwk.h>

static int
outermostBlock (enum { PA = 3, PB = 40 } x)
{
  return PA + PB + x;
}

static int
afterStatement (enum { PC = 5 } x, int y)
{
  int r = PC * y;

  r += x;
  int s = PC;

  return r + s * 100;
}

static int
nestedBlocks (int y, enum { PD = 6 } x)
{
  int r = 0;

  {
    r = PD + x;
    { r += PD * 10; }
  }
  { enum { PD = 7 }; r += PD * 100; }

  return r + PD * 1000 + y;
}

void
testParameter (void)
{
  ASSERT (outermostBlock (200) == 243);
  ASSERT (afterStatement (1, 2) == 511);
  ASSERT (nestedBlocks (10000, 2) == 16768);
}
