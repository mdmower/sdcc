/** designated-alternative.c
    A designator for a member of an alternative of an anonymous union other
    than the first one, in the initializer list of an object that code
    initializes. The members that the list does not name are zero
    (C11 6.7.9p19 and p21).

    Each function with an automatic object is called twice. It fills the
    object with a pattern before it returns, and the second call then
    finds the pattern in the bytes that the initialization does not write.
 */

#include <testfwk.h>
#include <string.h>

/* lo and hi are in the bytes of raw */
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

/* where int has 2 bytes, w of the second alternative is in the bytes of
   hi and m of the third, and x is behind them */
struct wide
{
  unsigned char n;
  union
  {
    unsigned char r;
    struct
    {
      unsigned char b0;
      unsigned int w;
      unsigned char x;
    };
    struct
    {
      unsigned char lo, hi, m;
    };
  };
  unsigned char z;
};

/* a union whose first alternative has an anonymous union in it */
union outer
{
  struct
  {
    unsigned char p;
    union
    {
      unsigned char x;
      unsigned char y;
    };
    unsigned char z;
  };
  unsigned char l[3];
};

/* a union whose second alternative has an anonymous union in it */
union second
{
  unsigned char l[3];
  struct
  {
    unsigned char p;
    union
    {
      unsigned char x;
      unsigned char y;
    };
    unsigned char z;
  };
};

/* a union whose first alternative ends with an anonymous union */
union ends
{
  struct
  {
    unsigned char a;
    union
    {
      unsigned char b;
      unsigned char c;
    };
  };
  struct
  {
    unsigned char d, e;
  };
};

/* The mcs51 small and medium models initialize this object by code. */
union outer gouter = {.y = 2, 3};

static void
pairHi (void)
{
  struct pair v = {.hi = 0x12};

  ASSERT (v.p == 0);
  ASSERT (v.lo == 0);
  ASSERT (v.hi == 0x12);
  ASSERT (v.q == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
pairPlainHi (void)
{
  struct pair v = {1, .hi = 0x12};

  ASSERT (v.p == 1);
  ASSERT (v.lo == 0);
  ASSERT (v.hi == 0x12);
  ASSERT (v.q == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
pairPlainLo (void)
{
  struct pair v = {1, .lo = 0x34};

  ASSERT (v.p == 1);
  ASSERT (v.lo == 0x34);
  ASSERT (v.hi == 0);
  ASSERT (v.q == 0);
  memset (&v, 0xa5, sizeof (v));
}

void
testPair (void)
{
  pairHi ();
  pairHi ();
  pairPlainHi ();
  pairPlainHi ();
  pairPlainLo ();
  pairPlainLo ();
}

static void
tripleFirst (void)
{
  struct triple v = {1, .a = 2, .q = 5};

  ASSERT (v.p == 1);
  ASSERT (v.a == 2);
  ASSERT (v.b == 0);
  ASSERT (v.c == 0);
  ASSERT (v.q == 5);
  memset (&v, 0xa5, sizeof (v));
}

static void
tripleMiddle (void)
{
  struct triple v = {1, .b = 3};

  ASSERT (v.p == 1);
  ASSERT (v.a == 0);
  ASSERT (v.b == 3);
  ASSERT (v.c == 0);
  ASSERT (v.q == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
tripleLast (void)
{
  struct triple v = {.c = 4};

  ASSERT (v.p == 0);
  ASSERT (v.a == 0);
  ASSERT (v.b == 0);
  ASSERT (v.c == 4);
  ASSERT (v.q == 0);
  memset (&v, 0xa5, sizeof (v));
}

void
testTriple (void)
{
  tripleFirst ();
  tripleFirst ();
  tripleMiddle ();
  tripleMiddle ();
  tripleLast ();
  tripleLast ();
}

static void
threeSecond (void)
{
  struct three v = {100, .c = 3, 9};

  ASSERT (v.n == 100);
  ASSERT (v.b == 0);
  ASSERT (v.c == 3);
  ASSERT (v.z == 9);
  memset (&v, 0xa5, sizeof (v));
}

static void
threeThird (void)
{
  struct three v = {.d = 1, .f = 3};

  ASSERT (v.n == 0);
  ASSERT (v.d == 1);
  ASSERT (v.e == 0);
  ASSERT (v.f == 3);
  ASSERT (v.z == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
wideThird (void)
{
  struct wide v = {9, .lo = 4, .hi = 7};

  ASSERT (v.n == 9);
  ASSERT (v.lo == 4);
  ASSERT (v.hi == 7);
  ASSERT (v.m == 0);
  ASSERT (v.z == 0);
  memset (&v, 0xa5, sizeof (v));
}

void
testThree (void)
{
  threeSecond ();
  threeSecond ();
  threeThird ();
  threeThird ();
  wideThird ();
  wideThird ();
}

static void
outerInner (void)
{
  union outer v = {.y = 2};

  ASSERT (v.p == 0);
  ASSERT (v.y == 2);
  ASSERT (v.z == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
secondInner (void)
{
  union second v = {.y = 2};

  ASSERT (v.p == 0);
  ASSERT (v.y == 2);
  ASSERT (v.z == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
endsInner (void)
{
  union ends v = {.c = 9};

  ASSERT (v.a == 0);
  ASSERT (v.c == 9);
  memset (&v, 0xa5, sizeof (v));
}

static void
endsLater (void)
{
  union ends v = {.e = 5};

  ASSERT (v.d == 0);
  ASSERT (v.e == 5);
  memset (&v, 0xa5, sizeof (v));
}

void
testUnion (void)
{
  outerInner ();
  outerInner ();
  secondInner ();
  secondInner ();
  endsInner ();
  endsInner ();
  endsLater ();
  endsLater ();

  ASSERT (gouter.p == 0);
  ASSERT (gouter.y == 2);
  ASSERT (gouter.z == 3);
}
