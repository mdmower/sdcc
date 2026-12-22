/* bug-4288.c
   optimizeOpWidth() gave the result of a cast a narrower type and left the
   wide type in the cast's left operand, so a literal operand of the cast got
   the wide type. A multiplication with that literal stopped the compiler with
   an internal error, and a division, a remainder, and a right shift computed
   with the wide value. For mcs51, a cast to a _BitInt type kept the bits
   above the type's width.
 */

#include <testfwk.h>

#include <stdint.h>

typedef int32_t V;
typedef uint32_t U;typedef uint32_t C;
typedef int64_t W;
static V frombits(U x){return x<=2147483647L?(V)x:(V)(-1-(V)(U)~x);}
int32_t f(int32_t a,int32_t b){V y=((V)(7L));return frombits((U)((W)(frombits((U)((uint16_t)(a))))*(W)(y)));}

static uint32_t
narrowMul (uint16_t a)
{
  int32_t y = 7;

  return (uint32_t)((int64_t)a * y);
}

static uint16_t
narrowDiv (void)
{
  int16_t x = -1;

  return (uint16_t)(int32_t)x / 2;
}

static uint16_t
narrowMod (void)
{
  int16_t x = -2;

  return (uint16_t)(int32_t)x % 7;
}

static uint16_t
narrowShift (void)
{
  int16_t x = -1;

  return (uint16_t)(int32_t)x >> 1;
}

/* The cast from float stays a conversion to 32 bits. The library's conversion
   from float to a 16-bit type does not give 70000 modulo 65536. */
static uint16_t
fromFloat (void)
{
  float x = 70000.0f;

  return (uint16_t)(int32_t)x / 2;
}

static uint16_t
fromFloatArg (float x)
{
  return (uint16_t)(int32_t)x;
}

#ifdef __SDCC
static unsigned _BitInt(7)
toBitInt (unsigned char x)
{
  return (unsigned _BitInt(7))(unsigned int)x;
}
#endif

void
testBug (void)
{
  ASSERT (f (0, 0) == 0);
  ASSERT (f (0x00011234L, 5) == 0x7f6cL);
  ASSERT (f (-1, 0) == 458745L);

  ASSERT (narrowMul (0x1234) == 0x7f6cUL);
  ASSERT (narrowMul (0xffff) == 458745UL);

  ASSERT (narrowDiv () == 0x7fff);
  ASSERT (narrowMod () == 0);
  ASSERT (narrowShift () == 0x7fff);

  ASSERT (fromFloat () == 2232);
  ASSERT (fromFloatArg (70000.0f) == 4464);
  ASSERT (fromFloatArg (-2.0f) == 0xfffe);

#ifdef __SDCC
  ASSERT (toBitInt (0xff) == 0x7f);
#endif
}
