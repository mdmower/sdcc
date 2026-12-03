/** pointer-compare-store.c
    Store and pass results of pointer comparisons while checking that
    the pointed-to objects stay intact. On mcs51, the object pointers
    are generic pointers, xg is in external data in every memory model,
    and the remaining globals are in external data in the large and
    huge models.
 */

#include <testfwk.h>

struct d
{
  unsigned char a, b;
};

struct d d[2] = {{0x55, 0x66}, {0x77, 0x88}};
const struct d cd = {0x99, 0xaa};
struct d *p = &d[0];
struct d *q = &d[1];
struct d *n;
const struct d *cp = &cd;

unsigned char g;
__xdata unsigned char xg;
_Bool b;
unsigned int w;
struct
{
  unsigned char x, r;
} s;
unsigned char gotC, got;

static void
take (unsigned char c, unsigned char v)
{
  gotC = c;
  got = v;
}

static void
first (unsigned char c)
{
  gotC = c;
}

static void
second (unsigned char c)
{
  got = c;
}

void (*fp) (unsigned char) = first;
void (*fq) (unsigned char) = second;
void (*fr) (unsigned char) = first;

/* Return non-zero if d[0] and d[1] still hold their initial values. */
static unsigned char
intact (void)
{
  return d[0].a == 0x55 && d[0].b == 0x66 && d[1].a == 0x77 && d[1].b == 0x88;
}

static void
reset (void)
{
  d[0].a = 0x55;
  d[0].b = 0x66;
  d[1].a = 0x77;
  d[1].b = 0x88;
  g = 2;
  xg = 2;
  b = 1;
  w = 0x202;
  s.x = 2;
  s.r = 2;
  gotC = 2;
  got = 2;
}

static void
testEqual (void)
{
  reset ();
  g = p == &d[0];
  ASSERT (intact ());
  ASSERT (g == 1);

  g = p == &d[1];
  ASSERT (intact ());
  ASSERT (g == 0);

  reset ();
  g = p == q;
  ASSERT (intact ());
  ASSERT (g == 0);

  g = q == &d[1];
  ASSERT (intact ());
  ASSERT (g == 1);

  reset ();
  g = p != q;
  ASSERT (intact ());
  ASSERT (g == 1);

  g = p != &d[0];
  ASSERT (intact ());
  ASSERT (g == 0);

  reset ();
  g = cp == &cd;
  ASSERT (g == 1);

  g = cp == p;
  ASSERT (intact ());
  ASSERT (g == 0);
}

static void
testNull (void)
{
  reset ();
  g = n == p;
  ASSERT (intact ());
  ASSERT (g == 0);

  g = n == 0;
  ASSERT (g == 1);

  reset ();
  g = p == 0;
  ASSERT (intact ());
  ASSERT (g == 0);
}

static void
testRelational (void)
{
  reset ();
  g = p < q;
  ASSERT (intact ());
  ASSERT (g == 1);

  g = q < p;
  ASSERT (intact ());
  ASSERT (g == 0);

  reset ();
  g = p > q;
  ASSERT (intact ());
  ASSERT (g == 0);

  g = q > p;
  ASSERT (intact ());
  ASSERT (g == 1);

  reset ();
  g = p <= q;
  ASSERT (intact ());
  ASSERT (g == 1);

  g = q <= p;
  ASSERT (intact ());
  ASSERT (g == 0);

  reset ();
  g = p >= q;
  ASSERT (intact ());
  ASSERT (g == 0);

  g = p >= &d[0];
  ASSERT (intact ());
  ASSERT (g == 1);

  reset ();
  g = p < &d[1];
  ASSERT (intact ());
  ASSERT (g == 1);

  g = p > &d[1];
  ASSERT (intact ());
  ASSERT (g == 0);
}

static void
testExternal (void)
{
  reset ();
  xg = p == &d[0];
  ASSERT (intact ());
  ASSERT (xg == 1);

  xg = p == q;
  ASSERT (intact ());
  ASSERT (xg == 0);

  reset ();
  xg = q > p;
  ASSERT (intact ());
  ASSERT (xg == 1);

  xg = q < p;
  ASSERT (intact ());
  ASSERT (xg == 0);

  reset ();
  xg = cp == &cd;
  ASSERT (xg == 1);

  xg = fp == fq;
  ASSERT (xg == 0);
}

static void
testArgument (void)
{
  reset ();
  take ('d', p == &d[0]);
  ASSERT (intact ());
  ASSERT (gotC == 'd');
  ASSERT (got == 1);

  take ('e', p == q);
  ASSERT (intact ());
  ASSERT (gotC == 'e');
  ASSERT (got == 0);

  reset ();
  take ('f', p < q);
  ASSERT (intact ());
  ASSERT (gotC == 'f');
  ASSERT (got == 1);

  take ('g', p > q);
  ASSERT (intact ());
  ASSERT (gotC == 'g');
  ASSERT (got == 0);
}

static void
testObjects (void)
{
  reset ();
  b = p == q;
  ASSERT (intact ());
  ASSERT (!b);

  b = p < q;
  ASSERT (intact ());
  ASSERT (b);

  reset ();
  w = p == &d[0];
  ASSERT (intact ());
  ASSERT (w == 1);

  w = p > q;
  ASSERT (intact ());
  ASSERT (w == 0);

  reset ();
  s.r = p == &d[0];
  ASSERT (intact ());
  ASSERT (s.r == 1);
  ASSERT (s.x == 2);

  s.r = q < p;
  ASSERT (intact ());
  ASSERT (s.r == 0);
  ASSERT (s.x == 2);
}

static void
testFunction (void)
{
  reset ();
  g = fp == first;
  ASSERT (intact ());
  ASSERT (g == 1);

  g = fp == second;
  ASSERT (intact ());
  ASSERT (g == 0);

  reset ();
  take ('h', fp != second);
  ASSERT (gotC == 'h');
  ASSERT (got == 1);

  take ('i', fp == second);
  ASSERT (intact ());
  ASSERT (gotC == 'i');
  ASSERT (got == 0);

  reset ();
  g = fp == fq;
  ASSERT (intact ());
  ASSERT (g == 0);

  g = fp != fq;
  ASSERT (intact ());
  ASSERT (g == 1);

  reset ();
  take ('j', fp == fr);
  ASSERT (intact ());
  ASSERT (gotC == 'j');
  ASSERT (got == 1);

  b = fp == fr;
  ASSERT (intact ());
  ASSERT (b);

  b = fp == fq;
  ASSERT (intact ());
  ASSERT (!b);
}
