/** bitwise-pointer-registers.c
    Verify that &, |, and ^ with two memory operands preserve live
    pointer values across the operation. On mcs51, __pdata, __idata,
    and stack operands are accessed through r0 and r1, the same
    registers that hold pointers to __idata and to the stack.
 */

#include <testfwk.h>

static unsigned char __pdata pa, pb;
static unsigned int __pdata wa, wb;
static unsigned char __idata ia;
static unsigned int __idata wi;
static unsigned char __idata t1[2], t2[2];

/* Compute a bitwise result between pairs of stores through p and q. */
static void
andStore (unsigned char __idata *p, unsigned char __idata *q)
{
  unsigned char t;

  *p = 1;
  *q = 2;
  t = pa & pb;
  p[1] = t;
  q[1] = t + 1;
}

static void
orStore (unsigned char __idata *p, unsigned char __idata *q)
{
  unsigned char t;

  *p = 1;
  *q = 2;
  t = pa | pb;
  p[1] = t;
  q[1] = t + 1;
}

static void
xorStore (unsigned char __idata *p, unsigned char __idata *q)
{
  unsigned char t;

  *p = 1;
  *q = 2;
  t = pa ^ ia;
  p[1] = t;
  q[1] = t + 1;
}

/* Branch on a bitwise result between stores through p and q. */
static void
andBranch (unsigned char __idata *p, unsigned char __idata *q)
{
  *p = 1;
  *q = 2;
  if (wa & wb)
    {
      p[1] = 3;
      q[1] = 4;
    }
  else
    {
      p[1] = 5;
      q[1] = 6;
    }
}

static void
orBranch (unsigned char __idata *p, unsigned char __idata *q)
{
  *p = 1;
  *q = 2;
  if (wa | wb)
    {
      p[1] = 3;
      q[1] = 4;
    }
  else
    {
      p[1] = 5;
      q[1] = 6;
    }
}

static void
xorBranch (unsigned char __idata *p, unsigned char __idata *q)
{
  *p = 1;
  *q = 2;
  if (wa ^ wi)
    {
      p[1] = 3;
      q[1] = 4;
    }
  else
    {
      p[1] = 5;
      q[1] = 6;
    }
}

/* Initialize local array p from parameters a and b; both live on the
   stack with --stack-auto, and on the external stack with --xstack. */
static unsigned long
andElement (unsigned long a, unsigned long b, unsigned char k)
{
  unsigned long p[4] = { a, b, a & b, a + b };
  return p[k];
}

static unsigned long
orElement (unsigned long a, unsigned long b, unsigned char k)
{
  unsigned long p[4] = { a, b, a | b, a + b };
  return p[k];
}

static unsigned long
xorElement (unsigned long a, unsigned long b, unsigned char k)
{
  unsigned long p[4] = { a, b, a ^ b, a + b };
  return p[k];
}

static void
testStore (void)
{
  pa = 0x3c;
  pb = 0x5a;
  ia = 0x0f;

  andStore (t1, t2);
  ASSERT (t1[0] == 1 && t1[1] == 0x18);
  ASSERT (t2[0] == 2 && t2[1] == 0x19);

  orStore (t1, t2);
  ASSERT (t1[0] == 1 && t1[1] == 0x7e);
  ASSERT (t2[0] == 2 && t2[1] == 0x7f);

  xorStore (t1, t2);
  ASSERT (t1[0] == 1 && t1[1] == 0x33);
  ASSERT (t2[0] == 2 && t2[1] == 0x34);
}

static void
testBranch (void)
{
  wa = 0x0300;
  wb = 0x0100;
  wi = 0x0100;

  andBranch (t1, t2);
  ASSERT (t1[0] == 1 && t1[1] == 3);
  ASSERT (t2[0] == 2 && t2[1] == 4);

  orBranch (t1, t2);
  ASSERT (t1[0] == 1 && t1[1] == 3);
  ASSERT (t2[0] == 2 && t2[1] == 4);

  xorBranch (t1, t2);
  ASSERT (t1[0] == 1 && t1[1] == 3);
  ASSERT (t2[0] == 2 && t2[1] == 4);

  wa = 0x0200;
  andBranch (t1, t2);
  ASSERT (t1[0] == 1 && t1[1] == 5);
  ASSERT (t2[0] == 2 && t2[1] == 6);

  wa = 0x0100;
  xorBranch (t1, t2);
  ASSERT (t1[0] == 1 && t1[1] == 5);
  ASSERT (t2[0] == 2 && t2[1] == 6);

  wa = 0;
  wb = 0;
  orBranch (t1, t2);
  ASSERT (t1[0] == 1 && t1[1] == 5);
  ASSERT (t2[0] == 2 && t2[1] == 6);
}

static void
testElement (void)
{
  ASSERT (andElement (0x11223344ul, 0x0a0b0c0dul, 2) == 0x00020004ul);
  ASSERT (andElement (0x11223344ul, 0x0a0b0c0dul, 3) == 0x1b2d3f51ul);
  ASSERT (andElement (0x11223344ul, 0x0a0b0c0dul, 0) == 0x11223344ul);

  ASSERT (orElement (0x11223344ul, 0x0a0b0c0dul, 2) == 0x1b2b3f4dul);
  ASSERT (orElement (0x11223344ul, 0x0a0b0c0dul, 3) == 0x1b2d3f51ul);
  ASSERT (orElement (0x11223344ul, 0x0a0b0c0dul, 1) == 0x0a0b0c0dul);

  ASSERT (xorElement (0x11223344ul, 0x0a0b0c0dul, 2) == 0x1b293f49ul);
  ASSERT (xorElement (0x11223344ul, 0x0a0b0c0dul, 3) == 0x1b2d3f51ul);
  ASSERT (xorElement (0x11223344ul, 0x0a0b0c0dul, 1) == 0x0a0b0c0dul);
}
