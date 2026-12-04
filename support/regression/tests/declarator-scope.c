/* declarator-scope.c
   Verify that each declarator in a declaration enters scope before later
   declarators in the same declaration are parsed. Covers &* and typeof
   operands, compound-literal and constexpr initializers, shadowing of outer
   objects, parameters, and typedef names, and declarations that mix
   functions with objects.
 */

#include <testfwk.h>

#ifdef __SDCC
#pragma std_c23
#elif !defined (__STDC_VERSION__) || __STDC_VERSION__ < 202311L
#define SKIP_C23
#endif

struct s
{
  int m;
};

static int a[4] = {10, 20, 30, 40};
static struct s st = {5};

/* Local declarations in the tests below shadow these outer names. */
static long v = 7;
typedef int T;

#ifndef SKIP_C23
static unsigned char fx = 1, fy = sizeof (typeof (fx)) + 1;
#endif

static int
hideObject (void)
{
  int *p = a + 3;

  {
    int *p = a, *q = &*p;

    return *q;
  }
}

static int
hideParameter (int *p)
{
  {
    int *p = a, *q = &*p;

    return *q;
  }
}

void
testHide (void)
{
  ASSERT (hideObject () == 10);
  ASSERT (hideParameter (a + 2) == 10);
}

void
testAddressOfDeref (void)
{
  int *p = a + 1, *q = &*p, **r = &q, i = *&*q, *t = &**r;
  struct s *sp = &st, *sq = &*sp;

  ASSERT (q == a + 1);
  ASSERT (i == 20);
  ASSERT (t == a + 1);
  ASSERT (sq->m == 5);
}

void
testAfterStatement (void)
{
  unsigned char n = 0;

  n++;
  int *w = a + 2, *q = &*w;
  ASSERT (*q == 30);

  for (int *w = a, *e = &*w + 2; w != e && n < 10; w++)
    n++;
  ASSERT (n == 3);
}

void
testStatic (void)
{
  static int b[2] = {1, 2}, *q = &*b;

  ASSERT (q[1] == 2);
}

void
testTypeof (void)
{
#ifndef SKIP_C23
  {
    unsigned char v = 1, n = sizeof (typeof (v));
    int *p = a, m = sizeof (typeof (*p));
    typeof (p) q = a + 3, r = &*q;

    ASSERT (n == 1);
    ASSERT (m == sizeof (int));
    ASSERT (*r == 40);
    ASSERT (fy == 2);
  }
#endif
  ASSERT (sizeof (v) == sizeof (long));
}

void
testTypedefName (void)
{
  {
    /* T names the local object in the second initializer, so (T) + 1 is addition rather than a cast. */
    unsigned char T = 2, n = (T) + 1;

    ASSERT (n == 3);
  }
  ASSERT (sizeof (T) == sizeof (int));
}

void
testCompoundLiteral (void)
{
  int n = 2, *p = (int []){n, n + 1};

  ASSERT (p[0] == 2);
  ASSERT (p[1] == 3);
}

void
testConstexpr (void)
{
#ifndef SKIP_C23
  constexpr int n = 4, m = n + 1;
  char b[m];

  ASSERT (sizeof (b) == 5);
#endif
}

static struct s *
getStruct (void)
{
  return &st;
}

static int
getInt (void)
{
  return 3;
}

void
testFunction (void)
{
  /* Later declarators call functions declared earlier in the same declaration
     within a brace initializer, an array length, and a scalar initializer. */
  struct s *getStruct (void), c[1] = {*getStruct ()}, d = {6};
  int *p = a + 1, *q = &*p, getInt (void), n[sizeof (getInt ())], k = getInt (), m = 4;

  ASSERT (c[0].m == 5);
  ASSERT (d.m == 6);
  ASSERT (*q == 20);
  ASSERT (sizeof (n) == sizeof (int) * sizeof (int));
  ASSERT (k == 3);
  ASSERT (m == 4);
}

static int
getTwo (void)
{
  return 2;
}

static int *
getPointer (void)
{
  return a + 2;
}

/* File-scope functions default to extern when no storage class is given. */
int fileFirst (void), fb[2] = {7, 8}, fileSecond (void), *fq = &*fb;

int
fileFirst (void)
{
  return fb[1];
}

int
fileSecond (void)
{
  return *fq;
}

void
testFunctionScope (void)
{
  /* Apply &* to an object declared between two functions, an array after a
     function, and a call to a function declared in the previous declarator. */
  int getInt (void), *p = a + 1, getTwo (void), *q = &*p, k = getInt () + getTwo ();
  struct s *getStruct (void), c[1] = {*getStruct ()}, *sq = &*c;
  int *getPointer (void), *r = &*getPointer ();

  ASSERT (*q == 20);
  ASSERT (k == 5);
  ASSERT (sq->m == 5);
  ASSERT (*r == 30);
  ASSERT (fileFirst () == 8);
  ASSERT (fileSecond () == 7);
}
