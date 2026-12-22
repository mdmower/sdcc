/* bug-4291.c
   A constant floating-point comparison selected the true branch incorrectly.
   In a condition, a comparison of a literal with 0 becomes the logical
   negation of the literal, and that negation read a floating-point or
   _BitInt literal as an int.
 */

#include <testfwk.h>

#define SCALE 2.0f

static float f(void)
{
    return 0.25f == 0.0f ? 8.0f : 0.0f;
}

static unsigned char macroIsZero(void)
{
    return SCALE == 0 ? 1 : 0;
}

static unsigned char zeroOnLeft(void)
{
    return 0.0f == 4.0f ? 1 : 0;
}

static unsigned char zeroIsZero(void)
{
    return 0.0f == 0 ? 1 : 0;
}

static unsigned char notFloat(void)
{
    return !2.0f;
}

static unsigned char notDouble(void)
{
    return !0.5;
}

static unsigned char notFloatZero(void)
{
    return !0.0f;
}

#if defined(__SDCC) && __SDCC_BITINT_MAXWIDTH >= 40
static unsigned char bitIntIsZero(void)
{
    return (unsigned _BitInt(40))0x100000000ULL == 0 ? 1 : 0;
}

static unsigned char notUnsignedBitInt(void)
{
    return !(unsigned _BitInt(40))0x100000000ULL;
}

static unsigned char notSignedBitInt(void)
{
    return !(_BitInt(40))0x100000000LL;
}

static unsigned char notBitIntZero(void)
{
    return !(_BitInt(40))0;
}
#endif

void
testBug (void)
{
    ASSERT(f() == 0.0f);
    /* Test literal negation independently of the comparison rewrite. */
    ASSERT(!0.0f);
    ASSERT(!(-0.0f));
    ASSERT(!(!0.25f));
    ASSERT(!(!(-0.25f)));
    ASSERT(macroIsZero() == 0);
    ASSERT(zeroOnLeft() == 0);
    ASSERT(zeroIsZero() == 1);
    ASSERT(notFloat() == 0);
    ASSERT(notDouble() == 0);
    ASSERT(notFloatZero() == 1);
#if defined(__SDCC) && __SDCC_BITINT_MAXWIDTH >= 40
    ASSERT(bitIntIsZero() == 0);
    ASSERT(notUnsignedBitInt() == 0);
    ASSERT(notSignedBitInt() == 0);
    ASSERT(notBitIntZero() == 1);
#endif
}
