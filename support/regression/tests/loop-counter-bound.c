/* loop-counter-bound.c
   A loop counter that is wider than 16 bits gets a 16-bit type only when
   the loop limits the counter to 16 bits. The bound has to be known to be
   below 65536, and the increment has to be in the loop body.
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

/* The bound is a constant above 65535. The sum of the counter and the
   offset wraps, and it is an index from 0 to 9. */
static void
constantBound (uint8_t *p)
{
    for (uint32_t i = 65530UL; i < 65540UL; i++)
        p[i + offset] = 1;
}

/* The bound is a 32-bit parameter, and the first value is converted from
   an unsigned 16-bit type. */
static void
variableBound (uint8_t *p, uint16_t first, uint32_t n)
{
    for (uint32_t i = first; i < n; i++)
        p[i + offset] = 2;
}

/* The loop body changes the variable that is the bound. */
static void
boundChanges (void)
{
    for (uint32_t i = 0; i < bound; i++)
    {
        buf[i] = 3;
        bound = 3;
    }
}

/* The loop does not have an increment, and the increment of the counter
   is after the loop. The call does not execute the loop. */
static void
incrementAfterLoop (uint16_t first)
{
    uint32_t i;

    for (i = first; i < 4; )
        buf[i] = 4;
    i++;
    last = i;
}

/* The bound is converted from an unsigned 16-bit type. Each value of this
   type is below 65536. */
static void
narrowBound (uint16_t n)
{
    for (uint32_t i = 0; i < n; i++)
        buf[i] = 5;
}

#ifdef __SDCC_mcs51
static uint8_t sum;
static uint32_t count;

/* The loop reads the last 16 bytes of xdata, and the bound is the end of
   the address space. */
static void
lastBytes (void)
{
    for (uint32_t a = 0xfff0UL; a < 0x10000UL; a++)
    {
        sum += *(const uint8_t __xdata *) a;
        count++;
    }
}

/* The loop reads the same bytes through a pointer to address 0, and the
   bound is a 32-bit parameter. */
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
