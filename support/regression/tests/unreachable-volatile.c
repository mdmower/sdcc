/* unreachable-volatile.c
   Test unreachable operations with a volatile operand that dead code
   elimination converts to a volatile read. Clearing the non-volatile
   operand must also clear its use entry so later generalized constant
   propagation passes do not see a stale use.
 */

#include <testfwk.h>

/* Keep port in internal data memory on mcs51; external data objects are
   copied into a temporary first, so the volatile object is not an operand
   of the addition or subtraction. */
__data volatile unsigned char port;
unsigned char result;
unsigned char flag;

/* Generalized constant propagation proves (x & 3) > 5 is always false,
   making the guarded operation on port unreachable in volatileRight()
   and volatileLeft(). */

void
volatileRight (unsigned char x)
{
  unsigned char next = x + 1;

  if (next == 7)
    flag = 1;
  if ((x & 3) > 5)
    result = next + port;
}

void
volatileLeft (unsigned char x)
{
  unsigned char next = x + 1;

  if ((x & 3) > 5)
    result = port - next;
  if (next == 7)
    flag = 1;
}

void
testVolatileRight (void)
{
  port = 2;
  result = 0;
  flag = 0;
  volatileRight (5);
  ASSERT (flag == 0);
  volatileRight (6);
  ASSERT (flag == 1);
  ASSERT (result == 0);
}

void
testVolatileLeft (void)
{
  port = 2;
  result = 0;
  flag = 0;
  volatileLeft (5);
  ASSERT (flag == 0);
  volatileLeft (6);
  ASSERT (flag == 1);
  ASSERT (result == 0);
}
