/* array-address-initializer.c
   The address of an array in the initializer of a declaration. The array is
   the object of a compound literal, a row of such an object, or a variable
   of an inline function that the initializer calls. Another function reads
   the array through the pointer, so the pointer needs the address space of
   the array.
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

  /* A cast of the address */
  calls = 0;
  {
    unsigned char *p = (unsigned char *) &(unsigned char []) {17, nextValue ()};

    ASSERT (checkFirst (p));
  }

  /* The address as an argument */
  calls = 0;
  {
    unsigned char r = check (&(unsigned char []) {17, nextValue ()});

    ASSERT (r);
  }

  /* The address as an operand of the conditional operator */
  calls = 0;
  {
    unsigned char (*p)[2] = calls ? &(unsigned char []) {1, 2} : &(unsigned char []) {17, nextValue ()};

    ASSERT (check (p));
  }

  /* An element of an array of pointers */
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

  /* Pointer arithmetic on the address of a row */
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

/* The address in the initializer list of another literal */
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

/* The initializer calls an inline function that takes the address */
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
