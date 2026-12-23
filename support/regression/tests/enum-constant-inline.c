/* enum-constant-inline.c
   The body of an inline function found the enumeration constants of its
   blocks by their names in the function that called it. After a declaration
   at file scope the constants were undefined there. The second calling
   function has objects with the names of the constants.
 */

#include <testfwk.h>

static inline int
scale (int x)
{
  enum { K = 5 };
  int r = x * K;

  { enum { K = 2, L = 30 }; r += K + L; }

  return r + K * 100;
}

static inline int
parameterConstant (enum { M = 4 } x)
{
  { return M * 10 + x; }
}

unsigned char calls;

static int
plainCaller (int x)
{
  calls++;

  return scale (x) + parameterConstant (1);
}

static int
sameNames (void)
{
  int K = 1000;
  int L = 2000;
  int M = 4000;

  { return scale (2) + parameterConstant (2) + K + L + M; }
}

void
testInline (void)
{
  calls = 0;

  ASSERT (plainCaller (1) == 578);
  ASSERT (calls == 1);
  ASSERT (sameNames () == 7584);
}
