/* bug-1900.c
   A declaration with extern or without inline, after the definition of an
   inline function, requires an external definition of the function. The
   compiler did not generate one, and the linker reported an undefined symbol.
 */

#include <testfwk.h>

unsigned char called;

/* An extern inline declaration after the definition, as in the report */
inline void
lateExternInline (void)
{
  called++;
}

void (*pExternInline) (void) = lateExternInline;

void
callBefore (void)
{
  lateExternInline ();
}

extern inline void lateExternInline (void);

/* A declaration with extern and without inline */
inline int
lateExtern (int n)
{
  int sum = 0;
  int i;

  for (i = 1; i <= n; i++)
    {
      switch (i & 3)
        {
        case 0:
          sum += 2 * i;
          break;
        case 1:
          continue;
        default:
          sum += i;
        }
    }
  return sum;
}

extern int lateExtern (int n);
int (*pExtern) (int) = lateExtern;

/* A declaration without inline and without a storage class specifier */
inline unsigned char
latePlain (unsigned char step)
{
  static unsigned char total;
  unsigned char *p = &step;

  total += *p;
  if (total > 100)
    goto reset;
  return total;
reset:
  total = 0;
  return 0;
}

unsigned char latePlain (unsigned char step);
unsigned char (*pPlain) (unsigned char) = latePlain;

/* Parameters on the stack, a call of another inline function, and other
   parameter names in the declaration */
static inline int
twice (int v)
{
  if (v < 0)
    return 0;
  return 2 * v;
}

inline int
lateReentrant (int a, int b, int c) __reentrant
{
  int t = twice (a);

  if (t > b)
    return t - c;
  return b - c;
}

extern inline int lateReentrant (int x, int, int z) __reentrant;
int (*pReentrant) (int, int, int) __reentrant = lateReentrant;

/* Parameters that mcs51 does not pass on the stack. A call through a pointer
   requires a reentrant function there, so the test only takes the address. */
inline int
lateStatic (int first, int second)
{
  return first - second;
}

int lateStatic (int a, int b);
void (*pStatic) (void) = (void (*) (void)) lateStatic;

void
testBug (void)
{
  called = 0;
  pExternInline ();
  callBefore ();
  lateExternInline ();
  ASSERT (called == 3);

  ASSERT (pExtern (6) == 19);
  ASSERT (lateExtern (8) == 42);

  ASSERT (pPlain (3) == 3);
  ASSERT (pPlain (4) == 7);
  ASSERT (pPlain (100) == 0);
  ASSERT (pPlain (5) == 5);

  ASSERT (pReentrant (5, 3, 1) == 9);
  ASSERT (pReentrant (-5, 3, 1) == 2);
  ASSERT (lateReentrant (1, 7, 2) == 5);

  ASSERT (lateStatic (9, 4) == 5);
  ASSERT (pStatic == (void (*) (void)) lateStatic);
}
