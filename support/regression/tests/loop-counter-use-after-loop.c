/* loop-counter-use-after-loop.c
   A loop counter that is wider than 16 bits gets a 16-bit type, and each
   other use of the counter gets a conversion to the wide type before it.
   Such a use can be the first operation of a block after the loop.
 */

#include <testfwk.h>

#include <stdint.h>

static uint32_t buf[4];
static uint32_t g;

/* The sum with the counter is the first operation after the test of c. */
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

/* The sum is assigned to a variable. */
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
