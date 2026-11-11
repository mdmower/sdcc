/* bug-3703.c
   Verify that sdas8051 flushes the relocation buffer before an acall to an
   absolute address when fewer than four bytes remain free.
 */

#include <testfwk.h>

#ifdef __SDCC_mcs51
__data unsigned char d;
extern const __code unsigned char insns[];

/* Nothing calls this function; testBug() reads its assembled bytes through
   _insns. Defining _insns on its own line flushes the assembler buffers.
   After the two mov instructions, only 2 bytes remain free in the 16-byte
   relocation buffer, while the acall requires 4. The absolute target 0x0123
   is in range for acall because this function is linked in the first 2K
   page of code memory. */
void
overrun (void) __naked
{
  __asm
_insns::
	mov	a, _d
	mov	a, _d
	acall	0x0123
  __endasm;
}
#endif

void
testBug (void)
{
#ifdef __SDCC_mcs51
  ASSERT (insns[4] == 0x31);
  ASSERT (insns[5] == 0x23);
#endif
}
