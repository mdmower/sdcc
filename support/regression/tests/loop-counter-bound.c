/* loop-counter-bound.c
   Tests that narrowing a wide loop counter requires a loop bound
   known to be below 65536 and an increment inside the loop body.
 */

#include <testfwk.h>

#include <stdint.h>

#define UNCHANGED 0xa5

static uint8_t buf[10];
static uint32_t offset;
static uint32_t bound;
static uint32_t last;

static void
fill (void)
{
    for (uint8_t k = 0; k < 10; k++)
        buf[k] = UNCHANGED;
}

/* Constant bound above 65535 with an index offset wrapping to 0..9. */
static void
constantBound (uint8_t *p)
{
    for (uint32_t i = 65530UL; i < 65540UL; i++)
        p[i + offset] = 1;
}

/* Wide uint32_t parameter bound with a uint16_t initial value. */
static void
variableBound (uint8_t *p, uint16_t first, uint32_t n)
{
    for (uint32_t i = first; i < n; i++)
        p[i + offset] = 2;
}

/* Variable bound modified inside the loop body. */
static void
boundChanges (void)
{
    for (uint32_t i = 0; i < bound; i++)
    {
        buf[i] = 3;
        bound = 3;
    }
}

/* No in-body increment; counter is incremented after the skipped loop. */
static void
incrementAfterLoop (uint16_t first)
{
    uint32_t i;

    for (i = first; i < 4; )
        buf[i] = 4;
    i++;
    last = i;
}

/* Loop bound widened from uint16_t, always below 65536. */
static void
narrowBound (uint16_t n)
{
    for (uint32_t i = 0; i < n; i++)
        buf[i] = 5;
}

#ifdef __SDCC_mcs51
static uint8_t sum;
static uint32_t count;

/* Constant bound 0x10000 reading the last 16 bytes of xdata. */
static void
lastBytes (void)
{
    for (uint32_t a = 0xfff0UL; a < 0x10000UL; a++)
    {
        sum += *(const uint8_t __xdata *) a;
        count++;
    }
}

/* Last 16 xdata bytes through a pointer to address 0 with a uint32_t bound. */
static void
lastBytesOf (const uint8_t __xdata *p, uint16_t first, uint32_t n)
{
    for (uint32_t i = first; i < n; i++)
    {
        sum += p[i];
        count++;
    }
}
#endif

void
testConstantBound (void)
{
    fill ();
    offset = 0xffff0006UL;
    constantBound (buf);
    ASSERT (buf[0] == 1);
    ASSERT (buf[9] == 1);
}

void
testVariableBound (void)
{
    fill ();
    offset = 0xffff0006UL;
    variableBound (buf, 65530U, 65540UL);
    ASSERT (buf[0] == 2);
    ASSERT (buf[9] == 2);

    fill ();
    offset = 0;
    variableBound (buf, 8, 9);
    ASSERT (buf[7] == UNCHANGED);
    ASSERT (buf[8] == 2);
    ASSERT (buf[9] == UNCHANGED);
}

void
testBoundChanges (void)
{
    fill ();
    bound = 65536UL;
    boundChanges ();
    ASSERT (buf[0] == 3);
    ASSERT (buf[2] == 3);
    ASSERT (buf[3] == UNCHANGED);
}

void
testIncrementAfterLoop (void)
{
    fill ();
    incrementAfterLoop (65535U);
    ASSERT (last == 65536UL);
    ASSERT (buf[3] == UNCHANGED);
}

void
testNarrowBound (void)
{
    fill ();
    narrowBound (3);
    ASSERT (buf[2] == 5);
    ASSERT (buf[3] == UNCHANGED);
}

void
testLastBytes (void)
{
#ifdef __SDCC_mcs51
    count = 0;
    lastBytes ();
    ASSERT (count == 16);

    count = 0;
    lastBytesOf ((const uint8_t __xdata *) 0, 0xfff0U, 0x10000UL);
    ASSERT (count == 16);
#endif
}
