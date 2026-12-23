/* loop-counter-use-after-loop.c
   Narrowing a 32-bit loop counter inserts a widening cast before each
   remaining use. Verify cases where that use starts a basic block
   after the loop.
 */

#include <testfwk.h>

#include <stdint.h>

static uint32_t buf[4];
static uint32_t g;

/* Return i + 5 as the first operation inside if (c) after the loop. */
static uint32_t
sumAfterLoop (uint8_t first, uint8_t c)
{
    uint32_t i;

    for (i = first; i < 4; i++)
        buf[i] = 7;
    if (c)
        return i + 5;
    return 0;
}

/* Store i + 5 to g as the first operation inside if (c) after the loop. */
static void
storeAfterLoop (uint8_t first, uint8_t c)
{
    uint32_t i;

    for (i = first; i < 4; i++)
        buf[i] = 8;
    if (c)
        g = i + 5;
}

void
testSumAfterLoop (void)
{
    buf[0] = 0;
    buf[3] = 0;
    ASSERT (sumAfterLoop (1, 1) == 9);
    ASSERT (buf[0] == 0);
    ASSERT (buf[3] == 7);
    ASSERT (sumAfterLoop (5, 1) == 10);
    ASSERT (sumAfterLoop (1, 0) == 0);
}

void
testStoreAfterLoop (void)
{
    g = 0;
    buf[1] = 0;
    storeAfterLoop (2, 0);
    ASSERT (g == 0);
    ASSERT (buf[1] == 0);
    ASSERT (buf[2] == 8);

    storeAfterLoop (2, 1);
    ASSERT (g == 9);
}
