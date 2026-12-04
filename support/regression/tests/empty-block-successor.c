/* empty-block-successor.c
   Test control flow when removing a conditional jump leaves an empty
   basic block directly before a block marked unreachable by dead code
   elimination.
 */

#include <testfwk.h>

volatile unsigned char trace;

/* Removing the dead store to y merges both branches of if (x) at r = 5,
   so the conditional jump is eliminated. */
unsigned char
afterDeadStore (unsigned char p, unsigned char x)
{
  unsigned char y;
  unsigned char r = 0;

  if (p)
    goto end;
  if (x)
    y = 1;
  r = 5;
end:
  return r;
}

unsigned char
inLoop (unsigned char p, unsigned char x)
{
  unsigned char y = 0;
  unsigned char r = 0;
  unsigned char i;

  for (i = 0; i < 4; i++)
    {
      if (p == i)
        continue;
      if (x)
        y = 1;
      r++;
    }
  return r;
}

/* With c known to be 0, the jump in if (c) is never taken and is removed. */
unsigned char
literalCondition (unsigned char p, unsigned char n)
{
  unsigned char c = 0;
  unsigned char y;
  unsigned char r = 0;

  if (p)
    goto end;
  if (c)
    goto end;
  y = 1;
  do
    r += 5;
  while (--n);
end:
  return r;
}

/* Because x is invariant in the while loop, the case comparisons move before
   the loop, leaving each conditional jump alone in its basic block. */
unsigned char
invariantSwitch (unsigned char x, unsigned char n)
{
  unsigned char y = 0;
  unsigned char r = 0;

  while (n--)
    {
      switch (x)
        {
        case 7:
          continue;
        case 100:
          y++;
          break;
        }
      trace = 95;
      r++;
    }
  for (y = 0; y < 3; y++)
    r += 16;
  return r;
}

void
testAfterDeadStore (void)
{
  ASSERT (afterDeadStore (0, 0) == 5);
  ASSERT (afterDeadStore (0, 1) == 5);
  ASSERT (afterDeadStore (1, 0) == 0);
  ASSERT (afterDeadStore (1, 1) == 0);
}

void
testInLoop (void)
{
  ASSERT (inLoop (0, 0) == 3);
  ASSERT (inLoop (2, 1) == 3);
  ASSERT (inLoop (9, 1) == 4);
}

void
testLiteralCondition (void)
{
  ASSERT (literalCondition (0, 3) == 15);
  ASSERT (literalCondition (1, 3) == 0);
}

void
testInvariantSwitch (void)
{
  trace = 0;
  ASSERT (invariantSwitch (7, 3) == 48);
  ASSERT (trace == 0);
  ASSERT (invariantSwitch (100, 3) == 51);
  ASSERT (trace == 95);
  ASSERT (invariantSwitch (5, 2) == 50);
}
