/* bug-4368-2.c
   Check that a conditional expression evaluates its first operand when the
   second and third operands are equal, or when they are constants with the
   same truth value in a condition, and that sizeof and _Generic see the
   conditional expression's type rather than the arm's type (so two _Bool
   arms do not have type _Bool).
 */

#include <testfwk.h>

static unsigned char calls;
static volatile unsigned char vc;
static int k = 3;
static unsigned char uc = 200;
static int arr[4] = {1, 2, 3, 4};
static int *p = arr;
static struct s { int m; } st = {5};

static int
cond (void)
{
  ++calls;
  return calls & 1;
}

void
testEvaluation (void)
{
  int r = 0;

  calls = 0;
  ASSERT ((cond () ? 42 : 42) == 42);
  ASSERT (calls == 1);
  ASSERT ((cond () ? k : k) == 3);
  ASSERT (calls == 2);
  ASSERT ((cond () ? uc : uc) == 200);
  ASSERT (calls == 3);
  ASSERT ((cond () ? p : p) == arr);
  ASSERT (calls == 4);
  ASSERT ((cond () ? st : st).m == 5);
  ASSERT (calls == 5);
  r = cond () ? k : k;
  ASSERT (r == 3);
  ASSERT (calls == 6);
  cond () ? r : r;
  ASSERT (calls == 7);
  (void) (cond () ? 1 : 1);
  ASSERT (calls == 8);

  ASSERT ((k++ ? 7 : 7) == 7);
  ASSERT (k == 4);
  ASSERT ((--k ? uc : uc) == 200);
  ASSERT (k == 3);

  /* Check volatile and side-effect-free first operands. */
  ASSERT ((vc ? k : k) == 3);
  ASSERT ((k > 2 ? uc : uc) == 200);
  ASSERT ((k ? 6 : 6) == 6);
}

void
testCondition (void)
{
  int r = 0;

  calls = 0;
  /* Check conditions with two constant arms of the same truth value. */
  if (cond () ? 7 : 9)
    r = 1;
  ASSERT (r == 1);
  ASSERT (calls == 1);
  if (cond () ? 0 : 0)
    r = 2;
  ASSERT (r == 1);
  ASSERT (calls == 2);
  while (cond () ? 0 : 0)
    r = 3;
  ASSERT (r == 1);
  ASSERT (calls == 3);
  ASSERT (!(cond () ? 0 : 0));
  ASSERT (calls == 4);
  ASSERT ((cond () ? 3 : 5) && calls == 5);
  r = (cond () ? 2 : 4) ? 10 : 20;
  ASSERT (r == 10);
  ASSERT (calls == 6);
  if (k++ ? 1 : 2)
    r = 4;
  ASSERT (r == 4);
  ASSERT (k == 4);
  k = 3;
}

void
testType (void)
{
  ASSERT (sizeof (vc ? k : k) == sizeof (int));
  ASSERT (sizeof (vc ? p : p) == sizeof (int *));
  ASSERT (sizeof (vc ? st : st) == sizeof (struct s));
  ASSERT (sizeof (k ? p : p) == sizeof (int *));
  ASSERT (sizeof (k ? st : st) == sizeof (struct s));
#if defined (__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
  {
    volatile _Bool b = 1;
    _Bool b2 = 1;

    ASSERT (_Generic ((vc ? k : k), int: 1, default: 0));
    ASSERT (_Generic ((vc ? p : p), int *: 1, default: 0));
    ASSERT (_Generic ((vc ? b : b), _Bool: 0, default: 1));
    ASSERT (_Generic ((k ? b2 : b2), _Bool: 0, default: 1));
  }
#endif
}
