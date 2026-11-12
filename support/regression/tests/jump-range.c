/* jump-range.c
   Verify that short branches stay within assembler range on mcs51 when
   peephole rule 257.c widens intervening sjmp instructions to ljmp.
 */

#include <testfwk.h>

__data unsigned char last;
__data volatile unsigned char pad;
unsigned char calls;

static void
fn (void)
{
  calls++;
}

#define CASE(n) case n: last = n; break;
#define CALL8 fn (); fn (); fn (); fn (); fn (); fn (); fn (); fn ();

/* Define a function whose loop back-edge spans the switch breaks. Each
   break jumps to the return statement, which jumps to the end of the
   function; the 40 calls push that target beyond sjmp range, and the
   reentrant stack parameter ensures the function ends with more than a
   plain ret. On mcs51 the loop is roughly 120 bytes long, and each
   assignment in PAD adds 3 bytes. */
#define FIND(name, PAD) \
static void \
name (unsigned char x, unsigned char other) __reentrant \
{ \
  do \
    { \
      switch (x) \
        { \
        default: \
          x++; \
          PAD \
          continue; \
        CASE (3) CASE (13) CASE (23) CASE (33) CASE (43) CASE (53) \
        CASE (63) CASE (73) CASE (83) CASE (93) CASE (103) \
        } \
      return; \
    } \
  while (x); \
  CALL8 CALL8 CALL8 CALL8 CALL8 \
  last = other; \
}

/* Space the three loops 6 bytes apart so one falls in the 6-byte
   out-of-range window even if codegen shifts the loop size slightly. */
FIND (find0, )
FIND (find2, pad = 1; pad = 2;)
FIND (find4, pad = 1; pad = 2; pad = 3; pad = 4;)

/* Exercise an immediate match (43), incrementing to the next case (94 to
   103), and wrapping past the last case to exit the loop (104). */
#define CHECK(find) \
  do \
    { \
      last = 0; \
      calls = 0; \
      find (43, 7); \
      ASSERT (last == 43); \
      find (94, 7); \
      ASSERT (last == 103); \
      ASSERT (calls == 0); \
      find (104, 7); \
      ASSERT (last == 7); \
      ASSERT (calls == 40); \
    } \
  while (0)

void
testBug (void)
{
  CHECK (find0);
  CHECK (find2);
  CHECK (find4);
}
