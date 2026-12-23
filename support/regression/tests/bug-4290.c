/* bug-4290.c
   A loop with a wide counter that is an array index and that is assigned
   to a variable stopped the compiler with an internal error.
 */

#include <testfwk.h>

#include <stdint.h>

typedef uint32_t V;
typedef uint32_t U;typedef uint32_t C;
uint32_t f(uint32_t a,uint32_t b){V x=a,y=b;V arr[4]={a,b,((V)((C)(U)a^(C)(U)b)),((V)((C)(U)a+(C)(U)b))};V *p=arr;for(V i0=0;i0<3;++i0){y=((V)(((C)(U)(i0))+((C)(U)(((V)0UL )))));x=b;}for(V i1=0;i1<3;++i1){y=p[((uint8_t)(x)&3u)];}return y;}

void
testBug (void)
{
    ASSERT (f (0x11111111UL, 0) == 0x11111111UL);
    ASSERT (f (0x11111111UL, 1) == 1);
    ASSERT (f (0x11111111UL, 2) == 0x11111113UL);
    ASSERT (f (0x11111111UL, 3) == 0x11111114UL);
}

static uint32_t buf[4];
static uint32_t last;

/* The counter is the index of a store, and it is assigned to a global
   variable. */
static void
toGlobal (void)
{
    for (uint32_t i = 0; i < 4; i++)
    {
        last = i;
        buf[i] = 1;
    }
}

/* The counter is the index of a store, and it is assigned to a local
   variable. */
static uint32_t
toLocal (void)
{
    uint32_t y = 0xa5a5a5a5;

    for (uint32_t i = 0; i < 4; i++)
    {
        y = i;
        buf[i] = 2;
    }
    return y;
}

/* The counter is the index of a store, and it is assigned to a signed
   variable. */
static int32_t
toSigned (void)
{
    int32_t y = -1;

    for (uint32_t i = 0; i < 3; i++)
    {
        y = i;
        buf[i] = 3;
    }
    return y;
}

/* A parameter is the counter and the index of a store. */
static void
fromParameter (uint32_t i)
{
    for (; i < 4; i++)
        buf[i] = 4;
}

void
testToGlobal (void)
{
    uint8_t j;

    last = 0xa5a5a5a5;
    toGlobal ();
    ASSERT (last == 3);
    for (j = 0; j < 4; j++)
        ASSERT (buf[j] == 1);
}

void
testToLocal (void)
{
    uint8_t j;

    ASSERT (toLocal () == 3);
    for (j = 0; j < 4; j++)
        ASSERT (buf[j] == 2);
}

void
testToSigned (void)
{
    buf[3] = 9;
    ASSERT (toSigned () == 2);
    ASSERT (buf[0] == 3);
    ASSERT (buf[1] == 3);
    ASSERT (buf[2] == 3);
    ASSERT (buf[3] == 9);
}

void
testFromParameter (void)
{
    buf[0] = 9;
    fromParameter (1);
    ASSERT (buf[0] == 9);
    ASSERT (buf[1] == 4);
    ASSERT (buf[2] == 4);
    ASSERT (buf[3] == 4);
}
