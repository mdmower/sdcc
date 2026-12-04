/** code-absolute.c
    Verify that the mcs51 linker reuses free space before an absolute code
    object when a later code area part fits there after an earlier part was
    forced past the object.
 */

#include <testfwk.h>

#ifdef __SDCC_mcs51

__code __at (0x2000) const unsigned char fixed = 1;

/* This array is too large to fit before fixed, so the linker places it above
   0x2000 and leaves free space below fixed. */
const unsigned char big[0x2000] = {[0] = 0x5a, [0x1fff] = 0xa5};

/* Place the test function in a code area that follows CONST in link order. */
#pragma codeseg CSEG_TST

#endif

void
testCodeSpace (void)
{
#ifdef __SDCC_mcs51
  ASSERT ((unsigned int) big > 0x2000);
  ASSERT ((unsigned int) testCodeSpace < 0x2000);
  ASSERT (big[0] == 0x5a);
  ASSERT (big[0x1fff] == 0xa5);
  ASSERT (fixed == 1);
#endif
}
