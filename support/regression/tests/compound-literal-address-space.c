/* compound-literal-address-space.c
   Check that compound literals in initializers receive their object's
   address space. On mcs51 without --stack-auto, pointers qualified with
   the memory model's space should accept the address of a compound
   literal, the address of an element, member, or row, and an array
   compound literal decaying to a pointer, and sizeof on such addresses
   should match between initializers and statements.
 */

#include <testfwk.h>

/* Set AUTO_MEM to the automatic object space on mcs51 without --stack-auto. */
#if defined (__SDCC_mcs51) && !defined (__SDCC_STACK_AUTO)
# if defined (__SDCC_MODEL_LARGE) || defined (__SDCC_MODEL_HUGE)
#  define AUTO_MEM __xdata
# elif defined (__SDCC_MODEL_MEDIUM)
#  define AUTO_MEM __pdata
# else
#  define AUTO_MEM __data
# endif
#else
# define AUTO_MEM
#endif

struct pair
{
  unsigned char a;
  unsigned char b;
};

struct holder
{
  unsigned char AUTO_MEM *q;
};

static unsigned char value = 5;

static unsigned char
deref (unsigned char AUTO_MEM *p)
{
  return *p;
}

void
testAddress (void)
{
  unsigned char AUTO_MEM (*pa)[2] = &(unsigned char []) {17, value};
  unsigned char AUTO_MEM *ps = &(unsigned char) {value};
  struct pair AUTO_MEM *pp = &(struct pair) {17, value};

  ASSERT ((*pa)[0] == 17 && (*pa)[1] == 5);
  ASSERT (*ps == 5);
  ASSERT (pp->a == 17 && pp->b == 5);
}

void
testSubobject (void)
{
  unsigned char AUTO_MEM *pe = &(unsigned char []) {17, value}[1];
  unsigned char AUTO_MEM *pm = &(struct pair) {17, value}.b;
  unsigned char AUTO_MEM (*pr)[2] = &(unsigned char [2][2]) {{1, 2}, {17, value}}[1];

  ASSERT (*pe == 5);
  ASSERT (*pm == 5);
  ASSERT ((*pr)[0] == 17 && (*pr)[1] == 5);
}

void
testArray (void)
{
  unsigned char AUTO_MEM *p = (unsigned char []) {17, value};
  unsigned char AUTO_MEM *q = (unsigned char []) {17, value} + 1;

  ASSERT (p[0] == 17 && p[1] == 5);
  ASSERT (*q == 5);
}

void
testPlaces (void)
{
  struct holder h = {&(unsigned char) {value}};
  struct holder *ph = &(struct holder) {&(unsigned char) {value}};
  unsigned char AUTO_MEM *ap[1] = {&(unsigned char) {value}};
  unsigned char AUTO_MEM *pc = value ? &(unsigned char) {value} : &(unsigned char) {17};
  unsigned char r = deref (&(unsigned char) {value});
  unsigned char n = 0;

  ASSERT (*h.q == 5);
  ASSERT (*ph->q == 5);
  ASSERT (*ap[0] == 5);
  ASSERT (*pc == 5);
  ASSERT (r == 5);

  for (unsigned char AUTO_MEM *p = &(unsigned char) {value}; n < 1; n++)
    ASSERT (*p == 5);
  ASSERT (n == 1);

  /* Check a literal in a statement's compound literal initializer list. */
  ph = &(struct holder) {&(unsigned char) {value}};
  ASSERT (*ph->q == 5);
}

static inline unsigned char
inlineDeclaration (void)
{
  unsigned char AUTO_MEM *p = &(unsigned char) {value};

  return *p;
}

/* Initializer calls an inline function whose local takes a literal's address. */
void
testInline (void)
{
  unsigned char d = inlineDeclaration ();

  ASSERT (d == 5);
}

void
testSizeof (void)
{
  unsigned char a = sizeof (&(unsigned char []) {17, value});
  unsigned char e = sizeof (&(unsigned char []) {17, value}[1]);
  unsigned char m = sizeof (&(struct pair) {17, value}.b);
  unsigned char s;

  s = sizeof (&(unsigned char []) {17, value});
  ASSERT (a == s);
  ASSERT (e == s);
  ASSERT (m == s);
#if defined (__SDCC_mcs51) && !defined (__SDCC_STACK_AUTO)
  ASSERT (s == sizeof (unsigned char AUTO_MEM *));
#endif
}
