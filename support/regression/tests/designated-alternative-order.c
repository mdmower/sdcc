/** designated-alternative-order.c
    Initializer lists in which the order of the initializers decides what
    a union alternative gets.

    An initializer without a designator is for the member behind the one
    that the initializer ahead of it is for (C11 6.7.9p17). Behind a
    designator for a member of a later alternative, that is the next
    member of the alternative, and then the member behind the union.

    An initializer for a member of one alternative replaces the
    initializers that are ahead of it in the list for members of the
    other alternatives of the union (C11 6.7.9p19).

    Each function with an automatic object is called twice. It fills the
    object with a pattern before it returns, and the second call then
    finds the pattern in the bytes that the initialization does not write.
 */

#include <testfwk.h>
#include <string.h>

/* lo and hi are in the bytes of raw */
union word
{
  unsigned int raw;
  struct
  {
    unsigned char lo, hi;
  };
};

struct pair
{
  unsigned char p;
  union
  {
    unsigned int raw;
    struct
    {
      unsigned char lo, hi;
    };
  };
  unsigned char q;
};

/* where int has 2 bytes, c is behind the last byte of i */
struct triple
{
  unsigned char p;
  union
  {
    unsigned int i;
    struct
    {
      unsigned char a, b, c;
    };
  };
  unsigned char q;
};

/* three alternatives */
struct three
{
  unsigned char n;
  union
  {
    unsigned char a;
    struct
    {
      unsigned char b, c;
    };
    struct
    {
      unsigned char d, e, f;
    };
  };
  unsigned char z;
};

/* the second alternative has an anonymous struct and an anonymous union */
union nested
{
  unsigned long l;
  struct
  {
    unsigned char b;
    struct
    {
      unsigned char c, d;
    };
    union
    {
      unsigned char e;
      unsigned char f;
    };
  };
};

union arrays
{
  unsigned char s[4];
  struct
  {
    unsigned char x[2];
    unsigned char y[2];
  };
};

/* a union without an anonymous member */
union plain
{
  unsigned int raw;
  unsigned char c;
};

/* In the mcs51 small and medium models, code initializes the objects that
   are not const. */
union word gwordLo = {.lo = 0x34, 0x12};
const union word cwordLo = {.lo = 0x34, 0x12};
struct pair gpairLo = {1, .lo = 0x34, 0x12, 9};
const struct triple ctripleB = {1, .b = 3, 4, 5};
const union nested cnestedC = {.c = 2, 3, 4};
const union arrays carraysX = {.x = {1, 2}, {3, 4}};

union word gwordRawLo = {.raw = 0x0101, .lo = 2};
const union word cwordRawLo = {.raw = 0x0101, .lo = 2};
const struct pair cpairHiRaw = {1, .hi = 0x56, .raw = 0x1234, 9};
struct pair gpairRawHi = {1, .raw = 0x1234, .hi = 0x56, 9};
const struct three cthreeDB = {.d = 1, .b = 2};
/* 4 is for e and replaces the initializer for f */
const union nested cnestedFB = {.f = 5, .b = 1, 2, 3, 4};
union plain gplainRawC = {.raw = 0x0101, .c = 2};
const union plain cplainRawC = {.raw = 0x0101, .c = 2};
const union plain cplainFirstC = {0x0101, .c = 2};
const union plain cplainCRaw = {.c = 2, .raw = 0x0101};

void
testFollow (void)
{
  ASSERT (gwordLo.lo == 0x34);
  ASSERT (gwordLo.hi == 0x12);
  ASSERT (cwordLo.lo == 0x34);
  ASSERT (cwordLo.hi == 0x12);

  ASSERT (gpairLo.p == 1);
  ASSERT (gpairLo.lo == 0x34);
  ASSERT (gpairLo.hi == 0x12);
  ASSERT (gpairLo.q == 9);

  ASSERT (ctripleB.p == 1);
  ASSERT (ctripleB.a == 0);
  ASSERT (ctripleB.b == 3);
  ASSERT (ctripleB.c == 4);
  ASSERT (ctripleB.q == 5);

  ASSERT (cnestedC.b == 0);
  ASSERT (cnestedC.c == 2);
  ASSERT (cnestedC.d == 3);
  ASSERT (cnestedC.e == 4);

  ASSERT (carraysX.x[0] == 1);
  ASSERT (carraysX.x[1] == 2);
  ASSERT (carraysX.y[0] == 3);
  ASSERT (carraysX.y[1] == 4);
}

static void
wordLo (void)
{
  union word v = {.lo = 0x34, 0x12};

  ASSERT (v.lo == 0x34);
  ASSERT (v.hi == 0x12);
  memset (&v, 0xa5, sizeof (v));
}

static void
pairLo (void)
{
  struct pair v = {.lo = 0x34, 0x12, 9};

  ASSERT (v.p == 0);
  ASSERT (v.lo == 0x34);
  ASSERT (v.hi == 0x12);
  ASSERT (v.q == 9);
  memset (&v, 0xa5, sizeof (v));
}

static void
pairPlainLo (void)
{
  struct pair v = {1, .lo = 0x34, 0x12, 9};

  ASSERT (v.p == 1);
  ASSERT (v.lo == 0x34);
  ASSERT (v.hi == 0x12);
  ASSERT (v.q == 9);
  memset (&v, 0xa5, sizeof (v));
}

static void
tripleB (void)
{
  struct triple v = {1, .b = 3, 4, 5};

  ASSERT (v.p == 1);
  ASSERT (v.a == 0);
  ASSERT (v.b == 3);
  ASSERT (v.c == 4);
  ASSERT (v.q == 5);
  memset (&v, 0xa5, sizeof (v));
}

static void
nestedC (void)
{
  union nested v = {.c = 2, 3, 4};

  ASSERT (v.b == 0);
  ASSERT (v.c == 2);
  ASSERT (v.d == 3);
  ASSERT (v.e == 4);
  memset (&v, 0xa5, sizeof (v));
}

void
testFollowAuto (void)
{
  wordLo ();
  wordLo ();
  pairLo ();
  pairLo ();
  pairPlainLo ();
  pairPlainLo ();
  tripleB ();
  tripleB ();
  nestedC ();
  nestedC ();
}

void
testReplace (void)
{
  ASSERT (gwordRawLo.lo == 2);
  ASSERT (gwordRawLo.hi == 0);
  ASSERT (cwordRawLo.lo == 2);
  ASSERT (cwordRawLo.hi == 0);

  ASSERT (cpairHiRaw.p == 1);
  ASSERT (cpairHiRaw.raw == 0x1234);
  ASSERT (cpairHiRaw.q == 9);

  ASSERT (gpairRawHi.p == 1);
  ASSERT (gpairRawHi.lo == 0);
  ASSERT (gpairRawHi.hi == 0x56);
  ASSERT (gpairRawHi.q == 9);

  ASSERT (cthreeDB.n == 0);
  ASSERT (cthreeDB.b == 2);
  ASSERT (cthreeDB.c == 0);
  ASSERT (cthreeDB.z == 0);

  ASSERT (cnestedFB.b == 1);
  ASSERT (cnestedFB.c == 2);
  ASSERT (cnestedFB.d == 3);
  ASSERT (cnestedFB.e == 4);

  ASSERT (gplainRawC.c == 2);
  ASSERT (cplainRawC.c == 2);
  ASSERT (cplainFirstC.c == 2);
  ASSERT (cplainCRaw.raw == 0x0101);
}

static void
wordRawLo (void)
{
  union word v = {.raw = 0x0101, .lo = 2};

  ASSERT (v.lo == 2);
  ASSERT (v.hi == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
wordPlainLo (void)
{
  union word v = {0x0101, .lo = 2};

  ASSERT (v.lo == 2);
  ASSERT (v.hi == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
pairHiRaw (void)
{
  struct pair v = {1, .hi = 0x56, .raw = 0x1234, 9};

  ASSERT (v.p == 1);
  ASSERT (v.raw == 0x1234);
  ASSERT (v.q == 9);
  memset (&v, 0xa5, sizeof (v));
}

static void
pairRawHi (void)
{
  struct pair v = {1, .raw = 0x1234, .hi = 0x56, 9};

  ASSERT (v.p == 1);
  ASSERT (v.lo == 0);
  ASSERT (v.hi == 0x56);
  ASSERT (v.q == 9);
  memset (&v, 0xa5, sizeof (v));
}

static void
threeAE (void)
{
  struct three v = {.a = 5, .e = 1};

  ASSERT (v.n == 0);
  ASSERT (v.d == 0);
  ASSERT (v.e == 1);
  ASSERT (v.f == 0);
  ASSERT (v.z == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
threeDB (void)
{
  struct three v = {.d = 1, .b = 2};

  ASSERT (v.n == 0);
  ASSERT (v.b == 2);
  ASSERT (v.c == 0);
  ASSERT (v.z == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
nestedFB (void)
{
  union nested v = {.f = 5, .b = 1, 2, 3, 4};

  ASSERT (v.b == 1);
  ASSERT (v.c == 2);
  ASSERT (v.d == 3);
  ASSERT (v.e == 4);
  memset (&v, 0xa5, sizeof (v));
}

static void
plainRawC (void)
{
  union plain v = {.raw = 0x0101, .c = 2};
  union plain w = {0x0101, .c = 2};
  union plain x = {.c = 2, .raw = 0x0101};

  ASSERT (v.c == 2);
  ASSERT (w.c == 2);
  ASSERT (x.raw == 0x0101);
  memset (&v, 0xa5, sizeof (v));
  memset (&w, 0xa5, sizeof (w));
  memset (&x, 0xa5, sizeof (x));
}

void
testReplaceAuto (void)
{
  wordRawLo ();
  wordRawLo ();
  wordPlainLo ();
  wordPlainLo ();
  pairHiRaw ();
  pairHiRaw ();
  pairRawHi ();
  pairRawHi ();
  threeAE ();
  threeAE ();
  threeDB ();
  threeDB ();
  nestedFB ();
  nestedFB ();
  plainRawC ();
  plainRawC ();
}
