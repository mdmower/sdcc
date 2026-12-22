/* typeof-typedef-name.c
   The identifier after a typeof or typeof_unqual specifier is the name that
   the declaration declares, also when a typedef of that name is visible.
   C11 allows a typedef that repeats an earlier typedef when it denotes the
   same type, and an object, a parameter, or a member can have the name of a
   typedef of an enclosing scope.
 */

#include <testfwk.h>

#ifdef __SDCC
#pragma std_c23
#elif !defined (__STDC_VERSION__) || __STDC_VERSION__ < 202311L
#define SKIP_C23
#endif

#ifndef SKIP_C23

typedef int T;
typedef typeof (int) T;
typedef typeof (0) T;
typedef typeof_unqual (0) T;
typedef typeof (T) T;

typedef unsigned char *P;
typedef typeof (unsigned char *) P;

typedef unsigned char A[3];
typedef typeof (unsigned char [3]) A;

typedef const int C;
typedef const typeof (int) C;
typedef typeof (const int) C;

typedef int F (void);
typedef typeof (int (void)) F;
typedef typeof_unqual (int (void)) F;

/* Members with the names of typedefs, followed by members of those types. */
struct s
{
  typeof (unsigned char) T;
  typeof_unqual (unsigned char) P;
  T x;
  P y;
};

F seven;

T gt = 1000;
A ga = {1, 2, 3};
P gp = ga;
C gc = 9;
F *gf = seven;
struct s gs;

int
seven (void)
{
  return 7;
}

/* Parameters with the names of typedefs, followed by a parameter whose type
   is a typedef name. */
static int
parameter (typeof (ga[0]) T, typeof (int) P, C x)
{
  return T + P + x;
}

#endif

void
testTypedef (void)
{
#ifndef SKIP_C23
  ASSERT (sizeof (T) == sizeof (int));
  ASSERT (sizeof (A) == 3);
  ASSERT (sizeof (P) == sizeof (unsigned char *));
  ASSERT (gt == 1000);
  ASSERT (gp[2] == 3);
  ASSERT (gc == 9);
  ASSERT (gf () == 7);
#endif
}

void
testHide (void)
{
#ifndef SKIP_C23
  typeof (ga[0]) T = 5, A = sizeof (T);
  typeof_unqual (gc) C = 2;
  typeof (seven ()) F = T + A + C;

  C++;
  ASSERT (sizeof (T) == 1);
  ASSERT (A == 1);
  ASSERT (C == 3);
  ASSERT (F == 8);
  ASSERT (parameter (1, 300, 20) == 321);
#endif
}

void
testMember (void)
{
#ifndef SKIP_C23
  gs.T = 1;
  gs.P = 2;
  gs.x = 300;
  gs.y = ga + 1;
  ASSERT (sizeof (gs.T) == 1);
  ASSERT (sizeof (gs.P) == 1);
  ASSERT (gs.T + gs.P + gs.x + *gs.y == 305);
#endif
}
