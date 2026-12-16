/* union-bitfield-init.c
   Initialization of unions containing bit-fields, including direct
   bit-field and _Bool bit-field members, members following an unnamed
   bit-field, and bit-fields inside anonymous struct alternatives.

   The const objects are emitted as static data, and the non-const
   file-scope objects are emitted as data or initialized by code
   depending on the port and memory model.
 */

#include <testfwk.h>

/* An anonymous struct of three bit-fields is the second union member. */
union k
{
  unsigned char raw;
  struct
  {
    unsigned char b0 : 1;
    unsigned char b1 : 3;
    unsigned char b2 : 4;
  };
};

/* Nine one-bit fields span two bytes inside an anonymous struct. */
union kc
{
  unsigned int raw;
  struct
  {
    unsigned char f0 : 1;
    unsigned char f1 : 1;
    unsigned char f2 : 1;
    unsigned char f3 : 1;
    unsigned char f4 : 1;
    unsigned char f5 : 1;
    unsigned char f6 : 1;
    unsigned char f7 : 1;
    unsigned char f8 : 1;
  };
};

/* Bit-field lo is 12 bits wide, spanning more than one byte. */
union wd
{
  unsigned int raw;
  struct
  {
    unsigned int lo : 12;
    unsigned int hi : 4;
  };
};

/* Bit-field f is declared directly as a union member. */
union d
{
  unsigned char raw;
  unsigned char f : 3;
};

/* A _Bool bit-field is declared directly as a union member. */
union db
{
  unsigned char raw;
  _Bool b : 1;
};

/* An anonymous union sits between struct members p and q. */
struct w
{
  unsigned char p;
  union
  {
    unsigned char raw;
    struct
    {
      unsigned char b0 : 1;
      unsigned char b1 : 7;
    };
  };
  unsigned char q;
};

/* Both union members are anonymous structs, with bit-fields in the second. */
union fs
{
  struct
  {
    unsigned char x, y;
  };
  struct
  {
    unsigned char b0 : 1;
    unsigned char b1 : 7;
    unsigned char c;
  };
};

/* An unnamed bit-field precedes member b in an anonymous struct. */
union v
{
  unsigned long raw;
  struct
  {
    unsigned char a;
    unsigned char : 8;
    unsigned char b;
    unsigned char c;
  };
};

/* A zero-width bit-field precedes bit-field b in an anonymous struct. */
union z
{
  unsigned int raw;
  struct
  {
    unsigned char a : 3;
    unsigned char : 0;
    unsigned char b : 2;
  };
};

/* Direct union members a and b follow an unnamed bit-field. */
union lu
{
  unsigned char : 4;
  unsigned char a;
  unsigned int b;
};

const union k ck1 = {.b1 = 3};
const union k ck2 = {.b0 = 1, .b2 = 5};
const union k ck3[2] = {{.b2 = 5}, {.b1 = 3}};
const union kc cc1 = {.f7 = 1};
const union kc cc2 = {.f1 = 1, .f7 = 1, .f8 = 1};
const union wd cd1 = {.hi = 5};
const union wd cd2 = {.lo = 0xabc, .hi = 5};
const union d ce1 = {.f = 5};
/* A nonzero initializer must convert to 1 in a _Bool bit-field. */
const union db cb1 = {.b = 2};
const struct w cw1 = {.b1 = 3};
const struct w cw2 = {1, .b0 = 1, .b1 = 5, 9};
const union fs cf1 = {.b1 = 3, .c = 4};
const union v cv1 = {.b = 2};
const union z cz1 = {.b = 3};
const union z cz2 = {.a = 5, .b = 3};
const union lu cl1 = {.b = 0x1234};
const union lu cl2 = {.a = 0x12};
const union lu cl3 = {0x56};

union k gk1 = {.b1 = 3};
union kc gc2 = {.f1 = 1, .f7 = 1, .f8 = 1};
struct w gw2 = {1, .b0 = 1, .b1 = 5, 9};

void
testConst (void)
{
  ASSERT (ck1.b0 == 0 && ck1.b1 == 3 && ck1.b2 == 0);
  ASSERT (ck2.b0 == 1 && ck2.b1 == 0 && ck2.b2 == 5);
  ASSERT (ck3[0].b0 == 0 && ck3[0].b1 == 0 && ck3[0].b2 == 5);
  ASSERT (ck3[1].b0 == 0 && ck3[1].b1 == 3 && ck3[1].b2 == 0);

  ASSERT (cc1.f0 == 0 && cc1.f6 == 0 && cc1.f7 == 1 && cc1.f8 == 0);
  ASSERT (cc2.f0 == 0 && cc2.f1 == 1 && cc2.f7 == 1 && cc2.f8 == 1);

  ASSERT (cd1.lo == 0 && cd1.hi == 5);
  ASSERT (cd2.lo == 0xabc && cd2.hi == 5);

  ASSERT (ce1.f == 5);
  ASSERT (cb1.b);
}

void
testConstStruct (void)
{
  ASSERT (cw1.p == 0 && cw1.b0 == 0 && cw1.b1 == 3 && cw1.q == 0);
  ASSERT (cw2.p == 1 && cw2.b0 == 1 && cw2.b1 == 5 && cw2.q == 9);

  ASSERT (cf1.b0 == 0 && cf1.b1 == 3 && cf1.c == 4);
}

void
testConstUnnamed (void)
{
  ASSERT (cv1.a == 0 && cv1.b == 2 && cv1.c == 0);

  ASSERT (cz1.a == 0 && cz1.b == 3);
  ASSERT (cz2.a == 5 && cz2.b == 3);

  ASSERT (cl1.b == 0x1234);
  ASSERT (cl2.a == 0x12);
  ASSERT (cl3.a == 0x56);
}

void
testGlobal (void)
{
  ASSERT (gk1.b0 == 0 && gk1.b1 == 3 && gk1.b2 == 0);
  ASSERT (gc2.f0 == 0 && gc2.f1 == 1 && gc2.f7 == 1 && gc2.f8 == 1);
  ASSERT (gw2.p == 1 && gw2.b0 == 1 && gw2.b1 == 5 && gw2.q == 9);
}

void
testStatic (void)
{
  static const union k sk1 = {.b0 = 1, .b2 = 5};

  ASSERT (sk1.b0 == 1 && sk1.b1 == 0 && sk1.b2 == 5);
}
