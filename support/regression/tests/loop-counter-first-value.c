/* loop-counter-first-value.c
   A loop counter that is wider than 16 bits gets a 16-bit type only when
   its first value is known to be below 65536. With a first value of 65536
   or more, the comparison of the wide values decides whether the loop
   executes.
 */

#include <testfwk.h>

#include <stdint.h>

#define UNCHANGED 0xa5a5a5a5UL

static uint32_t buf[4];
static uint32_t first;
static uint32_t last;

static void
fill (void)
{
    for (uint8_t k = 0; k < 4; k++)
        buf[k] = UNCHANGED;
}

/* A parameter is the first value of the counter. */
static void
fromParameter (uint32_t i)
{
    for (; i < 4; i++)
        buf[i] = 0;
}

/* A variable is the first value, and an assignment after the loop reads
   the counter. */
static void
fromVariable (void)
{
    uint32_t i;

    for (i = first; i < 4; i++)
        buf[i] = 0;
    last = i;
}

/* A constant above 65535 is the first value, and the index of the store
   is the counter converted to 16 bits. */
static void
fromConstant (void)
{
    for (uint32_t i = 65536UL; i < 65540UL; i++)
        buf[(uint16_t) i] = i;
}

/* The first values are converted from an unsigned 8-bit type and from an
   unsigned 16-bit type. Each value of these types is below 65536. */
static void
fromNarrowType (uint8_t a, uint16_t b)
{
    for (uint32_t i = a; i < 4; i++)
        buf[i] = 1;
    for (uint32_t i = b; i < 4; i++)
        buf[i] = 2;
}

void
testFromParameter (void)
{
    fill ();
    fromParameter (65537UL);
    ASSERT (buf[1] == UNCHANGED);
    ASSERT (buf[3] == UNCHANGED);

    fromParameter (2);
    ASSERT (buf[1] == UNCHANGED);
    ASSERT (buf[2] == 0);
    ASSERT (buf[3] == 0);
}

void
testFromVariable (void)
{
    fill ();
    first = 65537UL;
    fromVariable ();
    ASSERT (buf[1] == UNCHANGED);
    ASSERT (last == 65537UL);

    first = 3;
    fromVariable ();
    ASSERT (buf[2] == UNCHANGED);
    ASSERT (buf[3] == 0);
    ASSERT (last == 4);
}

void
testFromConstant (void)
{
    fill ();
    fromConstant ();
    ASSERT (buf[0] == 65536UL);
    ASSERT (buf[3] == 65539UL);
}

void
testFromNarrowType (void)
{
    fill ();
    fromNarrowType (2, 3);
    ASSERT (buf[1] == UNCHANGED);
    ASSERT (buf[2] == 1);
    ASSERT (buf[3] == 2);
}
