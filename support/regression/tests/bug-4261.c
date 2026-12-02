/* bug-4261.c
   With --stack-auto, the mcs51 register allocator placed the bool result of
   a cast in the general-purpose register of the operand while the pointer
   from that register was pushed for the rest of the block. The pop at the
   end of the block replaced the bool, which the code reads after the block.
 */

#include <testfwk.h>

#include <stdbool.h>

typedef unsigned char u8;

u8 matrix[2];
u8 matrix_prev[2];

u8 reports;
u8 calls;
u8 down;
u8 up;

void
report (const char *fmt, ...)
{
  (void)fmt;
  reports++;
}

void
process (u8 row, u8 col, bool pressed)
{
  calls++;
  if (row)
    return;
  if (pressed)
    down |= 1 << col;
  else
    up |= 1 << col;
}

u8
task (void)
{
  u8 snapshot[2];
  for (u8 i = 0; i < 2; i++)
    snapshot[i] = matrix[i];

  bool changed = false;

  for (u8 col = 0; col < 2; col++)
    {
      const u8 current = snapshot[col];
      const u8 changes = current ^ matrix_prev[col];
      if (!changes)
        continue;
      changed = true;

      u8 mask = 1;
      for (u8 row = 0; row < 1; row++, mask <<= 1)
        {
          if (changes & mask)
            {
              const bool kp = current & mask;
              report ("key c%02x r%02x %s\r\n", col, row, kp ? "down" : "up");
              process (row, col, kp);
            }
        }
      matrix_prev[col] = current;
    }
  return changed;
}

void
testBug (void)
{
  matrix[0] = 0x01;
  matrix[1] = 0x00;
  matrix_prev[0] = 0x00;
  matrix_prev[1] = 0x01;

  ASSERT (task ());
  ASSERT (reports == 2);
  ASSERT (calls == 2);
  ASSERT (down == 0x01);
  ASSERT (up == 0x02);
  ASSERT (matrix_prev[0] == 0x01);
  ASSERT (matrix_prev[1] == 0x00);

  ASSERT (!task ());
  ASSERT (calls == 2);
}
