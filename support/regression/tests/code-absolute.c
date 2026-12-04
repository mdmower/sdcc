/** code-absolute.c
    The mcs51 linker places a part of a code area that does not fit before
    an absolute object after that object. A part of an area that follows in
    link order has to be placed in the space before the object when it fits
    there.
 */

#include <testfwk.h>

#ifdef __SDCC_mcs51

__code __at (0x2000) const unsigned char fixed = 1;

/* The constants of this file do not fit before the absolute byte, so the
   space from the constants of the test framework to that byte stays empty. */
const unsigned char big[0x2000] = {[0] = 0x5a, [0x1fff] = 0xa5};

/* The functions of this file get an area that follows the constants in link
   order. */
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
