/* bug-4319.c
   ckd_mul() with two unsigned long operands called a function for an
   unsigned long result, whatever the type of the result. The function
   stored four bytes through the pointer to the result, and it returned
   true only for a product that an unsigned long cannot represent.
 */

#include <testfwk.h>

#if defined(__SDCC) && !defined(__SDCC_pdk14) && !defined(__SDCC_pdk15) && !defined(__SDCC_ds390) // Lack of memory, bug #3469
#define TEST_CKD_MUL

#pragma std_c23
#include <stdckdint.h>

static unsigned char bytes[6];
static long sl;
static unsigned long ul;

/* The three calls are in one function. Three functions with one call each
   need 20 more bytes of data memory, and the test then does not fit in the
   small model of mcs51. */
static bool
mul (unsigned char result, unsigned long a, unsigned long b)
{
  switch (result)
    {
    case 0:
      return ckd_mul (&bytes[1], a, b);
    case 1:
      return ckd_mul (&sl, a, b);
    default:
      return ckd_mul (&ul, a, b);
    }
}
#endif

void
testByte (void)
{
#ifdef TEST_CKD_MUL
  bytes[0] = 0xa5;
  bytes[2] = 0x5a;
  bytes[3] = 0x5b;
  bytes[4] = 0x5c;
  bytes[5] = 0x5d;

  ASSERT (!mul (0, 3, 5));
  ASSERT (bytes[1] == 15);
  ASSERT (mul (0, 300, 5));
  ASSERT (bytes[1] == 0xdc);
  ASSERT (mul (0, 0x10000, 0x10000));
  ASSERT (bytes[1] == 0);

  ASSERT (bytes[0] == 0xa5);
  ASSERT (bytes[2] == 0x5a && bytes[3] == 0x5b && bytes[4] == 0x5c && bytes[5] == 0x5d);
#endif
}

void
testLong (void)
{
#ifdef TEST_CKD_MUL
  ASSERT (!mul (1, 0x10000, 0x7fff));
  ASSERT (sl == 0x7fff0000);
  ASSERT (mul (1, 0x10000, 0x8000));
  ASSERT (sl == -0x7fffffff - 1);
  ASSERT (mul (1, 0xffffffff, 0xffffffff));
  ASSERT (sl == 1);
#endif
}

void
testUlong (void)
{
#ifdef TEST_CKD_MUL
  ASSERT (!mul (2, 0x10000, 0xffff));
  ASSERT (ul == 0xffff0000);
  ASSERT (mul (2, 0x10000, 0x10000));
  ASSERT (ul == 0);
  ASSERT (mul (2, 0xffffffff, 0xffffffff));
  ASSERT (ul == 1);
#endif
}
