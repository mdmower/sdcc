/* bug-3357.c
   Check cross-module linkage for a function that is redeclared after
   its definition and not called in the defining translation unit.
   The definition and trailing declaration of bug_3357 are in
   fwk/lib/extern1.c.
 */

#include <testfwk.h>

int bug_3357 (int c);

void
testBug (void)
{
  ASSERT (bug_3357 (41) == 42);
}
