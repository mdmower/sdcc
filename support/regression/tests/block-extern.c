/* block-extern.c
   Objects that a block declares with extern got a symbol for each
   declaration. In a function that accessed an object through two
   declarations, a store through one of them did not replace the value that
   the optimizer kept for the other one, and later reads got that value.
 */

#include <testfwk.h>

#include <stdint.h>

struct pair
{
  uint8_t a;
  uint8_t b;
};

/* The functions of this part come before the declarations at file scope. */

static uint8_t
bodyAndNested (void)
{
  extern uint8_t late;

  late = 5;
  {
    extern uint8_t late;

    late++;
  }

  return late;
}

static uint8_t
siblingBlocks (void)
{
  {
    extern uint8_t late;

    late = 5;
  }
  {
    extern uint8_t late;

    late++;
  }
  {
    extern uint8_t late;

    return late;
  }
}

static uint8_t
nestedTwice (void)
{
  extern uint8_t late;
  uint8_t a = late;

  {
    extern uint8_t late;

    late = 0x40;
    {
      extern uint8_t late;

      late |= 0x08;
    }
  }

  return a + late;
}

static uint8_t
loopBody (void)
{
  extern uint8_t late;
  uint8_t k;

  late = 0;
  for (k = 0; k < 4; k++)
    {
      extern uint8_t late;

      late++;
    }
  late += 0x10;

  return late;
}

/* A local variable has the name of the object. */
static uint8_t
localName (void)
{
  uint8_t late = 3;
  uint8_t n = 0;

  {
    extern uint8_t late;

    for (late = 0; late < 2; late++)
      n++;
  }

  return late + n;
}

static inline void
incrementLate (void)
{
  extern uint8_t late;

  late++;
}

static uint8_t
inlinedLate (void)
{
  extern uint8_t late;

  late = 5;
  incrementLate ();

  return late;
}

/* The declaration in the nested block gives the length of the array. */
static uint8_t
arrayLength (void)
{
  extern uint8_t bytes[];

  bytes[1] = 5;
  {
    extern uint8_t bytes[3];

    bytes[1]++;
    bytes[2] = sizeof (bytes);
  }

  return bytes[1] + bytes[2];
}

uint8_t late;
uint8_t bytes[3];

/* The functions of this part come after the declarations at file scope. */

uint8_t early;
int word;
static uint8_t internal;
extern uint8_t elsewhere;
extern uint8_t unsized[];
struct pair record;
uint8_t table[4];

static uint8_t
readStoreRead (void)
{
  uint8_t a = early;

  {
    extern uint8_t early;

    early = 0x40;
  }

  return a + early;
}

static void
loopCount (void)
{
  uint8_t k;

  early = 0;
  for (k = 0; k < 4; k++)
    {
      extern uint8_t early;

      early++;
    }
  early += 0x10;
}

static uint8_t
condition (void)
{
  early = 0;
  {
    extern uint8_t early;

    early = 1;
  }
  if (early)
    return 0xaa;

  return 0x55;
}

static int
wordObject (void)
{
  int a = word;

  {
    extern int word;

    word = a + 10;
  }

  return word;
}

static uint8_t
internalLinkage (void)
{
  internal = 5;
  {
    extern uint8_t internal;

    internal++;
  }

  return internal;
}

static uint8_t
declaredExtern (void)
{
  elsewhere = 5;
  {
    extern uint8_t elsewhere;

    elsewhere++;
  }

  return elsewhere;
}

static uint8_t
hiddenByLocal (void)
{
  uint8_t r;

  early = 3;
  {
    uint8_t early = 0x10;

    {
      extern uint8_t early;

      early += 4;
    }
    r = early;
  }

  return r + early;
}

static uint8_t
forStatement (void)
{
  uint8_t n = 0;

  early = 0x80;
  {
    extern uint8_t early;

    for (early = 0; early < 3; early++)
      n += 2;
  }

  return n + early;
}

static uint8_t
throughPointer (void)
{
  uint8_t *p;

  {
    extern uint8_t early;

    p = &early;
  }
  early = 1;
  *p += 4;

  return early;
}

static inline void
incrementEarly (void)
{
  extern uint8_t early;

  early++;
}

static uint8_t
inlinedEarly (void)
{
  early = 5;
  incrementEarly ();

  return early;
}

static uint8_t
members (void)
{
  record.b = 5;
  table[1] = 7;
  {
    extern struct pair record;
    extern uint8_t table[4];

    record.b++;
    table[1]++;
  }

  return record.b + table[1];
}

/* The declaration at file scope does not give the length of the array. */
static uint8_t
completed (void)
{
  unsized[0] = 1;
  {
    extern uint8_t unsized[2];

    unsized[0]++;
    unsized[1] = sizeof (unsized);
  }

  return unsized[0] + unsized[1];
}

uint8_t elsewhere;
uint8_t unsized[2];

void
testBlocks (void)
{
  ASSERT (bodyAndNested () == 6);
  ASSERT (siblingBlocks () == 6);
  late = 2;
  ASSERT (nestedTwice () == 0x4a);
  ASSERT (loopBody () == 0x14);
  ASSERT (localName () == 5);
  ASSERT (late == 2);
  ASSERT (inlinedLate () == 6);
  ASSERT (arrayLength () == 9);
}

void
testFileScope (void)
{
  early = 2;
  ASSERT (readStoreRead () == 0x42);
  loopCount ();
  ASSERT (early == 0x14);
  ASSERT (condition () == 0xaa);
  word = 100;
  ASSERT (wordObject () == 110);
  ASSERT (internalLinkage () == 6);
  ASSERT (declaredExtern () == 6);
  ASSERT (hiddenByLocal () == 0x17);
  ASSERT (early == 7);
  ASSERT (forStatement () == 9);
  ASSERT (throughPointer () == 5);
  ASSERT (inlinedEarly () == 6);
  ASSERT (members () == 14);
  ASSERT (completed () == 4);
}
