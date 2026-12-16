/* function-type-name.c
   A function type name such as char *(char *) or int (*(int))() gives the
   type of the function declarator that has an identifier at the same place.
   The type names here are operands of typeof and typeof_unqual and types of
   parameters without a name.
 */

#include <testfwk.h>

#ifdef __SDCC
#pragma std_c23
#elif !defined (__STDC_VERSION__) || __STDC_VERSION__ < 202311L
#define SKIP_C23
#endif

#ifndef SKIP_C23

typeof_unqual (int (int)) incr;
typeof_unqual (int (int)) *pincr = incr;
typeof_unqual (int (*)(int)) pincr2 = incr;

typeof (int (int)) decr;
typeof (int (int)) *pdecr = decr;

/* The parameters keep their order. */
typeof (long (char, long)) diff;
typeof_unqual (long (long, char)) rdiff;

/* The pointer belongs to the return type. */
typeof (char *(char *)) next;
typeof_unqual (char *(char *)) *pnext = next;

typeof (int (void)) seven;
typeof_unqual (int ()) eight;

int nine (...);
typeof (int (...)) *pnine = nine;
typeof_unqual (int (*)(...)) pnine2 = nine;

/* The empty parameter list belongs to the function that the return type
   points to. */
typeof (int (*(int))()) pick;

/* Parameters of function type do not need names. */
int apply (int (int), int);
char *applyNext (char *(char *), char *);

static char buf[3];

int
incr (int i)
{
  return i + 1;
}

int
decr (int i)
{
  return i - 1;
}

long
diff (char c, long l)
{
  return l - c;
}

long
rdiff (long l, char c)
{
  return c - l;
}

char *
next (char *p)
{
  return p + 1;
}

int
seven (void)
{
  return 7;
}

int
eight (void)
{
  return 8;
}

int
nine (...)
{
  return 9;
}

int
(*pick (int i)) (void)
{
  return i ? seven : eight;
}

int
apply (int f (int), int i)
{
  return f (i);
}

char *
applyNext (char *g (char *), char *p)
{
  return g (p);
}

#endif

void
testTypeofUnqual (void)
{
#ifndef SKIP_C23
  ASSERT (incr (10) == 11);
  ASSERT (pincr (20) == 21);
  ASSERT (pincr2 (30) == 31);
  ASSERT (rdiff (100000L, 3) == -99997L);
  buf[1] = 5;
  ASSERT (*pnext (buf) == 5);
  ASSERT (eight () == 8);
  ASSERT (pnine2 (1, 2L) == 9);
#endif
}

void
testTypeof (void)
{
#ifndef SKIP_C23
  typeof (int (int i)) *p = decr;

  ASSERT (decr (10) == 9);
  ASSERT (pdecr (20) == 19);
  ASSERT (p (30) == 29);
  ASSERT (diff (3, 100000L) == 99997L);
  buf[2] = 6;
  ASSERT (*next (buf + 1) == 6);
  ASSERT (seven () == 7);
  ASSERT (pnine (1, 2L) == 9);
  ASSERT (pick (1) () == 7);
  ASSERT (pick (0) () == 8);
#endif
}

void
testParameter (void)
{
#ifndef SKIP_C23
  ASSERT (apply (incr, 1) == 2);
  ASSERT (apply (decr, 1) == 0);
  buf[1] = 4;
  ASSERT (*applyNext (next, buf) == 4);
#endif
}
