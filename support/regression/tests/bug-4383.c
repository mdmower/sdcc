/** bug-4383.c
    Case values and case ranges whose values need more than 32 bits, or
    whose bounds are on both sides of 0x80000000. Switch statements with
    eight or more consecutive case values that the type of the condition
    does not have, or has as values below 0 of a bit-field.
 */

#include <testfwk.h>

#include <stdbool.h>
#include <stdint.h>

#ifdef __SDCC
_Pragma("save")
// case range expressions are a C2y feature
_Pragma("std_c2y")
// comparisons with case values that the type of the condition does not have
#pragma disable_warning 94
#pragma disable_warning 110
#pragma disable_warning 126
#endif

#ifndef __SDCC_pdk14 // Lack of memory

#define CASES8(v) \
  case (v): return 1; case (v) + 1: return 2; case (v) + 2: return 3; case (v) + 3: return 4; \
  case (v) + 4: return 5; case (v) + 5: return 6; case (v) + 6: return 7; case (v) + 7: return 8;

struct bf
{
  unsigned int u3 : 3;
  signed int s4 : 4;
  signed int s5 : 5;
  signed int s12 : 12;
};

struct bf bf;
bool b;

/* All case values are above the values of the type */
static unsigned char
aboveChar (unsigned char c)
{
  switch (c)
    {
    CASES8 (300)
    }
  return 0;
}

static unsigned char
aboveBool (void)
{
  switch (b)
    {
    CASES8 (100)
    }
  return 0;
}

static unsigned char
aboveField (void)
{
  switch (bf.u3)
    {
    CASES8 (8)
    }
  return 0;
}

/* All case values are below the values of the type */
static unsigned char
belowField (void)
{
  switch (bf.s4)
    {
    CASES8 (-20)
    }
  return 0;
}

/* Values below 0 of a signed bit-field */
static unsigned char
field4 (void)
{
  switch (bf.s4)
    {
    CASES8 (-10)
    }
  return 0;
}

static unsigned char
field5Low (void)
{
  switch (bf.s5)
    {
    CASES8 (-16)
    }
  return 0;
}

static unsigned char
field5 (void)
{
  switch (bf.s5)
    {
    CASES8 (-3)
    }
  return 0;
}

static unsigned char
field12 (void)
{
  switch (bf.s12)
    {
    CASES8 (-2048)
    }
  return 0;
}

/* The lowest case value has an unsigned type, and the condition a signed type */
static unsigned char
unsignedZero (int i)
{
  switch (i)
    {
    case 0u: return 1; case 1: return 2; case 2: return 3; case 3: return 4;
    case 4: return 5; case 5: return 6; case 6: return 7; case 7: return 8;
    }
  return 0;
}

/* Case values below 0 for an unsigned condition */
static unsigned char
belowZero (unsigned int u)
{
  switch (u)
    {
    CASES8 (-4)
    }
  return 0;
}

#endif

// case range expressions were originally a GNU extension => test GNU-like host compilers, too
#if (defined(__SDCC) || defined(__GNUC__)) && !defined(__SDCC_pdk14) // Lack of memory

unsigned long long u;
long long s;
unsigned long w;
int32_t s32;
uint32_t u32;

/* Two case values with equal low 32 bits */
static unsigned char
low32 (void)
{
  switch (u)
    {
    case 0x100000000ULL:
      return 1;
    case 0ULL:
      return 2;
    case 0xffffffff00000000ULL:
      return 3;
    default:
      return 0;
    }
}

/* A range above 32 bits, and a range across 0x8000000000000000 */
static unsigned char
range64 (void)
{
  switch (u)
    {
    case 0x100000000ULL ... 0x100000003ULL:
      return 1;
    case 0x7ffffffffffffffeULL ... 0x8000000000000001ULL:
      return 2;
    case 5:
      return 3;
    case 0xffffffffffffffffULL:
      return 4;
    default:
      return 0;
    }
}

static unsigned char
signed64 (void)
{
  switch (s)
    {
    case -0x100000000LL:
      return 1;
    case 0x7fffffffffffffffLL:
      return 2;
    case -1:
      return 3;
    case 0x200000000LL ... 0x2ffffffffLL:
      return 4;
    case -0x7fffffffffffffffLL - 1 ... -0x7ffffffffffffffeLL:
      return 5;
    default:
      return 0;
    }
}

/* A range across 0x80000000, and a range that ends at the highest value */
static unsigned char
range32 (void)
{
  switch (w)
    {
    case 0x7ffffff0UL ... 0x80000010UL:
      return 1;
    case 0xfffffff0UL ... 0xffffffffUL:
      return 2;
    default:
      return 0;
    }
}

/* Bounds above the highest value of a signed condition of 32 bits. The
   conversion to the type of the condition makes them negative */
static unsigned char
unsignedBounds (void)
{
  switch (s32)
    {
    case 0x80000000 ... 0x80000010:
      return 1;
    case 0xfffffff0 ... 0xfffffffe:
      return 2;
    default:
      return 0;
    }
}

/* One bound above the highest value of a signed condition of 32 bits, and
   the other bound is not converted */
static unsigned char
signedBounds (void)
{
  switch (s32)
    {
    case 0xfffffff0 ... 5:
      return 1;
    case -100 ... 0xffffffa0:
      return 2;
    default:
      return 0;
    }
}

/* One bound below 0 with an unsigned condition of 32 bits. The conversion
   to the type of the condition puts this bound above 0x7fffffff */
static unsigned char
convertedBounds (void)
{
  switch (u32)
    {
    case -100 ... 0xffffffa0:
      return 1;
    case 0xfffffff0 ... -1:
      return 2;
    default:
      return 0;
    }
}

/* The condition is a constant */
static unsigned char
constant64 (void)
{
  switch (0x100000005ULL)
    {
    case 5:
      return 1;
    case 1 ... 4:
      return 2;
    case 0x100000001ULL ... 0x100000009ULL:
      return 3;
    default:
      return 0;
    }
}

/* The conversion to the type of the condition makes the values equal */
static unsigned char
constantConverted (void)
{
  unsigned char r = 0;

  switch ((unsigned long) -1)
    {
    case -1:
      r |= 1;
    }
  switch (-1LL)
    {
    case 0xfffffffffffffffeULL ... 0xffffffffffffffffULL:
      r |= 2;
    }
  switch (0x7fffffffffffffffLL)
    {
    case -1:
      r |= 4;
    }
  return r;
}

#endif

void
testLow32 (void)
{
#if (defined(__SDCC) || defined(__GNUC__)) && !defined(__SDCC_pdk14)
  u = 0;
  ASSERT (low32 () == 2);
  u = 0x100000000ULL;
  ASSERT (low32 () == 1);
  u = 0xffffffff00000000ULL;
  ASSERT (low32 () == 3);
  u = 0x200000000ULL;
  ASSERT (low32 () == 0);
  u = 1;
  ASSERT (low32 () == 0);
#endif
}

void
testRange64 (void)
{
#if (defined(__SDCC) || defined(__GNUC__)) && !defined(__SDCC_pdk14)
  u = 0;
  ASSERT (range64 () == 0);
  u = 3;
  ASSERT (range64 () == 0);
  u = 5;
  ASSERT (range64 () == 3);
  u = 0xffffffffULL;
  ASSERT (range64 () == 0);
  u = 0x100000000ULL;
  ASSERT (range64 () == 1);
  u = 0x100000003ULL;
  ASSERT (range64 () == 1);
  u = 0x100000004ULL;
  ASSERT (range64 () == 0);
  u = 0x7ffffffffffffffdULL;
  ASSERT (range64 () == 0);
  u = 0x7ffffffffffffffeULL;
  ASSERT (range64 () == 2);
  u = 0x8000000000000000ULL;
  ASSERT (range64 () == 2);
  u = 0x8000000000000001ULL;
  ASSERT (range64 () == 2);
  u = 0x8000000000000002ULL;
  ASSERT (range64 () == 0);
  u = 0xffffffffffffffffULL;
  ASSERT (range64 () == 4);
#endif
}

void
testSigned64 (void)
{
#if (defined(__SDCC) || defined(__GNUC__)) && !defined(__SDCC_pdk14)
  s = -0x100000000LL;
  ASSERT (signed64 () == 1);
  s = 0x7fffffffffffffffLL;
  ASSERT (signed64 () == 2);
  s = -1;
  ASSERT (signed64 () == 3);
  s = 0xffffffffLL;
  ASSERT (signed64 () == 0);
  s = 0;
  ASSERT (signed64 () == 0);
  s = 0x1ffffffffLL;
  ASSERT (signed64 () == 0);
  s = 0x200000000LL;
  ASSERT (signed64 () == 4);
  s = 0x2ffffffffLL;
  ASSERT (signed64 () == 4);
  s = 0x300000000LL;
  ASSERT (signed64 () == 0);
  s = -0x7fffffffffffffffLL - 1;
  ASSERT (signed64 () == 5);
  s = -0x7ffffffffffffffeLL;
  ASSERT (signed64 () == 5);
  s = -0x7ffffffffffffffdLL;
  ASSERT (signed64 () == 0);
#endif
}

void
testRange32 (void)
{
#if (defined(__SDCC) || defined(__GNUC__)) && !defined(__SDCC_pdk14)
  w = 0x7fffffefUL;
  ASSERT (range32 () == 0);
  w = 0x7ffffff0UL;
  ASSERT (range32 () == 1);
  w = 0x80000000UL;
  ASSERT (range32 () == 1);
  w = 0x80000010UL;
  ASSERT (range32 () == 1);
  w = 0x80000011UL;
  ASSERT (range32 () == 0);
  w = 0;
  ASSERT (range32 () == 0);
  w = 0xffffffefUL;
  ASSERT (range32 () == 0);
  w = 0xfffffff0UL;
  ASSERT (range32 () == 2);
  w = 0xffffffffUL;
  ASSERT (range32 () == 2);

  s32 = -2147483647 - 1;
  ASSERT (unsignedBounds () == 1);
  s32 = -2147483632;
  ASSERT (unsignedBounds () == 1);
  s32 = -2147483631;
  ASSERT (unsignedBounds () == 0);
  s32 = -17;
  ASSERT (unsignedBounds () == 0);
  s32 = -16;
  ASSERT (unsignedBounds () == 2);
  s32 = -2;
  ASSERT (unsignedBounds () == 2);
  s32 = -1;
  ASSERT (unsignedBounds () == 0);
  s32 = 0;
  ASSERT (unsignedBounds () == 0);

  s32 = -17;
  ASSERT (signedBounds () == 0);
  s32 = -16;
  ASSERT (signedBounds () == 1);
  s32 = -1;
  ASSERT (signedBounds () == 1);
  s32 = 0;
  ASSERT (signedBounds () == 1);
  s32 = 5;
  ASSERT (signedBounds () == 1);
  s32 = 6;
  ASSERT (signedBounds () == 0);
  s32 = -101;
  ASSERT (signedBounds () == 0);
  s32 = -100;
  ASSERT (signedBounds () == 2);
  s32 = -96;
  ASSERT (signedBounds () == 2);
  s32 = -95;
  ASSERT (signedBounds () == 0);
  s32 = 2147483647;
  ASSERT (signedBounds () == 0);
  s32 = -2147483647 - 1;
  ASSERT (signedBounds () == 0);

  u32 = 0xffffff9bUL;
  ASSERT (convertedBounds () == 0);
  u32 = 0xffffff9cUL;
  ASSERT (convertedBounds () == 1);
  u32 = 0xffffffa0UL;
  ASSERT (convertedBounds () == 1);
  u32 = 0xffffffa1UL;
  ASSERT (convertedBounds () == 0);
  u32 = 0xffffffefUL;
  ASSERT (convertedBounds () == 0);
  u32 = 0xfffffff0UL;
  ASSERT (convertedBounds () == 2);
  u32 = 0xffffffffUL;
  ASSERT (convertedBounds () == 2);
  u32 = 0;
  ASSERT (convertedBounds () == 0);
  u32 = 5;
  ASSERT (convertedBounds () == 0);
#endif
}

void
testConstant64 (void)
{
#if (defined(__SDCC) || defined(__GNUC__)) && !defined(__SDCC_pdk14)
  ASSERT (constant64 () == 3);
  ASSERT (constantConverted () == 3);
#endif
}

void
testAbove (void)
{
#ifndef __SDCC_pdk14
  signed char i;

  ASSERT (aboveChar (0) == 0);
  ASSERT (aboveChar (44) == 0);
  ASSERT (aboveChar (51) == 0);
  ASSERT (aboveChar (255) == 0);
  b = false;
  ASSERT (aboveBool () == 0);
  b = true;
  ASSERT (aboveBool () == 0);
  for (i = 0; i < 8; i++)
    {
      bf.u3 = i;
      ASSERT (aboveField () == 0);
    }
  for (i = -8; i < 8; i++)
    {
      bf.s4 = i;
      ASSERT (belowField () == 0);
    }
#endif
}

void
testField (void)
{
#ifndef __SDCC_pdk14
  signed char i;

  for (i = -8; i < 8; i++)
    {
      bf.s4 = i;
      ASSERT (field4 () == (i <= -3 ? i + 11 : 0));
    }
  for (i = -16; i < 16; i++)
    {
      bf.s5 = i;
      ASSERT (field5Low () == (i <= -9 ? i + 17 : 0));
      ASSERT (field5 () == (i >= -3 && i <= 4 ? i + 4 : 0));
    }
  bf.s12 = -2048;
  ASSERT (field12 () == 1);
  bf.s12 = -2041;
  ASSERT (field12 () == 8);
  bf.s12 = -2040;
  ASSERT (field12 () == 0);
  bf.s12 = 0;
  ASSERT (field12 () == 0);
  bf.s12 = 2047;
  ASSERT (field12 () == 0);
#endif
}

void
testSign (void)
{
#ifndef __SDCC_pdk14
  ASSERT (unsignedZero (0) == 1);
  ASSERT (unsignedZero (7) == 8);
  ASSERT (unsignedZero (8) == 0);
  ASSERT (unsignedZero (-1) == 0);
  ASSERT (unsignedZero (-255) == 0);
  ASSERT (unsignedZero (-256) == 0);
  ASSERT (belowZero (0) == 5);
  ASSERT (belowZero (3) == 8);
  ASSERT (belowZero (4) == 0);
  ASSERT (belowZero (-4) == 1);
  ASSERT (belowZero (-1) == 4);
  ASSERT (belowZero (-5) == 0);
#endif
}

#ifdef __SDCC
_Pragma("restore")
#endif
