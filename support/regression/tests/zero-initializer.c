/** zero-initializer.c
    Objects with static storage duration whose initializers have only zero
    values. The mcs51 start-up code clears the memory of objects without an
    initializer, so the compiler allocates these objects in that memory and
    emits neither initial data in code memory nor initialization code for
    them. An object keeps its initializer when it has another value or an
    address in it. In this test, such an object follows each object that is
    zero.
 */

#include <testfwk.h>
#ifdef __SDCC
#pragma std_c23
#endif

#include <stdbool.h>
#include <stddef.h>

enum color { RED, GREEN };

struct fields
{
  unsigned int a : 3;
  unsigned int b : 5;
  unsigned char c;
};

union alt
{
  unsigned char c;
  unsigned long l;
};

struct nested
{
  struct fields f;
  union alt u[2];
  char s[3];
  const char *p;
};

unsigned char target = 0x5a;

/* The memory model selects the memory of these objects. */
unsigned char zArray[3] = {0};
unsigned char vArray[3] = {0, 0, 3};
unsigned long zLong = 0;
unsigned char *zPointer = NULL;
unsigned char *vPointer = &target;
float zFloat = 0.0f;
float vNegative = -0.0f;
bool zBool = false;
bool vBool = true;

__xdata struct fields zxEmpty = {};
__xdata struct fields zxFields = {0, 0, 0};
__xdata struct fields vxFields = {0, 1, 0};
__xdata struct fields zxMember = {.b = 0};
__xdata struct fields vxMember = {.c = 7};
__xdata union alt zxUnion = {0};
__xdata union alt zxLater = {.l = 0};
__xdata union alt vxLater = {.l = 0x01000000};
__xdata struct nested zxNested = {{0}, {{0}, {.l = 0}}, "", NULL};
__xdata struct nested vxNested = {{0}, {{0}, {.l = 0}}, "", ""};
__xdata struct nested zxElements[2] = {{.s = {0, 0}}, [1] = {.p = 0}};
__xdata struct nested vxElements[2] = {[1] = {.u = {[1] = {.c = 9}}}};
__xdata char zxString[3] = "";
__xdata char vxString[3] = "a";
const char * __xdata vxLiteral = "";
__xdata unsigned char zxUnsized[] = {0, 0};
__xdata unsigned char vxUnsized[] = {0, 4};
__xdata enum color zxEnum = RED;
__xdata enum color vxEnum = GREEN;
__xdata unsigned int zxElement[3] = {[1] = 0};
__xdata unsigned int vxElement[3] = {[2] = 0x0100};
void (* __xdata zxFunction) (void) = 0;
__xdata unsigned char zxExpression = sizeof (zxUnsized) - 2;
__xdata unsigned char vxExpression = sizeof (zxUnsized) - 1;

__idata unsigned char ziArray[2] = {0};
__idata unsigned char viArray[2] = {0, 6};
__pdata unsigned int zpInt = 0;
__pdata unsigned int vpInt = 0x0200;
__data unsigned char zdChar = 0;
__data unsigned char vdChar = 8;
#ifdef __SDCC_mcs51
__bit zBit = 0;
__bit vBit = 1;

/* The objects in xdata that have initial values in code memory are one
   block, in the order of their definitions. */
__xdata unsigned char vxAhead = 1;
__xdata unsigned char zxBetween = 0;
__xdata unsigned char vxBehind = 2;
#endif

static bool
allZero (const void *object, size_t size)
{
  const unsigned char *p = object;

  while (size--)
    if (*p++)
      return false;
  return true;
}

static unsigned char
calls (void)
{
  static unsigned char zCalls = 0;

  return ++zCalls;
}

void
testFileScope (void)
{
  ASSERT (target == 0x5a);

  ASSERT (allZero (zArray, sizeof (zArray)));
  ASSERT (vArray[0] == 0 && vArray[1] == 0 && vArray[2] == 3);
  ASSERT (zLong == 0);
  ASSERT (zPointer == NULL);
  ASSERT (vPointer == &target);
  ASSERT (allZero (&zFloat, sizeof (zFloat)));
  ASSERT (vNegative == 0.0f);
  ASSERT (!allZero (&vNegative, sizeof (vNegative)));
  ASSERT (!zBool);
  ASSERT (vBool);

  ASSERT (allZero (&zxEmpty, sizeof (zxEmpty)));
  ASSERT (allZero (&zxFields, sizeof (zxFields)));
  ASSERT (vxFields.a == 0 && vxFields.b == 1 && vxFields.c == 0);
  ASSERT (allZero (&zxMember, sizeof (zxMember)));
  ASSERT (vxMember.a == 0 && vxMember.b == 0 && vxMember.c == 7);
  ASSERT (allZero (&zxUnion, sizeof (zxUnion)));
  ASSERT (allZero (&zxLater, sizeof (zxLater)));
  ASSERT (vxLater.l == 0x01000000);
  ASSERT (allZero (&zxNested, sizeof (zxNested)));
  ASSERT (allZero (&vxNested, offsetof (struct nested, p)));
  ASSERT (vxNested.p != NULL && *vxNested.p == 0);
  ASSERT (allZero (zxElements, sizeof (zxElements)));
  ASSERT (allZero (&vxElements[0], sizeof (vxElements[0])));
  ASSERT (vxElements[1].u[0].l == 0 && vxElements[1].u[1].c == 9 && vxElements[1].p == NULL);
  ASSERT (allZero (zxString, sizeof (zxString)));
  ASSERT (vxString[0] == 'a' && vxString[1] == 0 && vxString[2] == 0);
  ASSERT (vxLiteral != NULL && *vxLiteral == 0);
  ASSERT (sizeof (zxUnsized) == 2);
  ASSERT (allZero (zxUnsized, sizeof (zxUnsized)));
  ASSERT (vxUnsized[0] == 0 && vxUnsized[1] == 4);
  ASSERT (zxEnum == RED);
  ASSERT (vxEnum == GREEN);
  ASSERT (allZero (zxElement, sizeof (zxElement)));
  ASSERT (vxElement[0] == 0 && vxElement[1] == 0 && vxElement[2] == 0x0100);
  ASSERT (zxFunction == 0);
  ASSERT (zxExpression == 0);
  ASSERT (vxExpression == 1);

  ASSERT (allZero (ziArray, sizeof (ziArray)));
  ASSERT (viArray[0] == 0 && viArray[1] == 6);
  ASSERT (zpInt == 0);
  ASSERT (vpInt == 0x0200);
  ASSERT (zdChar == 0);
  ASSERT (vdChar == 8);
#ifdef __SDCC_mcs51
  ASSERT (!zBit);
  ASSERT (vBit);
#endif
}

void
testBlockScope (void)
{
  static unsigned char zCount = 0;
  static unsigned char vCount = 10;
  static __xdata unsigned char zxArray[3] = {0};
  static __xdata unsigned char vxArray[3] = {0, 0, 5};
  static __xdata struct nested zxStruct = {.u = {{0}, {.l = 0}}, .s = ""};
  static __xdata struct nested vxStruct = {.p = ""};
  static const char * __xdata zxNull = NULL;
  static __idata unsigned int ziInt = 0;
  static __idata unsigned int viInt = 0x0300;
  static float zReal = 0.0f;
  static float vReal = -0.0f;
#ifdef __SDCC_mcs51
  static __bit zFlag = 0;
  static __bit vFlag = 1;

  ASSERT (!zFlag);
  ASSERT (vFlag);
#endif

  ASSERT (zCount == 0);
  ASSERT (vCount == 10);
  ASSERT (allZero (zxArray, sizeof (zxArray)));
  ASSERT (vxArray[0] == 0 && vxArray[1] == 0 && vxArray[2] == 5);
  ASSERT (allZero (&zxStruct, sizeof (zxStruct)));
  ASSERT (allZero (&vxStruct, offsetof (struct nested, p)));
  ASSERT (vxStruct.p != NULL && *vxStruct.p == 0);
  ASSERT (zxNull == NULL);
  ASSERT (ziInt == 0);
  ASSERT (viInt == 0x0300);
  ASSERT (allZero (&zReal, sizeof (zReal)));
  ASSERT (!allZero (&vReal, sizeof (vReal)));

  /* The object is zero once, when the program starts. */
  ASSERT (calls () == 1);
  ASSERT (calls () == 2);
  ASSERT (calls () == 3);
}

void
testNoInitialData (void)
{
#ifdef __SDCC_mcs51
  ASSERT (vxAhead == 1);
  ASSERT (zxBetween == 0);
  ASSERT (vxBehind == 2);
  /* zxBetween does not have initial data, so it is not in the block. */
  ASSERT ((&vxAhead < &zxBetween) != (&zxBetween < &vxBehind));
#endif
}
