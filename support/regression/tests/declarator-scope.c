/* declarator-scope.c
   The scope of an identifier includes the declarators that follow its own in
   the same declaration. The parser looks up identifiers before the
   declaration ends for the operand of &* and of typeof and for the
   initializers of compound literals and of constexpr objects, and the lexer
   looks them up to tell typedef names from other identifiers. The earlier
   declarators have to be in the symbol table by then. Otherwise the
   identifier is undefined there, or an object or a typedef name of an
   enclosing scope is used in its place.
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

/* The declarations in the tests hide these. */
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
    /* T is an object in the second initializer, and (T) does not start a cast. */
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
