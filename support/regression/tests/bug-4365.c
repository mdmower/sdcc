/* bug-4365.c
   The address of an element that a pointer indexes got a pointer type for the
   memory that holds the pointer variable, or a near pointer for a base that
   is a cast. It did not get the pointer type of the base. On mcs51, an access
   through a cast of that address then used the wrong memory, and sizeof gave
   the size of the wrong pointer type.
 */

#include <testfwk.h>

#include <stdint.h>

struct pair
{
  uint8_t a;
  uint8_t b;
};

struct holder
{
  uint8_t pad;
  uint8_t *ptr;
};

static __xdata uint8_t xbuf[8];
static __idata uint8_t ibuf[8];
static const __code uint8_t tab[4] = {0xc0, 0xc1, 0x5a, 0x5a};

static uint8_t *gp;
static __data uint8_t *dp;
static __xdata struct holder xh;

static void
storeConst (uint8_t *p)
{
  *(uint8_t *)(&p[0]) = 0x88;
  *(uint8_t *)(&p[1]) = 0x11;
}

static void
storeGlobal (void)
{
  *(uint8_t *)(&gp[2]) = 0x22;
}

static void
storeVar (uint8_t *p, uint8_t i)
{
  *(uint8_t *)(&p[i]) = 0x33;
}

static void
storeChar (uint8_t *p)
{
  *(char *)(&p[4]) = 0x44;
}

static void
storeVoid (void *p)
{
  *(uint8_t *)(&((uint8_t *)p)[5]) = 0xaa;
}

static void
storeIndexed (uint8_t *p)
{
  ((uint8_t *)(&p[4]))[2] = 0xcc;
}

static void
storeRow (uint8_t (*p)[4], uint8_t i)
{
  *(uint8_t *)(&p[1][i]) = 0x77;
}

static void
storeWide (uint8_t *p)
{
  *(uint16_t *)(&p[2]) = 0x5555;
}

static void
storeMember (struct pair *p, uint8_t i)
{
  *(uint8_t *)(&p[i].b) = 0x99;
}

static void
storeRowCast (uint8_t (*p)[4])
{
  *((uint8_t *)p[1] + 1) = 0x66;
}

static void
storeHeld (void)
{
  *(uint8_t *)(&xh.ptr[4]) = 0xe4;
}

static void
storeNear (void)
{
  *(uint8_t *)(&dp[1]) = 0xd1;
}

static uint8_t
loadConst (const uint8_t *p)
{
  return *(const uint8_t *)(&p[1]);
}

static uint8_t
loadVar (const uint8_t *p, uint8_t i)
{
  return *(const uint8_t *)(&p[i]);
}

static uint16_t
loadWide (const uint8_t *p)
{
  return *(const uint16_t *)(&p[2]);
}

static void
clear (void)
{
  uint8_t i;

  for (i = 0; i < 8; i++)
    {
      xbuf[i] = 0;
      ibuf[i] = 0;
    }
}

static void
storeBytes (uint8_t *p)
{
  storeConst (p);
  gp = p;
  storeGlobal ();
  storeVar (p, 3);
  storeChar (p);
  storeVoid (p);
  storeIndexed (p);
  storeRow ((uint8_t (*)[4])p, 3);
}

static uint8_t
bytesWrong (const uint8_t *p)
{
  static const uint8_t expect[8] = {0x88, 0x11, 0x22, 0x33, 0x44, 0xaa, 0xcc, 0x77};
  uint8_t i, bad = 0;

  for (i = 0; i < 8; i++)
    if (p[i] != expect[i])
      bad++;
  return bad;
}

void
testXdata (void)
{
  clear ();
  storeBytes (xbuf);
  ASSERT (bytesWrong (xbuf) == 0);
  ASSERT (bytesWrong (ibuf) == 8);

  ASSERT (loadConst (xbuf) == 0x11);
  ASSERT (loadVar (xbuf, 6) == 0xcc);

  storeWide (xbuf);
  ASSERT (xbuf[1] == 0x11);
  ASSERT (xbuf[2] == 0x55);
  ASSERT (xbuf[3] == 0x55);
  ASSERT (xbuf[4] == 0x44);
  ASSERT (loadWide (xbuf) == 0x5555);

  storeMember ((struct pair *)xbuf, 3);
  ASSERT (xbuf[6] == 0xcc);
  ASSERT (xbuf[7] == 0x99);

  storeRowCast ((uint8_t (*)[4])xbuf);
  ASSERT (xbuf[5] == 0x66);

  xh.ptr = xbuf;
  storeHeld ();
  ASSERT (xbuf[4] == 0xe4);
}

void
testIdata (void)
{
  clear ();
  storeBytes (ibuf);
  ASSERT (bytesWrong (ibuf) == 0);
  ASSERT (bytesWrong (xbuf) == 8);

  ASSERT (loadConst (ibuf) == 0x11);
  ASSERT (loadVar (ibuf, 6) == 0xcc);

  storeWide (ibuf);
  ASSERT (ibuf[1] == 0x11);
  ASSERT (ibuf[2] == 0x55);
  ASSERT (ibuf[3] == 0x55);
  ASSERT (ibuf[4] == 0x44);
  ASSERT (loadWide (ibuf) == 0x5555);

  storeMember ((struct pair *)ibuf, 3);
  ASSERT (ibuf[6] == 0xcc);
  ASSERT (ibuf[7] == 0x99);

  storeRowCast ((uint8_t (*)[4])ibuf);
  ASSERT (ibuf[5] == 0x66);

  xh.ptr = ibuf;
  storeHeld ();
  ASSERT (ibuf[4] == 0xe4);

  dp = (__data uint8_t *)ibuf;
  storeNear ();
  ASSERT (ibuf[1] == 0xd1);
}

void
testCode (void)
{
  ASSERT (loadConst (tab) == 0xc1);
  ASSERT (loadVar (tab, 0) == 0xc0);
  ASSERT (loadWide (tab) == 0x5a5a);
}

void
testSizeof (void)
{
  uint8_t *p = xbuf;
  void *v = xbuf;
  struct pair *s = (struct pair *)xbuf;
  uint8_t (*r)[4] = (uint8_t (*)[4])xbuf;

  ASSERT (sizeof (&p[1]) == sizeof (uint8_t *));
  ASSERT (sizeof (&gp[1]) == sizeof (uint8_t *));
  ASSERT (sizeof (&((uint8_t *)v)[1]) == sizeof (uint8_t *));
  ASSERT (sizeof (&s[1].b) == sizeof (uint8_t *));
  ASSERT (sizeof (&r[1][2]) == sizeof (uint8_t *));
  ASSERT (sizeof (&xh.ptr[1]) == sizeof (uint8_t *));
  ASSERT (sizeof (&dp[1]) == sizeof (dp));
}
