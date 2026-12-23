/* bug-4385.c
   The mcs51 code for &, |, and ^ on a bit and a _Bool overwrote a bit that
   a call had returned in the carry flag, and the code for & did not read
   a bit in memory. The computation of the address of a result on the stack
   also overwrote the bit in carry.
 */

#include <testfwk.h>

#if !defined(__SDCC_mcs51) && !defined(__SDCC_ds390)
#define __bit _Bool
#endif

static __bit flag, out;
static volatile _Bool sink;
static __data _Bool db;
static __idata _Bool ib;
static unsigned char count;
static volatile unsigned char zero;
static unsigned int deep;

static __bit
ready (void)
{
  return flag;
}

static unsigned char
g (void)
{
  return zero;
}

static void
fill (unsigned char *p)
{
  p[0] = 1;
  p[5] = 2;
}

/* Mem and MemIf have the bit operand in memory. Local has a _Bool variable
   that is in a bit register with --stack-auto. The other functions get the
   bit from a call, and the _Bool operand is in a register, in data, or in
   idata. */
#define FORMS(name, OP) \
static void name##Mem (unsigned char n) { _Bool p = n > 10; sink = flag OP p; } \
static void name##MemIf (unsigned char n) { _Bool p = n > 10; if (flag OP p) sink = 1; } \
static void name##Local (unsigned char n) { _Bool p = n > 10; if (p) count++; sink = p OP db; } \
static void name##Reg (_Bool p) { sink = ready () OP p; } \
static void name##RegIf (_Bool p) { if (ready () OP p) sink = 1; } \
static void name##RegBit (_Bool p) { out = ready () OP p; } \
static void name##Data (void) { sink = ready () OP db; } \
static void name##DataIf (void) { if (ready () OP (__bit)db) sink = 1; } \
static void name##Idata (void) { sink = ready () OP ib; }

FORMS (and, &)
FORMS (or, |)
FORMS (xor, ^)

/* The value is 0. Its ten calls leave no register for the other temporary
   variables of a statement. */
#define DEEP (g () + (g () + (g () + (g () + (g () + (g () + (g () + (g () + (g () + g ())))))))))

/* The spill locations of a reentrant function are on the stack. buf and the
   locations of the first statement come first, so that the result of OP has
   an offset of 4 or more. The code computes such an address with add, which
   changes carry. */
#define STACKFORM(name, OP) \
static void name##Stack (void) __reentrant \
{ \
  unsigned char buf[6]; \
  fill (buf); \
  deep = DEEP; \
  sink = (_Bool)(ready () OP db) ^ (_Bool)DEEP; \
  fill (buf); \
}

STACKFORM (and, &)
STACKFORM (or, |)
STACKFORM (xor, ^)

void
testAnd (void)
{
  unsigned char i;

  for (i = 0; i < 4; i++)
    {
      unsigned char a = i & 1, b = i >> 1, r = a & b;

      flag = a;
      db = b;
      ib = b;
      sink = !r;
      andMem (10 + b);
      ASSERT (sink == r);
      sink = 0;
      andMemIf (10 + b);
      ASSERT (sink == r);
      sink = !r;
      andLocal (10 + a);
      ASSERT (sink == r);
      sink = !r;
      andReg (b);
      ASSERT (sink == r);
      sink = 0;
      andRegIf (b);
      ASSERT (sink == r);
      out = !r;
      andRegBit (b);
      ASSERT (out == r);
      sink = !r;
      andData ();
      ASSERT (sink == r);
      sink = 0;
      andDataIf ();
      ASSERT (sink == r);
      sink = !r;
      andIdata ();
      ASSERT (sink == r);
    }
}

void
testOr (void)
{
  unsigned char i;

  for (i = 0; i < 4; i++)
    {
      unsigned char a = i & 1, b = i >> 1, r = a | b;

      flag = a;
      db = b;
      ib = b;
      sink = !r;
      orMem (10 + b);
      ASSERT (sink == r);
      sink = 0;
      orMemIf (10 + b);
      ASSERT (sink == r);
      sink = !r;
      orLocal (10 + a);
      ASSERT (sink == r);
      sink = !r;
      orReg (b);
      ASSERT (sink == r);
      sink = 0;
      orRegIf (b);
      ASSERT (sink == r);
      out = !r;
      orRegBit (b);
      ASSERT (out == r);
      sink = !r;
      orData ();
      ASSERT (sink == r);
      sink = 0;
      orDataIf ();
      ASSERT (sink == r);
      sink = !r;
      orIdata ();
      ASSERT (sink == r);
    }
}

void
testXor (void)
{
  unsigned char i;

  for (i = 0; i < 4; i++)
    {
      unsigned char a = i & 1, b = i >> 1, r = a ^ b;

      flag = a;
      db = b;
      ib = b;
      sink = !r;
      xorMem (10 + b);
      ASSERT (sink == r);
      sink = 0;
      xorMemIf (10 + b);
      ASSERT (sink == r);
      sink = !r;
      xorLocal (10 + a);
      ASSERT (sink == r);
      sink = !r;
      xorReg (b);
      ASSERT (sink == r);
      sink = 0;
      xorRegIf (b);
      ASSERT (sink == r);
      out = !r;
      xorRegBit (b);
      ASSERT (out == r);
      sink = !r;
      xorData ();
      ASSERT (sink == r);
      sink = 0;
      xorDataIf ();
      ASSERT (sink == r);
      sink = !r;
      xorIdata ();
      ASSERT (sink == r);
    }
}

void
testStack (void)
{
  unsigned char i;

  for (i = 0; i < 4; i++)
    {
      unsigned char a = i & 1, b = i >> 1;

      flag = a;
      db = b;
      sink = !(a & b);
      andStack ();
      ASSERT (sink == (a & b));
      sink = !(a | b);
      orStack ();
      ASSERT (sink == (a | b));
      sink = !(a ^ b);
      xorStack ();
      ASSERT (sink == (a ^ b));
    }
}
