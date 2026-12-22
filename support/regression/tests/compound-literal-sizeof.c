/* compound-literal-sizeof.c
   Verify that compound literals inside unevaluated sizeof, _Countof, and
   typeof operands do not allocate objects, while evaluated compound literals
   keep their objects and values.
 */

#include <testfwk.h>

#ifdef __SDCC
_Pragma("std_c2y")
#endif

#define ARRAY_SIZE(array) (sizeof (array) / sizeof ((array)[0]))

struct s
{
  unsigned char a;
  unsigned int b;
};

/* On mcs51, segment objects follow definition order, so any object emitted
   for a compound literal between fileFirst and fileLast, or between
   funcFirst and funcLast, widens the distance between the bounding globals. */
unsigned char fileFirst = 1;
unsigned char fileArray[ARRAY_SIZE (((unsigned int[]){45, 46}))] = {2, 3};
unsigned char fileSize = sizeof ((unsigned int[]){47, 48, 49});
unsigned char fileStruct = sizeof ((struct s){50, 51});
#ifdef __SDCC
unsigned char fileCount = _Countof ((unsigned int[]){52, 53, 54, 55});
typeof ((unsigned char[]){56, 57, 58}) fileTypeof = {4, 5, 6};
#endif
unsigned char fileLast = 7;

unsigned char *filePointer = (unsigned char[]){59, 60, 61};

/* An evaluated compound literal sizes its array with an unevaluated literal. */
unsigned char *fileNested = (unsigned char[sizeof ((unsigned char[]){62, 63, 64})]){65, 66};

unsigned char funcFirst;

static unsigned char
sizeInFunction (void)
{
  return sizeof ((unsigned int[]){7, 8, 9});
}

static unsigned char
structInFunction (void)
{
  return sizeof ((struct s){10, 11});
}

static unsigned char
arraySizeInFunction (void)
{
  return ARRAY_SIZE (((unsigned long[]){12, 13}));
}

#ifdef __SDCC
static unsigned char
countInFunction (void)
{
  return _Countof ((unsigned int[]){14, 15, 16});
}
#endif

unsigned char funcLast;

static unsigned char
lessThanSize (unsigned char k)
{
  return k < sizeof ((unsigned char[]){17, 18, 19});
}

/* Expression combines a compound literal in sizeof with a subscripted literal. */
static unsigned char
mixedInFunction (unsigned char i)
{
  return sizeof ((unsigned char[]){20, 21}) + ((unsigned char[]){22, 23, 24})[i];
}

static unsigned char
pointerInFunction (unsigned char i)
{
  unsigned char *p = (unsigned char[]){25, 26, 27};

  p[i] += sizeof ((unsigned char[]){28, 29, 30, 31});
  return p[0] + p[1] + p[2];
}

struct o
{
  struct s in;
  unsigned char *p;
};

/* Struct assignment to member in generates an internal sizeof node over the
   destination member; the outer compound literal is evaluated and must keep
   its object. */
static unsigned char
structMember (unsigned char x)
{
  struct o *q;

  q = &(struct o){(struct s){x, 32}, &(unsigned char){x + 33}};
  return q->in.a + q->in.b + *q->p;
}

void
testFileScope (void)
{
  ASSERT (sizeof (fileArray) == 2);
  ASSERT (fileArray[0] == 2 && fileArray[1] == 3);
  ASSERT (fileSize == 3 * sizeof (unsigned int));
  ASSERT (fileStruct == sizeof (struct s));
#ifdef __SDCC
  ASSERT (fileCount == 4);
  ASSERT (sizeof (fileTypeof) == 3);
  ASSERT (fileTypeof[0] == 4 && fileTypeof[2] == 6);
#endif
#ifdef __SDCC_mcs51
  ASSERT (&fileLast - &fileFirst == 9);
#endif
}

void
testFunctionScope (void)
{
  ASSERT (sizeInFunction () == 3 * sizeof (unsigned int));
  ASSERT (structInFunction () == sizeof (struct s));
  ASSERT (arraySizeInFunction () == 2);
#ifdef __SDCC
  ASSERT (countInFunction () == 3);
#endif
  ASSERT (lessThanSize (2) == 1);
  ASSERT (lessThanSize (3) == 0);
#ifdef __SDCC_mcs51
  ASSERT (&funcLast - &funcFirst == 1);
#endif
}

void
testEvaluated (void)
{
  ASSERT (filePointer[0] == 59 && filePointer[1] == 60 && filePointer[2] == 61);
  filePointer[1] = 9;
  ASSERT (filePointer[1] == 9);
  ASSERT (fileNested[0] == 65 && fileNested[1] == 66 && fileNested[2] == 0);

  ASSERT (mixedInFunction (0) == 2 + 22);
  ASSERT (mixedInFunction (2) == 2 + 24);
  ASSERT (pointerInFunction (1) == 25 + 30 + 27);
  ASSERT (pointerInFunction (2) == 25 + 26 + 31);
  ASSERT (structMember (1) == 1 + 32 + 34);
}
