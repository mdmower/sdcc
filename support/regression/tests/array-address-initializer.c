/* array-address-initializer.c
   Test taking the address of an array inside a declaration's initializer,
   where the array comes from a compound literal, a row of a
   two-dimensional compound literal, or an inline function called by the
   initializer. Passing the resulting pointer to another function verifies
   that the pointer carries the array's address space.
 */

#include <testfwk.h>

struct holder
{
  unsigned char (*q)[2];
};

static unsigned char calls;

static unsigned char
nextValue (void)
{
  return ++calls;
}

static unsigned char
check (unsigned char (*p)[2])
{
  return (*p)[0] == 17 && (*p)[1] == 1 && calls == 1;
}

static unsigned char
checkFirst (unsigned char *p)
{
  return p[0] == 17 && p[1] == 1 && calls == 1;
}

void
testLiteral (void)
{
  calls = 0;
  {
    void *v = &(unsigned char []) {17, nextValue ()};

    ASSERT (check (v));
  }

  /* Cast the array address to an element pointer. */
  calls = 0;
  {
    unsigned char *p = (unsigned char *) &(unsigned char []) {17, nextValue ()};

    ASSERT (checkFirst (p));
  }

  /* Pass the array address as a function argument. */
  calls = 0;
  {
    unsigned char r = check (&(unsigned char []) {17, nextValue ()});

    ASSERT (r);
  }

  /* Choose between array addresses in a conditional expression. */
  calls = 0;
  {
    unsigned char (*p)[2] = calls ? &(unsigned char []) {1, 2} : &(unsigned char []) {17, nextValue ()};

    ASSERT (check (p));
  }

  /* Place the array address in an array of pointers. */
  calls = 0;
  {
    unsigned char (*a[1])[2] = {&(unsigned char []) {17, nextValue ()}};

    ASSERT (check (a[0]));
  }
}

void
testRow (void)
{
  calls = 0;
  {
    unsigned char (*p)[2] = &(unsigned char [2][2]) {{1, 2}, {17, nextValue ()}}[1];

    ASSERT (check (p));
  }

  /* Compute the second row's address via pointer arithmetic. */
  calls = 0;
  {
    unsigned char (*p)[2] = &(unsigned char [2][2]) {{1, 2}, {17, nextValue ()}}[0] + 1;

    ASSERT (check (p));
  }
}

void
testFor (void)
{
  unsigned char n = 0;

  calls = 0;
  for (unsigned char (*p)[2] = &(unsigned char []) {17, nextValue ()}; n < 1; n++)
    ASSERT (check (p));
  ASSERT (n == 1);
}

/* An array literal's address initializes a member of another compound literal. */
void
testNested (void)
{
  calls = 0;
  {
    struct holder *h = &(struct holder) {&(unsigned char []) {17, nextValue ()}};

    ASSERT (check (h->q));
  }
}

static inline unsigned char
variable (void)
{
  unsigned char a[2];
  unsigned char (*p)[2];

  a[0] = 17;
  a[1] = nextValue ();
  p = &a;
  return check (p);
}

static inline unsigned char
statement (void)
{
  unsigned char (*p)[2];

  p = &(unsigned char []) {17, nextValue ()};
  return check (p);
}

static inline unsigned char
declaration (void)
{
  unsigned char (*p)[2] = &(unsigned char []) {17, nextValue ()};

  return check (p);
}

/* An initializer calls inline functions that take an array's address. */
void
testInline (void)
{
  calls = 0;
  {
    unsigned char r = variable ();

    ASSERT (r);
  }

  calls = 0;
  {
    unsigned char r = statement ();

    ASSERT (r);
  }

  calls = 0;
  {
    unsigned char r = declaration ();

    ASSERT (r);
  }
}
