/** pointer-space-alias.c
    Tests aliasing when an object is read or written and then modified
    through a pointer to an enclosing memory space. On mcs51, __data lies
    within __idata and __pdata lies within __xdata.
 */

#include <testfwk.h>

/* These memory spaces belong to mcs51, so enable the test only for mcs51
   and the host. On stm8, four assertions fail in readMember, readElement,
   readSum, and readPagedSum due to an unrelated stm8 bug (in readMember,
   stm8 stores x through the pointer instead of 5). */
#if defined (__SDCC_mcs51) || defined (PORT_HOST)
#define TEST_SPACES
#endif

#ifdef TEST_SPACES
struct n
{
  unsigned char c;
  unsigned char m;
};

/* Objects in __data with an __idata pointer. */
__data struct n nst;
__data unsigned char arr[4];
__data unsigned char g, h, a;
unsigned char __idata *ip;

/* Objects in __pdata with an __xdata pointer. */
__pdata unsigned char pg, pa;
unsigned char __xdata *xp;

static void
readMember (void)
{
  unsigned char x = nst.m;

  *ip = 5;
  g = x;
  h = x;
}

static void
readMemberOnce (void)
{
  unsigned char x = nst.m;

  *ip = 5;
  h = x;
}

static unsigned char
readMemberSum (void)
{
  unsigned char x = nst.m;

  *ip = 5;
  return x + g;
}

static void
readElement (void)
{
  unsigned char x = arr[1];

  *ip = 5;
  g = x;
  h = x;
}

static void
readObject (void)
{
  unsigned char x = a;

  *ip = 5;
  g = x;
}

static unsigned char
storeObject (void)
{
  a = 3;
  *ip = 5;
  return a;
}

static unsigned char
readSum (void)
{
  unsigned char x = a + 1;

  *ip = 5;
  return x + (a + 1);
}

static void
readPaged (void)
{
  unsigned char x = pa;

  *xp = 5;
  pg = x;
}

static unsigned char
storePaged (void)
{
  pa = 3;
  *xp = 5;
  return pa;
}

static unsigned char
readPagedSum (void)
{
  unsigned char x = pa + 1;

  *xp = 5;
  return x + (pa + 1);
}

#endif

static void
testMember (void)
{
#ifdef TEST_SPACES
  ip = &nst.m;

  nst.m = 7;
  g = 0;
  h = 0;
  readMember ();
  ASSERT (g == 7);
  ASSERT (h == 7);
  ASSERT (nst.m == 5);

  nst.m = 7;
  h = 0;
  readMemberOnce ();
  ASSERT (h == 7);

  nst.m = 7;
  g = 1;
  ASSERT (readMemberSum () == 8);

  ip = &arr[1];
  arr[1] = 7;
  g = 0;
  h = 0;
  readElement ();
  ASSERT (g == 7);
  ASSERT (h == 7);
  ASSERT (arr[1] == 5);
#endif
}

static void
testObject (void)
{
#ifdef TEST_SPACES
  ip = &a;

  a = 7;
  g = 0;
  readObject ();
  ASSERT (g == 7);
  ASSERT (a == 5);

  ASSERT (storeObject () == 5);

  a = 7;
  ASSERT (readSum () == 14);
#endif
}

static void
testPaged (void)
{
#ifdef TEST_SPACES
  xp = (unsigned char __xdata *) &pa;

  pa = 7;
  pg = 0;
  readPaged ();
  ASSERT (pg == 7);
  ASSERT (pa == 5);

  ASSERT (storePaged () == 5);

  pa = 7;
  ASSERT (readPagedSum () == 14);
#endif
}
