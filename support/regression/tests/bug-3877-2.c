/* bug-3877-2.c
   The code of an inline function and the functions that it is inlined into
   use one object for each static object of the function. The static objects
   of an inline definition that does not get code have space when a function
   inlines it.
 */

#include <testfwk.h>

unsigned char n = 100; /* another object than n in next() */

static inline unsigned char
next (void)
{
  static unsigned char n = 5;

  return n++;
}

static unsigned char
next1 (void)
{
  return next ();
}

static unsigned char
next2 (void)
{
  unsigned char n = 40; /* another object than n in next() */

  return n + next ();
}

unsigned char (*volatile nextp) (void) = next;

void
testCounter (void)
{
  ASSERT (next1 () == 5);
  ASSERT (next2 () == 46);
  ASSERT (nextp () == 7);
  ASSERT (next1 () == 8);
  ASSERT (n == 100);
}

static inline unsigned char
state (unsigned char set, unsigned char v)
{
  static unsigned char s = 1;

  if (set)
    s = v;
  return s;
}

/* Two copies of state() in one function. The first one reads what the
   second one wrote in the iteration before. */
void
testTwoCopies (void)
{
  unsigned char k, sum = 0;

  for (k = 0; k < 3; k++)
    {
      sum += state (0, 0);
      state (1, k + 5);
    }
  ASSERT (sum == 12);
  ASSERT (state (0, 0) == 7);
}

static inline int *
object (void)
{
  static int o;

  return &o;
}

static int *
object1 (void)
{
  return object ();
}

static int *
object2 (void)
{
  return object ();
}

int *(*volatile objectp) (void) = object;

void
testAddress (void)
{
  ASSERT (object1 () == object2 ());
  ASSERT (object1 () == objectp ());
  *object1 () = 0x1234;
  ASSERT (*object2 () == 0x1234);
}

static inline const unsigned char *
table (void)
{
  static const unsigned char t[3] = {3, 1, 4};

  return t;
}

static const unsigned char *
table1 (void)
{
  return table ();
}

static const unsigned char *
table2 (void)
{
  return table ();
}

void
testConst (void)
{
  ASSERT (table1 () == table2 ());
  ASSERT (table2 ()[2] == 4);
}

struct pair
{
  unsigned char a, b;
};

static inline unsigned char
total (void)
{
  static struct pair p = {1, 2};

  p.a += p.b;
  return p.a;
}

static unsigned char
total1 (void)
{
  return total ();
}

static unsigned char
total2 (void)
{
  return total ();
}

void
testAggregate (void)
{
  ASSERT (total1 () == 3);
  ASSERT (total2 () == 5);
  ASSERT (total1 () == 7);
}

static inline unsigned char
inner (void)
{
  static unsigned char c;

  c += 2;
  return c;
}

static inline unsigned char
outer (void)
{
  static unsigned char calls;

  calls++;
  return inner () + calls;
}

static unsigned char
outer1 (void)
{
  return outer ();
}

static unsigned char
outer2 (void)
{
  return outer ();
}

void
testNested (void)
{
  ASSERT (outer1 () == 3);
  ASSERT (inner () == 4);
  ASSERT (outer2 () == 8);
  ASSERT (outer () == 11);
}

#ifdef __SDCC
/* An inline definition. SDCC does not emit code for it, and inlines each call. */
inline unsigned char
plain (void)
{
  static unsigned char p = 9;

  return p++;
}

static unsigned char
plain1 (void)
{
  return plain ();
}

static unsigned char
plain2 (void)
{
  return plain ();
}
#endif

void
testInlineDefinition (void)
{
#ifdef __SDCC
  ASSERT (plain1 () == 9);
  ASSERT (plain2 () == 10);
  ASSERT (plain1 () == 11);
#endif
}

#ifdef __SDCC
/* The address of the static object of an inline definition. cell2() is a second
   inline definition after the function that gets code, and no function calls
   it. */
inline int *
cell (void)
{
  static int c;

  return &c;
}

static int *
cell1 (void)
{
  return cell ();
}

inline int *
cell2 (void)
{
  return cell ();
}

/* A static object that only the initializer of another static object names */
inline unsigned char
bump (void)
{
  static unsigned char b;
  static unsigned char *const pb = &b;

  return ++*pb;
}

static unsigned char
bump1 (void)
{
  return bump ();
}

static unsigned char
bump2 (void)
{
  return bump ();
}
#endif

void
testInlineDefinitionAddress (void)
{
#ifdef __SDCC
  *cell1 () = 0x4321;
  ASSERT (*cell1 () == 0x4321);
  ASSERT (bump1 () == 1);
  ASSERT (bump2 () == 2);
#endif
}
