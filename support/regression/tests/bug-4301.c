/* bug-4301.c
   An indexed local array store was removed from a loop.
 */

#include <testfwk.h>

#include <stdint.h>

static uint32_t f(uint32_t a, uint32_t b)
{
    uint32_t p[4] = { a, b, a ^ b, a + b };
    for (uint32_t i = 0; i < 3; ++i)
        p[(uint8_t)p[2] & 3u] = i;
    return p[2];
}

void
testBug (void)
{
    ASSERT(f(2, 0) == 0);
}

static uint32_t buf[4];

/* The counter is the index and the value of the store. */
static void
indexAndValue (void)
{
    for (uint32_t i = 0; i < 4; i++)
        buf[i] = i;
}

/* The counter is the value of a store through a pointer that the loop
   does not change. */
static void
valueOnly (uint32_t *p)
{
    for (uint32_t i = 0; i < 4; i++)
        *p = i;
}

/* One store has the counter as its index, and the other store has the
   counter as its value. */
static void
twoStores (uint32_t *p)
{
    for (uint32_t i = 0; i < 3; i++)
    {
        buf[i] = 5;
        *p = i;
    }
}

static void
fill (void)
{
    uint8_t j;

    for (j = 0; j < 4; j++)
        buf[j] = 0xa5a5a5a5;
}

void
testIndexAndValue (void)
{
    uint8_t j;

    fill ();
    indexAndValue ();
    for (j = 0; j < 4; j++)
        ASSERT (buf[j] == j);
}

void
testValueOnly (void)
{
    fill ();
    valueOnly (&buf[2]);
    ASSERT (buf[2] == 3);
    ASSERT (buf[1] == 0xa5a5a5a5);
    ASSERT (buf[3] == 0xa5a5a5a5);
}

void
testTwoStores (void)
{
    fill ();
    twoStores (&buf[3]);
    ASSERT (buf[0] == 5);
    ASSERT (buf[1] == 5);
    ASSERT (buf[2] == 5);
    ASSERT (buf[3] == 2);
}
