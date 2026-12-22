/* bug-4282.c
   Constant propagation miscompiled a shifted constant and its addition.
   Additional tests cover left-shift range computation for shifts that
   overflow the result type and for one whose result fits in the type.
 */

#include <testfwk.h>

#include <stdint.h>

#pragma disable_warning 85

static uint16_t f(uint16_t a, uint16_t b)
{
    uint16_t x = 0x8100u;
    return (uint16_t)((uint16_t)((uint32_t)x << (x & 15u)) + x);
}

/* Shift of 0xd9b7 (even a) or 0xd9b8 (odd a) yields x = 0xc000 or 0. */
static uint16_t shift16(uint16_t a, uint16_t b)
{
    uint16_t x = (uint16_t)(22968u ^ (uint16_t)(1u & a));
    x = (uint16_t)((uint32_t)((uint16_t)(x + 32767u)) << 14);
    return (x >= a) ? b : a;
}

/* Unsigned 8-bit shift of x in 1 to 200; y wraps to 0 when x is 128. */
static uint8_t shift8(uint8_t a)
{
    uint8_t x = (uint8_t)(a % 200u + 1u);
    uint8_t y = (uint8_t)(x << 1);
    return (y >= 2u) ? 1u : 0u;
}

/* Signed 16-bit shift of x in 1 to 20000; y is negative for x >= 16384. */
static uint8_t shift16Signed(uint16_t a)
{
    int16_t x = (int16_t)(a % 20000u + 1u);
    int16_t y = (int16_t)((int32_t)x << 1);
    return (y >= 2) ? 1u : 0u;
}

/* Unsigned 8-bit shift of x = 4 or 5 yields 0x40 or 0x50 without overflow. */
static uint8_t shift8InRange(uint8_t a)
{
    uint8_t x = (uint8_t)((a & 1u) + 4u);
    uint8_t y = (uint8_t)(x << 4);
    return (y >= 0x50u) ? 1u : 0u;
}

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(0, 0) == 0x0200u);
#endif
}

void
testShift (void)
{
    ASSERT(shift16(0x0000u, 0x0005u) == 0x0005u);
    ASSERT(shift16(0x0001u, 0x8000u) == 0x0001u);
    ASSERT(shift16(0x0002u, 0x0007u) == 0x0007u);
    ASSERT(shift16(0x0003u, 0x0007u) == 0x0003u);
    ASSERT(shift16(0xc000u, 0x0004u) == 0x0004u);
    ASSERT(shift16(0xc001u, 0x0009u) == 0xc001u);
    ASSERT(shift16(0xc002u, 0x0009u) == 0xc002u);
    ASSERT(shift16(0xfffeu, 0x0004u) == 0xfffeu);

    ASSERT(shift8(0) == 1);
    ASSERT(shift8(126) == 1);
    ASSERT(shift8(127) == 0);
    ASSERT(shift8(128) == 1);
    ASSERT(shift8(199) == 1);

    ASSERT(shift16Signed(0) == 1);
    ASSERT(shift16Signed(16382) == 1);
    ASSERT(shift16Signed(16383) == 0);
    ASSERT(shift16Signed(19999) == 0);

    ASSERT(shift8InRange(0) == 0);
    ASSERT(shift8InRange(1) == 1);
}
