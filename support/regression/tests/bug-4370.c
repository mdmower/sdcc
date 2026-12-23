/* A composite pointer to an array keeps the known bound. */

#include <testfwk.h>

static volatile int c;

void
testBug (void)
{
  int (*complete)[3] = 0;
  int (*incomplete)[] = 0;

  /* The conditional result has the known bound in either operand order. */
  ASSERT (sizeof *(c ? complete : incomplete) == sizeof (int[3]));
  ASSERT (sizeof *(c ? incomplete : complete) == sizeof (int[3]));
}
