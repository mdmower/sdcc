/** case-range-after-unsigned-case.c
    A case range that follows a case with an unsigned constant, in a switch
    statement on a signed condition. The values of the condition below the
    unsigned constant are not values of the range.
 */

#include <testfwk.h>

#ifdef __SDCC
_Pragma("save")
// case range expressions are a C2y feature
_Pragma("std_c2y")
#endif

// case range expressions were originally a GNU extension => test GNU-like host compilers, too
#if defined(__SDCC) || defined(__GNUC__)

static unsigned char
intRange (int x)
{
  switch (x)
    {
    case 0u:
      return 1;
    case 1 ... 5:
      return 2;
    default:
      return 0;
    }
}

static unsigned char
charRange (signed char x)
{
  switch (x)
    {
    case 0u:
      return 1;
    case 1 ... 5:
      return 2;
    default:
      return 0;
    }
}

/* A case with one value is between the unsigned constant and the range */
static unsigned char
longRange (long x)
{
  switch (x)
    {
    case 0ul:
      return 1;
    case 1:
      return 2;
    case 2 ... 100:
      return 3;
    default:
      return 0;
    }
}

#endif

void
testIntRange (void)
{
#if defined(__SDCC) || defined(__GNUC__)
  ASSERT (intRange (-32767 - 1) == 0);
  ASSERT (intRange (-7) == 0);
  ASSERT (intRange (-1) == 0);
  ASSERT (intRange (0) == 1);
  ASSERT (intRange (1) == 2);
  ASSERT (intRange (5) == 2);
  ASSERT (intRange (6) == 0);
#endif
}

void
testCharRange (void)
{
#if defined(__SDCC) || defined(__GNUC__)
  ASSERT (charRange (-128) == 0);
  ASSERT (charRange (-7) == 0);
  ASSERT (charRange (-1) == 0);
  ASSERT (charRange (0) == 1);
  ASSERT (charRange (1) == 2);
  ASSERT (charRange (5) == 2);
  ASSERT (charRange (6) == 0);
#endif
}

void
testLongRange (void)
{
#if defined(__SDCC) || defined(__GNUC__)
  ASSERT (longRange (-2147483647L - 1) == 0);
  ASSERT (longRange (-7) == 0);
  ASSERT (longRange (-1) == 0);
  ASSERT (longRange (0) == 1);
  ASSERT (longRange (1) == 2);
  ASSERT (longRange (2) == 3);
  ASSERT (longRange (100) == 3);
  ASSERT (longRange (101) == 0);
#endif
}

#ifdef __SDCC
_Pragma("restore")
#endif
