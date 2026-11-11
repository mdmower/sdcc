/* bug-3843-2.c
   Test mcs51 jump-table sjmp range checking for a backward case label
   beyond sjmp reach of its table entry, preventing the assembler error
   "Branching Range Exceeded".
 */

#include <testfwk.h>

#ifdef __SDCC_mcs51
#define NOP __asm nop __endasm
#else
#define NOP
#endif

#define NOP10 NOP; NOP; NOP; NOP; NOP; NOP; NOP; NOP; NOP; NOP
#define NOP50 NOP10; NOP10; NOP10; NOP10; NOP10

/* On mcs51, 110 nops place the loop head beyond sjmp reach from case 6. */
static unsigned char
loop (unsigned char x)
{
  unsigned char r = 0;

  while (1)
    {
      x >>= 1;
      NOP50;
      NOP50;
      NOP10;
      switch (x)
        {
        case 0: r += 1; break;
        case 1: r += 2; break;
        case 2: r += 4; break;
        case 3: r += 8; break;
        case 4: r += 16; break;
        case 5: r += 32; break;
        case 6: continue;
        }
      break;
    }
  return r;
}

void
testBug (void)
{
  ASSERT (loop (0) == 1);
  ASSERT (loop (2) == 2);
  ASSERT (loop (5) == 4);
  ASSERT (loop (7) == 8);
  ASSERT (loop (9) == 16);
  ASSERT (loop (11) == 32);
  ASSERT (loop (12) == 8); /* hits case 6 (continue), then case 3 */
  ASSERT (loop (13) == 8);
  ASSERT (loop (14) == 0);
  ASSERT (loop (255) == 0);
}
