/** xinit-absolute.c
    Check that sdld keeps XINIT contiguous on mcs51 when absolute objects
    in code memory obstruct placement, because startup code copies all
    xdata initializers in a single contiguous block.
 */

#include <testfwk.h>

#ifdef __SDCC_mcs51

/* Place a 1-byte absolute object at each 0x1000 boundary, leaving 4095
   free bytes between consecutive objects. */
__code __at (0x1000) const unsigned char fixed1 = 1;
__code __at (0x2000) const unsigned char fixed2 = 2;
__code __at (0x3000) const unsigned char fixed3 = 3;
__code __at (0x4000) const unsigned char fixed4 = 4;
__code __at (0x5000) const unsigned char fixed5 = 5;
__code __at (0x6000) const unsigned char fixed6 = 6;
__code __at (0x7000) const unsigned char fixed7 = 7;

/* The 4095-byte initializer for big[] fills an entire gap between two
   adjacent 0x1000 objects and can only fit right after one of those
   objects. In the large and huge models, the test framework linked ahead
   of this file also contributes to XINIT, so big[]'s initializer cannot
   follow the framework's XINIT part inside any gap between the objects. */
__xdata unsigned char big[4095] = {[0] = 0x5a, [1] = 0xa5, [2047] = 0x3c, [4094] = 0xc3};

#endif

void
testXinit (void)
{
#ifdef __SDCC_mcs51
  ASSERT (big[0] == 0x5a);
  ASSERT (big[1] == 0xa5);
  ASSERT (big[2] == 0);
  ASSERT (big[2046] == 0);
  ASSERT (big[2047] == 0x3c);
  ASSERT (big[2048] == 0);
  ASSERT (big[4093] == 0);
  ASSERT (big[4094] == 0xc3);
  ASSERT (fixed1 == 1);
  ASSERT (fixed7 == 7);
#endif
}
