/** relative-branch-reloc.c
    Test mcs51 PC-relative branches to absolute addresses when an earlier
    byte relocation appears on the same T line of the object file.
*/
#include <testfwk.h>

#ifdef __SDCC_mcs51
__data unsigned char path;
__data unsigned char count;

/* Each label starts a new T line in the assembler, so the direct address
   (_path or _count) and the branch displacement share one T line. Each
   subroutine sets a bit in path when its branch reaches the target; the
   two ret instructions after each branch catch a displacement that is
   too low by 2 and return with the bit clear. */
void
branch (void)
{
  __asm
	lcall	pcr_sjmp
	lcall	pcr_djnz
	.area	PCRABS (ABS,CODE)
	.org	0xf800
pcr_sjmp:
	mov	a, _path		; 0xf800
	sjmp	0xf806			; 0xf802
	ret				; 0xf804
	ret				; 0xf805
	orl	_path, #0x01		; 0xf806
	ret				; 0xf809
pcr_djnz:
	djnz	_count, 0xf80f		; 0xf80a
	ret				; 0xf80d
	ret				; 0xf80e
	orl	_path, #0x02		; 0xf80f
	ret				; 0xf812
	.area	CSEG (CODE)
  __endasm;
}
#endif

void
testBranch (void)
{
#ifdef __SDCC_mcs51
  path = 0;
  count = 2;
  branch ();
  ASSERT (path == 0x03);
#endif
}
