/* void-size.c

   Test void pointer arithmetic and sizeof on void using GNU C's size of 1.
*/

#include <testfwk.h>

#ifdef __SDCC
/* Suppress warning 178 (W_SIZEOF_VOID) for void pointer arithmetic and sizeof. */
#pragma disable_warning 178
/* Suppress warning 88 (W_LITERAL_GENERIC) for casting literals to void *. */
#pragma disable_warning 88
#endif

struct s
{
  char c;
  void *p;
};

static unsigned char buf[8];
static unsigned char dst[4];
static unsigned char arr[sizeof (void) + 2];

static void *gp, *gq;
static struct s gs;
static unsigned char cn;
static unsigned int in;

/* File-scope initializers apply pointer arithmetic to a void *. */
static void *initAdd = (void *) &buf + 3;
static void *initSub = (void *) &buf - 2;

#ifdef __SDCC_mcs51
static __xdata unsigned char xbuf[8];
static __idata unsigned char ibuf[4];
static void __xdata *xp;
static void __idata *ip;
#endif

void vf (void);

/* Return the byte offset of pointer p within buf. */
#define OFF(p) ((unsigned char) ((unsigned char *) (p) - buf))

void
testGlobal (void)
{
  cn = 3;
  in = 2;

  gp = buf;
  gq = gp + cn;
  ASSERT (OFF (gq) == 3);
  gq = gp + in;
  ASSERT (OFF (gq) == 2);
  gq = gp + 1;
  ASSERT (OFF (gq) == 1);
  gq = cn + gp;
  ASSERT (OFF (gq) == 3);

  gp = &buf[6];
  gq = gp - cn;
  ASSERT (OFF (gq) == 3);
  gq = gp - in;
  ASSERT (OFF (gq) == 4);
  gq = gp - 2;
  ASSERT (OFF (gq) == 4);

  gp = &buf[1];
  gp++;
  ASSERT (OFF (gp) == 2);
  ++gp;
  ASSERT (OFF (gp) == 3);
  gp--;
  ASSERT (OFF (gp) == 2);
  --gp;
  ASSERT (OFF (gp) == 1);
  gp += cn;
  ASSERT (OFF (gp) == 4);
  gp += 2;
  ASSERT (OFF (gp) == 6);
  gp -= in;
  ASSERT (OFF (gp) == 4);
  gp -= 3;
  ASSERT (OFF (gp) == 1);

  gq = gp++;
  ASSERT (OFF (gq) == 1 && OFF (gp) == 2);
  gq = ++gp;
  ASSERT (OFF (gq) == 3 && OFF (gp) == 3);
  gq = gp--;
  ASSERT (OFF (gq) == 3 && OFF (gp) == 2);
  gq = --gp;
  ASSERT (OFF (gq) == 1 && OFF (gp) == 1);
}

static void *
automatic (void *p, unsigned char n, unsigned int m)
{
  void *q;

  q = p + n;
  ASSERT (OFF (q) == 4);
  q = m + p;
  ASSERT (OFF (q) == 3);
  q = q - n;
  ASSERT (OFF (q) == 0);
  q = p - 1;
  ASSERT (OFF (q) == 0);

  p++;
  ++p;
  ASSERT (OFF (p) == 3);
  p--;
  --p;
  ASSERT (OFF (p) == 1);
  p += n;
  p += 2;
  ASSERT (OFF (p) == 6);
  p -= m;
  p -= 1;
  ASSERT (OFF (p) == 3);

  q = p++;
  ASSERT (OFF (q) == 3 && OFF (p) == 4);
  q = --p;
  ASSERT (OFF (q) == 3 && OFF (p) == 3);

  return p;
}

void
testAuto (void)
{
  ASSERT (OFF (automatic (&buf[1], 3, 2)) == 3);
}

/* Operate on a void * member via struct, struct pointer, and void **. */
void
testIndirect (void)
{
  struct s *sp = &gs;
  void **pp = &gs.p;

  cn = 3;

  gs.p = &buf[2];
  gs.p++;
  ASSERT (OFF (gs.p) == 3);
  sp->p += cn;
  ASSERT (OFF (gs.p) == 6);
  --*pp;
  ASSERT (OFF (gs.p) == 5);
  *pp -= 2;
  ASSERT (OFF (gs.p) == 3);
  gq = (*pp)++;
  ASSERT (OFF (gq) == 3 && OFF (gs.p) == 4);
  gq = *pp - cn;
  ASSERT (OFF (gq) == 1);
}

static void
copy (void *to, const void *from, unsigned char k)
{
  while (k--)
    *(unsigned char *) to++ = *(const unsigned char *) from++;
}

void
testCopy (void)
{
  buf[2] = 0x44;
  buf[3] = 0x45;
  buf[4] = 0x46;
  buf[5] = 0x47;

  copy (dst, &buf[2], 4);

  ASSERT (dst[0] == 0x44);
  ASSERT (dst[1] == 0x45);
  ASSERT (dst[2] == 0x46);
  ASSERT (dst[3] == 0x47);
}

void
testConstant (void)
{
  gp = (void *) buf + 3;
  ASSERT (OFF (gp) == 3);
  gp = 3 + (void *) buf;
  ASSERT (OFF (gp) == 3);
  gp = (void *) &buf[4] + 3;
  ASSERT (OFF (gp) == 7);
  gp = (void *) &buf[4] - 3;
  ASSERT (OFF (gp) == 1);

  gp = (void *) 0x4000 + 0x100;
  ASSERT (gp == (void *) 0x4100);
  gp = (void *) 0x4000 - 0x100;
  ASSERT (gp == (void *) 0x3f00);
}

void
testInit (void)
{
  ASSERT (OFF (initAdd) == 3);
  ASSERT ((unsigned char *) initSub + 2 == buf);
}

void
testDifference (void)
{
  gp = &buf[1];
  gq = &buf[6];

  ASSERT (gq - gp == 5);
  ASSERT (gp - gq == -5);
}

void
testSizeof (void)
{
  ASSERT (sizeof (void) == 1);
  ASSERT (sizeof (const void) == 1);
  ASSERT (sizeof (*gp) == 1);
  ASSERT (sizeof *gp == 1);
  ASSERT (sizeof (vf ()) == 1);
  ASSERT (sizeof ((void) 0) == 1);
  ASSERT (sizeof (arr) == 3);
  ASSERT (12 / (sizeof (void) + 1) == 6);
}

/* Test mcs51 __xdata (2-byte) and __idata (1-byte) void * arithmetic. */
void
testAddressSpace (void)
{
#ifdef __SDCC_mcs51
  void __xdata *xq;
  void __idata *iq;

  cn = 3;

  xp = xbuf;
  xq = xp + cn;
  ASSERT ((unsigned char __xdata *) xq - xbuf == 3);
  xp++;
  ++xp;
  xp += cn;
  ASSERT ((unsigned char __xdata *) xp - xbuf == 5);
  xp--;
  --xp;
  xp -= 2;
  ASSERT ((unsigned char __xdata *) xp - xbuf == 1);
  xq = xp - 1;
  ASSERT ((unsigned char __xdata *) xq == xbuf);

  ip = ibuf;
  iq = ip + cn;
  ASSERT ((unsigned char __idata *) iq - ibuf == 3);
  ip++;
  ++ip;
  ip += 1;
  ASSERT ((unsigned char __idata *) ip - ibuf == 3);
  ip--;
  --ip;
  ASSERT ((unsigned char __idata *) ip - ibuf == 1);
  iq = ip - 1;
  ASSERT ((unsigned char __idata *) iq == ibuf);
#endif
}
