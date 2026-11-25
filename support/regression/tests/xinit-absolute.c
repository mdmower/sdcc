/** xinit-absolute.c
    The mcs51 startup code copies the initial values of all objects in xdata
    from code memory as one block. The linker has to keep the initial values
    of the modules together when absolute objects in code memory are in
    their range.
 */

#include <testfwk.h>

#ifdef __SDCC_mcs51

/* One absolute byte at each multiple of 0x1000, with 4095 free bytes
   between two of them. */
__code __at (0x1000) const unsigned char fixed1 = 1;
__code __at (0x2000) const unsigned char fixed2 = 2;
__code __at (0x3000) const unsigned char fixed3 = 3;
__code __at (0x4000) const unsigned char fixed4 = 4;
__code __at (0x5000) const unsigned char fixed5 = 5;
__code __at (0x6000) const unsigned char fixed6 = 6;
__code __at (0x7000) const unsigned char fixed7 = 7;

/* The initial values of big[] fit between two of the absolute bytes only at
   the first address after one of them. The test framework is linked before
   this module. In the large and huge models it has initial values for xdata
   too, and the linker cannot place the initial values of big[] at the end
   of them. */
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
