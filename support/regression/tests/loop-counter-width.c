/* loop-counter-width.c
   Check that wide unsigned loop counters are not narrowed to 16 bits
   because of array accesses outside the loop, and that an in-loop
   array store with a wide counter still produces the expected results.
 */

#include <testfwk.h>

#include <stdint.h>

static uint32_t buf[4];
static uint32_t g;
static uint32_t n;
static uint32_t last;

/* Loop assigns the counter to g, which indexes buf before the loop. */
static void
variableBefore (void)
{
    last = buf[g];
    for (uint32_t i = 65530UL; i < 65540UL; i++)
        g = i;
}

/* Loop assigns counter + 2 to g, which indexes buf before the loop. */
static void
sumBefore (void)
{
    last = buf[g];
    for (uint32_t i = 65530UL; i < 65540UL; i++)
        g = i + 2;
}

/* Local y indexes buf from a prior definition, then receives the counter. */
static uint32_t
localBefore (uint32_t s)
{
    uint32_t y = s;
    uint32_t x = buf[y];

    for (uint32_t i = 65530UL; i < 65540UL; i++)
        y = i;
    return x + y;
}

/* Parameter i indexes buf before serving as the loop counter. */
static void
counterBefore (uint32_t i)
{
    last = buf[i];
    for (; i < 65539UL; i++)
        n++;
}

/* Counter is saved to k for a skipped conditional read after the loop. */
static uint32_t
localAfter (uint8_t c)
{
    uint32_t k;
    uint32_t x = 0;

    for (uint32_t i = 65530UL; i < 65540UL; i++)
    {
        k = i;
        n++;
    }
    if (c)
        x = buf[k];
    return x;
}

/* Counter indexes an array store inside the loop and is assigned to g. */
static void
storeInLoop (void)
{
    for (uint32_t i = 0; i < 4; i++)
    {
        g = i;
        buf[i] = i + 0x10000UL;
    }
}

void
testVariableBefore (void)
{
    buf[1] = 7;

    g = 1;
    variableBefore ();
    ASSERT (last == 7);
    ASSERT (g == 65539UL);

    g = 1;
    sumBefore ();
    ASSERT (last == 7);
    ASSERT (g == 65541UL);
}

void
testLocalBefore (void)
{
    buf[1] = 5;
    ASSERT (localBefore (1) == 65544UL);
}

void
testCounterBefore (void)
{
    buf[1] = 6;
    n = 0;
    counterBefore (1);
    ASSERT (last == 6);
    ASSERT (n == 65538UL);
}

void
testLocalAfter (void)
{
    n = 0;
    ASSERT (localAfter (0) == 0);
    ASSERT (n == 10);
}

void
testStoreInLoop (void)
{
    storeInLoop ();
    ASSERT (g == 3);
    ASSERT (buf[0] == 0x10000UL);
    ASSERT (buf[3] == 0x10003UL);
}
