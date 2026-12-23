/* enum-constant-scope.c
   Tests scoping of block-scope enumeration constants across sibling
   blocks, nested blocks, later functions, self-referencing object
   initializers, and constant expressions.
 */

#include <testfwk.h>

enum { EA = 1 };
static int eb = 11;

struct link
{
  struct link *next;
  int n;
};

static int
laterBlock (void)
{
  int r;

  { enum { EA = 2 }; r = EA; }
  { { r += 10 * EA; } }

  return r;
}

static int
nestedConstants (void)
{
  enum { EC = 1 };
  int r;

  { enum { EC = 2 }; r = EC; { r += 10 * EC; } }
  { { r += 100 * EC; } }

  return r + 1000 * EC;
}

static int
declaresConstants (void)
{
  enum { EA = 2, eb = 12 };

  return EA + eb;
}

/* Uses file-scope EA and eb after declaresConstants() declares both names. */
static int
laterFunction (void)
{
  int r;

  { r = EA; }
  { r += eb; }
  r++;
  int s = EA;

  return r + 100 * s;
}

/* Initializers refer to the declared object, not the visible enum constant. */
static int
ownInitializer (void)
{
  enum { node = 3, size = 9 };
  int r = node + size;

  {
    struct link node = { &node, 4 };
    unsigned char size = sizeof size;

    r += 10 * node.next->n + 100 * size;
  }

  return r;
}

static int
constantExpressions (int i)
{
  enum { LEN = 3, SEL = 2 };
  unsigned char a[LEN] = { [SEL] = 7 };
  static const unsigned char t[] = { LEN, SEL + 4 };

  switch (i)
    {
    case SEL:
      return a[SEL] + sizeof (a) * 10 + t[0] * 100 + t[1] * 1000;
    default:
      return (int) (enum { CAST = 5 }) 1 + CAST;
    }
}

void
testScope (void)
{
  ASSERT (laterBlock () == 12);
  ASSERT (nestedConstants () == 1122);
  ASSERT (declaresConstants () == 14);
  ASSERT (laterFunction () == 113);
  ASSERT (ownInitializer () == 152);
  ASSERT (constantExpressions (2) == 6337);
  ASSERT (constantExpressions (0) == 6);
}
