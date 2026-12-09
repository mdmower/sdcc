/* unreachable-volatile.c
   Dead code elimination changed an unreachable operation that has a volatile
   operand to a read of that operand, and it kept the operation in the use
   set of the other operand. The next pass of generalized constant
   propagation then failed an assertion in the compiler.
 */

#include <testfwk.h>

/* port is in internal data memory on mcs51. For an object in external data
   memory the compiler reads the object to a temporary first, and the object
   is then not an operand of the addition or subtraction. */
__data volatile unsigned char port;
unsigned char result;
unsigned char flag;

/* (x & 3) > 5 is false for every x. The compiler finds that in generalized
   constant propagation, and the store to result is then unreachable. */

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
