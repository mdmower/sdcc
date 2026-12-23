/* loop-counter-first-value.c
   Check that a loop counter wider than 16 bits is narrowed to 16 bits
   only when its initial value is known to fit below 65536, so counters
   starting at 65536 or more keep their full width in loop comparisons
   and subsequent uses.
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

/* Counter starts from a 32-bit function parameter. */
static void
fromParameter (uint32_t i)
{
    for (; i < 4; i++)
        buf[i] = 0;
}

/* Counter starts from a global variable and is read after the loop. */
static void
fromVariable (void)
{
    uint32_t i;

    for (i = first; i < 4; i++)
        buf[i] = 0;
    last = i;
}

/* Counter starts at 65536 and indexes buf through a 16-bit cast. */
static void
fromConstant (void)
{
    for (uint32_t i = 65536UL; i < 65540UL; i++)
        buf[(uint16_t) i] = i;
}

/* Counters start from uint8_t and uint16_t parameters, both below 65536. */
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
