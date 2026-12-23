/* bug-4382.c
   A const pointer that was initialized with a cast, an element, or the
   address of a string literal got the label of a string that was not
   emitted. A const character pointer that was initialized with a cast of
   a string literal got a string that was emitted twice with one label.
 */

#include <testfwk.h>

typedef struct
{
  const void *p;
} test_t;

/* the objects of the bug report */
static const test_t t1 = { .p = "test1" };
static test_t t2 = { .p = "test2" };
static const test_t t3 = { .p = (void *) "test3" };

const void * const castVoid = (void *) "AB";
const char * const castChar = (char *) "CD";
const unsigned char * const castUChar = (const unsigned char *) "EF";
const int * const castInt = (const int *) "GH";

const void * const elemVoid = &"IJK"[1];
const char * const elemChar = &"LMN"[2];
const void * const sumVoid = (void *) ("OPQ" + 1);
const char (* const arrPtr)[3] = &"RS";
const void * const aggrVoid = (char *) &"TUV" + 2;
const char * const aggrChar = (char *) &"WXY" + 1;

/* one literal for several pointers */
const char * const same1 = "same";
const char * const same2 = (char *) "same";
const void * const same3 = (void *) "same";
const test_t same4[2] = { { (void *) "same" }, { &"same"[1] } };

/* objects that are not const */
void *varVoid = (void *) "ab";
char *varChar = (char *) "cd";

#define NARROW(p) ((const char *) (p))

void
testReport (void)
{
  ASSERT (NARROW (t1.p)[0] == 't');
  ASSERT (NARROW (t1.p)[4] == '1');
  ASSERT (NARROW (t1.p)[5] == 0);

  ASSERT (NARROW (t2.p)[0] == 't');
  ASSERT (NARROW (t2.p)[4] == '2');
  ASSERT (NARROW (t2.p)[5] == 0);

  ASSERT (NARROW (t3.p)[0] == 't');
  ASSERT (NARROW (t3.p)[4] == '3');
  ASSERT (NARROW (t3.p)[5] == 0);
}

void
testCast (void)
{
  static const void * const localVoid = (void *) "ef";

  ASSERT (NARROW (castVoid)[0] == 'A');
  ASSERT (NARROW (castVoid)[1] == 'B');
  ASSERT (NARROW (castVoid)[2] == 0);

  ASSERT (castChar[0] == 'C');
  ASSERT (castChar[1] == 'D');
  ASSERT (castChar[2] == 0);

  ASSERT (castUChar[0] == 'E');
  ASSERT (castUChar[1] == 'F');

  ASSERT (NARROW (castInt)[0] == 'G');
  ASSERT (NARROW (castInt)[1] == 'H');

  ASSERT (NARROW (localVoid)[0] == 'e');
  ASSERT (NARROW (localVoid)[1] == 'f');

  ASSERT (NARROW (varVoid)[0] == 'a');
  ASSERT (NARROW (varVoid)[1] == 'b');
  ASSERT (varChar[0] == 'c');
  ASSERT (varChar[1] == 'd');
}

void
testElement (void)
{
  ASSERT (NARROW (elemVoid)[-1] == 'I');
  ASSERT (NARROW (elemVoid)[0] == 'J');

  ASSERT (elemChar[-2] == 'L');
  ASSERT (elemChar[0] == 'N');

  ASSERT (NARROW (sumVoid)[-1] == 'O');
  ASSERT (NARROW (sumVoid)[0] == 'P');

  ASSERT ((*arrPtr)[0] == 'R');
  ASSERT ((*arrPtr)[1] == 'S');
  ASSERT ((*arrPtr)[2] == 0);

  ASSERT (NARROW (aggrVoid)[-2] == 'T');
  ASSERT (NARROW (aggrVoid)[0] == 'V');

  ASSERT (aggrChar[-1] == 'W');
  ASSERT (aggrChar[0] == 'X');
}

void
testShared (void)
{
  ASSERT (same1[0] == 's');
  ASSERT (same1[4] == 0);
  ASSERT (same2[1] == 'a');
  ASSERT (same2[3] == 'e');
  ASSERT (NARROW (same3)[2] == 'm');
  ASSERT (NARROW (same4[0].p)[0] == 's');
  ASSERT (NARROW (same4[1].p)[-1] == 's');
  ASSERT (NARROW (same4[1].p)[0] == 'a');
}
