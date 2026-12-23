/* bug-3495.c
   Test reusing a block-scope enumeration constant's name in later blocks
   separated by declarations after statements, both as another enumeration
   constant and as an object, as well as shadowing an outer constant.
 */

#include <testfwk.h>

/* Two blocks separated by a declaration reuse an enum constant name. */
static void
dummy123 (void)
{
  { enum { BLA = 2 }; };
  volatile int a = 3;
  { enum { BLA = 2 }; };
}

static int
twoConstants (void)
{
  int r;

  { enum { BLB = 4 }; r = BLB; }
  volatile int a = 3;
  { enum { BLB = 5 }; r += BLB * 10; { r += BLB * 100; } }

  return r + a;
}

static int
constantThenObject (void)
{
  int r;

  { enum { BLC = 4 }; r = BLC; }
  volatile int a = 3;
  { int BLC = 6; r += BLC * 10; }

  return r + a;
}

static int
threeBlocks (void)
{
  int r;

  { enum { BLD = 1 }; { r = BLD; } }
  volatile int a = 0;
  { enum { BLD = 2 }; { r += BLD * 10; } }
  volatile int b = 0;
  { enum { BLD = 3 }; { r += BLD * 100; } }

  return r + a + b;
}

static int
outerConstant (void)
{
  int r;
  enum { BLE = 1 };

  r = BLE;
  { enum { BLE = 2 }; r += BLE * 10; }
  volatile int a = 0;
  { enum { BLE = 3 }; r += BLE * 100; }

  return r + BLE * 1000 + a;
}

void
testBug (void)
{
  dummy123 ();

  ASSERT (twoConstants () == 557);
  ASSERT (constantThenObject () == 67);
  ASSERT (threeBlocks () == 321);
  ASSERT (outerConstant () == 1321);
}
