/* bug-4150-headers.c
   Declarations in for-loop headers and C2y if/switch headers must enter the
   symbol table before the header expressions are parsed. Both typeof and &*
   resolve their operands during parsing, and the lexer checks the symbol
   table to distinguish typedef names from ordinary identifiers. If the
   declared symbol is missing at that point, references to it either fail as
   undefined or bind to an outer declaration of the same name.
 */

#include <testfwk.h>

#ifdef __SDCC
#pragma std_c2y
#elif !defined (__STDC_VERSION__) || __STDC_VERSION__ < 202311L
#define SKIP_C23
#endif

static unsigned char buf[3];

/* Variables declared in the test headers shadow these file-scope names. */
static unsigned char *p = buf + 2;
static long i;
typedef int T;

static inline unsigned char *
next (unsigned char *q)
{
  return q + 1;
}

/* The n < 10 guard keeps the loops finite if a miscompiled condition or
   iteration expression reads the wrong variable. */

void
testCall (void)
{
  unsigned char n = 0;

  for (unsigned char *r = buf; r != buf + 3 && n < 10; r = next (&*r))
    n++;
  ASSERT (n == 3);
}

void
testIteration (void)
{
  unsigned char n = 0;

  for (unsigned char *p = buf; p != buf + 3 && n < 10; p = &*p + 1)
    n++;
  ASSERT (n == 3);
  ASSERT (p == buf + 2);
}

void
testCondition (void)
{
  unsigned char n = 0;

  for (unsigned char *p = buf; &*p != buf + 3 && n < 10; p++)
    n++;
  ASSERT (n == 3);
  ASSERT (p == buf + 2);
}

void
testTypeof (void)
{
#ifndef SKIP_C23
  unsigned char n = 0;

  for (unsigned char i = 0; i < sizeof (typeof (i)) && n < 10; i += (typeof (i))1)
    n++;
  ASSERT (n == 1);
  ASSERT (sizeof (i) == sizeof (long));
#endif
}

void
testTypedefName (void)
{
  unsigned char n = 0;

  /* T shadows the typedef, so (T) must parse as an expression, not a cast. */
  for (unsigned char T = 0; (T) < 3 && n < 10; T++)
    n++;
  ASSERT (n == 3);
  ASSERT (sizeof (T) == sizeof (int));
}

void
testSelection (void)
{
#ifdef __SDCC
  unsigned char n = 0;

  if (unsigned char *p = buf; &*p == buf)
    n++;
  switch (unsigned char *p = buf; &*p == buf)
    {
    case 1:
      n++;
    }
  ASSERT (n == 2);
  ASSERT (p == buf + 2);
#endif
}
