/** pointer-constant-subtract.c
    Verify that subtracting an integer constant from a pointer constant
    scales the integer by the size of the pointed-to type.
 */

#include <testfwk.h>

#include <stdint.h>

#ifdef __SDCC
/* Suppress warning 88 (W_LITERAL_GENERIC) when casting literals to generic pointers. */
#pragma disable_warning 88
#endif

#define BASE 0x4000

struct s3
{
  unsigned char a, b, c;
};

static int *ip;
static uint32_t *lp;
static struct s3 *sp;
static unsigned char *cp;
static int *base = (int *) BASE;
static unsigned char n = 0x10;

#ifdef __SDCC_mcs51
__xdata __at (0xca40) unsigned int words[4];
#endif

void
testSubtract (void)
{
  int *autoInit = (int *) BASE - 2;

  ip = (int *) BASE - 0x100;
  ASSERT ((uintptr_t) ip == BASE - 0x100 * sizeof (int));
  ip = (int *) BASE - 1;
  ASSERT ((uintptr_t) ip == BASE - sizeof (int));
  lp = (uint32_t *) BASE - 0x10;
  ASSERT ((uintptr_t) lp == BASE - 0x10 * sizeof (uint32_t));
  sp = (struct s3 *) BASE - 0x10;
  ASSERT ((uintptr_t) sp == BASE - 0x10 * sizeof (struct s3));
  cp = (unsigned char *) BASE - 0x100;
  ASSERT ((uintptr_t) cp == BASE - 0x100);

  ASSERT ((uintptr_t) autoInit == BASE - 2 * sizeof (int));
  ASSERT ((uintptr_t) ((int *) BASE - 0x100) == BASE - 0x100 * sizeof (int));
  ASSERT ((int *) BASE - 3 == (int *) (BASE - 3 * sizeof (int)));
  ASSERT ((int *) BASE - 0x100 == &((int *) BASE)[-0x100]);
  ASSERT ((int *) BASE - 0x100 == (int *) BASE + -0x100);
}

/* Integer constant types, negative offsets, zero, and chained arithmetic. */
void
testConstant (void)
{
  ip = (int *) BASE - (unsigned char) 0x10;
  ASSERT ((uintptr_t) ip == BASE - 0x10 * sizeof (int));
  ip = (int *) BASE - 0x10u;
  ASSERT ((uintptr_t) ip == BASE - 0x10 * sizeof (int));
  ip = (int *) BASE - 0x10L;
  ASSERT ((uintptr_t) ip == BASE - 0x10 * sizeof (int));
  ip = (int *) BASE - -0x10;
  ASSERT ((uintptr_t) ip == BASE + 0x10 * sizeof (int));
  ip = (int *) BASE - (signed char) -3;
  ASSERT ((uintptr_t) ip == BASE + 3 * sizeof (int));
  ip = (int *) BASE - 0;
  ASSERT ((uintptr_t) ip == BASE);
  ip = (int *) BASE - 0x10 - 0x10;
  ASSERT ((uintptr_t) ip == BASE - 0x20 * sizeof (int));
  ip = (int *) BASE + 0x10 - 0x30;
  ASSERT ((uintptr_t) ip == BASE - 0x20 * sizeof (int));
}

/* Constant results match non-constant operands and pointer differences. */
void
testObject (void)
{
  ASSERT ((int *) BASE - 0x100 == base - 0x100);
  ASSERT ((int *) BASE - 0x10 == (int *) BASE - n);
  ASSERT ((int *) BASE - 0x10 == base - n);
  ASSERT (((int *) BASE - 0x10) - base == -0x10);
  ASSERT ((int *) BASE - ((int *) BASE - 0x10) == 0x10);
}

/* Constant subtraction on 1- and 2-byte mcs51 memory-space pointers. */
void
testSpace (void)
{
#ifdef __SDCC_mcs51
  int __xdata *xp;
  int __idata *dp;
  const int __code *kp;
  uint32_t __pdata *pp;

  xp = (int __xdata *) 0xc000 - 0x100;
  ASSERT ((unsigned int) xp == 0xbe00);
  dp = (int __idata *) 0x80 - 2;
  ASSERT ((unsigned char) dp == 0x7c);
  kp = (const int __code *) 0x4000 - 4;
  ASSERT ((unsigned int) kp == 0x3ff8);
  pp = (uint32_t __pdata *) 0x40 - 3;
  ASSERT ((unsigned char) pp == 0x34);
#endif
}

/* Reads and writes through constant pointer subtraction on mcs51. */
void
testAccess (void)
{
#ifdef __SDCC_mcs51
  words[0] = 0;
  words[1] = 0;
  words[2] = 0;
  words[3] = 0;

  *((unsigned int __xdata *) 0xca48 - 1) = 0x1234;
  ASSERT (words[3] == 0x1234);
  *((unsigned int *) 0xca48 - 3) = 0x5678;
  ASSERT (words[1] == 0x5678);
  ((unsigned int __xdata *) 0xca48 - 4)[2] = 0x9abc;
  ASSERT (words[2] == 0x9abc);
  ASSERT (*((unsigned int __xdata *) 0xca48 - 3) == 0x5678);
  ASSERT (words[0] == 0);
#endif
}
