/* enum-constant-parameter.c
   An enumeration constant that the parameter list of a function definition
   declares has the scope of the function body. The outermost block of the
   body did not find it.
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
