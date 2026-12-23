/* loop-counter-width.c
   A loop counter that is wider than 16 bits gets a 16-bit type when an
   array access in the loop has the counter as its index. An array access
   outside the loop does not limit the counter.
 */

#include <testfwk.h>

#include <stdint.h>

static uint32_t buf[4];
static uint32_t g;
static uint32_t n;
static uint32_t last;

/* The loop assigns the counter to a variable that an array read before
   the loop has as its index. */
static void
variableBefore (void)
{
    last = buf[g];
    for (uint32_t i = 65530UL; i < 65540UL; i++)
        g = i;
}

/* The loop assigns the counter plus 2 to that variable. */
static void
sumBefore (void)
{
    last = buf[g];
    for (uint32_t i = 65530UL; i < 65540UL; i++)
        g = i + 2;
}

/* The loop assigns the counter to a local variable that has another
   definition, and an array read before the loop has the variable as its
   index. */
static uint32_t
localBefore (uint32_t s)
{
    uint32_t y = s;
    uint32_t x = buf[y];

    for (uint32_t i = 65530UL; i < 65540UL; i++)
        y = i;
    return x + y;
}

/* A parameter is the index of an array read and then the counter. */
static void
counterBefore (uint32_t i)
{
    last = buf[i];
    for (; i < 65539UL; i++)
        n++;
}

/* The loop assigns the counter to a local variable, and an array read
   after the loop has the variable as its index. The call does not
   execute the read. */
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

/* A store in the loop has the counter as its index. */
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
