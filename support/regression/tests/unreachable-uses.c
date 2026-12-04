/* unreachable-uses.c
   The optimizer removed unreachable intermediate code from a function and
   kept it in the use sets of its operands. The next pass of generalized
   constant propagation then failed an assertion in the compiler.
 */

#include <testfwk.h>

volatile unsigned char trace;
unsigned char calls;
unsigned char buffer[2];
unsigned char *bufferPtr;

unsigned char
readInput (void)
{
  return calls++;
}

/* count is 1 at the comparison that ends the loop, so the statements after
   the loop are unreachable. The compiler finds that after it replaced the
   switch statement by a jump, and it then removes their basic block. */
unsigned char
afterLoop (unsigned char x)
{
  unsigned char count;
  unsigned char next = x + 1;

  do
    {
      if (readInput () == next)
        return 1;
      count = 0;
      switch (count)
        {
        case 0:
          trace = 1;
          break;
        case 1:
          trace = 2;
          break;
        case 2:
          trace = 3;
          break;
        case 3:
          trace = 4;
          break;
        }
      count++;
    }
  while (count < 8);
  trace = next;
  return 0;
}

/* The cases 1 to 3 are unreachable. The compiler removes them when it
   replaces the switch statement by a jump. */
void
inSwitch (void)
{
  unsigned char *p = bufferPtr;
  unsigned char selector = 0;

  switch (selector)
    {
    case 0:
      trace = 1;
      break;
    case 1:
      *p = 2;
      break;
    case 2:
      trace = 3;
      break;
    case 3:
      trace = 4;
      break;
    }
  *p = 5;
}

void
testAfterLoop (void)
{
  calls = 0;
  trace = 0;
  ASSERT (afterLoop (2) == 1);
  ASSERT (calls == 4);
  ASSERT (trace == 1);
}

void
testInSwitch (void)
{
  buffer[0] = 9;
  buffer[1] = 9;
  bufferPtr = buffer + 1;
  trace = 0;
  inSwitch ();
  ASSERT (buffer[0] == 9);
  ASSERT (buffer[1] == 5);
  ASSERT (trace == 1);
}
