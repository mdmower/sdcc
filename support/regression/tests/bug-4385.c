/* bug-4385.c
   Test bitwise &, |, and ^ combining a bit operand (in memory or returned
   in carry) with a _Bool operand, including cases where the result spills
   to a stack slot in a reentrant function.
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

/* Define nine test variants for OP: Mem and MemIf read a bit from memory,
   Local combines two _Bool values (placing p in a bit register under
   --model-large --stack-auto), and the remaining six combine a bit returned
   in carry with a _Bool in a register, data, or idata. */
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

/* DEEP evaluates to 0 while exhausting registers across ten nested calls,
   forcing other temporaries in the same statement to spill. */
#define DEEP (g () + (g () + (g () + (g () + (g () + (g () + (g () + (g () + (g () + g ())))))))))

/* Reentrant functions place spill slots on the stack. Keeping buf and the
   first DEEP evaluation ahead of OP pushes the spilled result of OP to
   stack offset 4 or higher, exercising the add-based address calculation
   while carry holds the return value of ready (). */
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
