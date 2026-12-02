/** pointer-access-order.c
    Verify that stores to objects potentially aliased by a pointer stay
    ordered after intervening pointer reads and writes.
 */

#include <testfwk.h>

/* Restrict to mcs51 and the host; the stm8 and z80 ports reorder these
   stores ahead of intervening pointer accesses. */
#if defined (__SDCC_mcs51) || defined (PORT_HOST)
#define TEST_ORDER
#endif

#ifdef TEST_ORDER
struct n
{
  unsigned char c;
  unsigned char m;
};

/* Objects in __data with __data and __idata pointers. */
__data struct n nst;
__data unsigned char g, a;
__data unsigned int gw, aw;
unsigned char __data *dp;
unsigned char __idata *ip;
unsigned int __data *dwp;

/* Objects in the default memory space with generic pointers. */
struct n fst;
unsigned char fg, fa;
unsigned long fl, fal;
unsigned char *gp;
unsigned long *glp;

/* Object in __xdata with __xdata and generic pointers stored in __data. */
__xdata unsigned char xg;
unsigned char __xdata * __data xp;
unsigned char * __data gnp;

/* Object in __pdata with a __pdata pointer. */
__pdata unsigned char pg;
unsigned char __pdata *pp;

static void
writeNear (void)
{
  unsigned char x = nst.m;

  *dp = 5;
  g = x;
}

static void
writeNearAdd (void)
{
  unsigned char x = a + 1;

  *dp = 5;
  g = x;
}

static unsigned char
readNear (void)
{
  unsigned char x = a + 1;
  unsigned char old = *dp;

  g = x;
  return old;
}

static void
writeNearWord (void)
{
  unsigned int x = aw + 1;

  *dwp = 5;
  gw = x;
}

static unsigned int
readNearWord (void)
{
  unsigned int x = aw + 1;
  unsigned int old = *dwp;

  gw = x;
  return old;
}

static void
writeNearIdata (void)
{
  unsigned char x = a + 1;

  *ip = 5;
  g = x;
}

static void
writeNearGeneric (void)
{
  unsigned char x = a + 1;

  *gp = 5;
  g = x;
}

static void
writeFar (void)
{
  unsigned char x = fst.m;

  *gp = 5;
  fg = x;
}

static void
writeFarAdd (void)
{
  unsigned char x = fa + 1;

  *gp = 5;
  fg = x;
}

static void
writeFarNear (void)
{
  unsigned char x = a + 1;

  *gp = 5;
  fg = x;
}

static void
writeFarParm (unsigned char v)
{
  unsigned char x = v + 1;

  *gp = 5;
  fg = x;
}

static unsigned char
readFarParm (unsigned char v)
{
  unsigned char x = v + 1;
  unsigned char old = *gp;

  fg = x;
  return old;
}

static void
writeFarLong (void)
{
  unsigned long x = fal + 1;

  *glp = 5;
  fl = x;
}

static void
writeXdata (unsigned char v)
{
  unsigned char x = v + 1;

  *xp = 5;
  xg = x;
}

static unsigned char
readXdata (unsigned char v)
{
  unsigned char x = v + 1;
  unsigned char old = *xp;

  xg = x;
  return old;
}

static void
writeXdataGeneric (unsigned char v)
{
  unsigned char x = v + 1;

  *gnp = 5;
  xg = x;
}

static void
writePdata (unsigned char v)
{
  unsigned char x = v + 1;

  *pp = 5;
  pg = x;
}

static unsigned char
readPdata (unsigned char v)
{
  unsigned char x = v + 1;
  unsigned char old = *pp;

  pg = x;
  return old;
}

static unsigned char
writeLocal (unsigned char v)
{
  unsigned char l;
  unsigned char x;

  gp = &l;
  x = v + 1;
  *gp = 5;
  l = x;
  return l;
}

static unsigned char
writeStaticLocal (unsigned char v)
{
  static unsigned char s;
  unsigned char x;

  gp = &s;
  x = v + 1;
  *gp = 5;
  s = x;
  return s;
}

static unsigned char
writeParm (unsigned char v, unsigned char q)
{
  unsigned char x;

  gp = &q;
  x = v + 1;
  *gp = 5;
  q = x;
  return q;
}

#endif

static void
testNear (void)
{
#ifdef TEST_ORDER
  nst.m = 7;
  a = 7;
  dp = &g;

  g = 0;
  writeNear ();
  ASSERT (g == 7);

  /* Point to the source object instead of the store target. */
  dp = &nst.m;
  g = 0;
  writeNear ();
  ASSERT (g == 7);
  ASSERT (nst.m == 5);
  dp = &g;

  g = 0;
  writeNearAdd ();
  ASSERT (g == 8);

  g = 3;
  ASSERT (readNear () == 3);
  ASSERT (g == 8);

  aw = 0x1234;
  dwp = &gw;
  gw = 0;
  writeNearWord ();
  ASSERT (gw == 0x1235);

  gw = 0x0303;
  ASSERT (readNearWord () == 0x0303);
  ASSERT (gw == 0x1235);
#endif
}

static void
testNearOtherPointers (void)
{
#ifdef TEST_ORDER
  a = 7;

  ip = (unsigned char __idata *) &g;
  g = 0;
  writeNearIdata ();
  ASSERT (g == 8);

  gp = &g;
  g = 0;
  writeNearGeneric ();
  ASSERT (g == 8);
#endif
}

static void
testFar (void)
{
#ifdef TEST_ORDER
  fst.m = 7;
  fa = 7;
  a = 7;
  gp = &fg;

  fg = 0;
  writeFar ();
  ASSERT (fg == 7);

  /* Point to the source object instead of the store target. */
  gp = &fst.m;
  fg = 0;
  writeFar ();
  ASSERT (fg == 7);
  ASSERT (fst.m == 5);
  gp = &fg;

  fg = 0;
  writeFarAdd ();
  ASSERT (fg == 8);

  fg = 0;
  writeFarNear ();
  ASSERT (fg == 8);

  fg = 0;
  writeFarParm (7);
  ASSERT (fg == 8);

  fg = 3;
  ASSERT (readFarParm (7) == 3);
  ASSERT (fg == 8);

  fal = 0x12345678;
  glp = &fl;
  fl = 0;
  writeFarLong ();
  ASSERT (fl == 0x12345679);
#endif
}

static void
testXdata (void)
{
#ifdef TEST_ORDER
  xp = &xg;
  xg = 0;
  writeXdata (7);
  ASSERT (xg == 8);

  xg = 3;
  ASSERT (readXdata (7) == 3);
  ASSERT (xg == 8);

  gnp = &xg;
  xg = 0;
  writeXdataGeneric (7);
  ASSERT (xg == 8);
#endif
}

static void
testPdata (void)
{
#ifdef TEST_ORDER
  pp = &pg;
  pg = 0;
  writePdata (7);
  ASSERT (pg == 8);

  pg = 3;
  ASSERT (readPdata (7) == 3);
  ASSERT (pg == 8);
#endif
}

static void
testLocal (void)
{
#ifdef TEST_ORDER
  ASSERT (writeLocal (7) == 8);
  ASSERT (writeStaticLocal (7) == 8);
  ASSERT (writeParm (7, 1) == 8);
#endif
}
