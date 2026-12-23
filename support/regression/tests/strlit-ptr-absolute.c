/** strlit-ptr-absolute.c
    A const pointer at an absolute address in code memory has a string
    literal as its initializer, and an integer has the address of an
    element of a string literal as its initializer. sdcc emits each string
    that the data names.
 */

#include <testfwk.h>

#include <stdint.h>

/* the ports that get the objects at absolute addresses */
#if defined (__SDCC_mcs51) || defined (__SDCC_z80)
# define ADDRESS(x) (0xCA ## x)
# define AT(x) __at (ADDRESS (x))
#elif defined (__SDCC_stm8)
# define ADDRESS(x) (0x10 ## x)
# define AT(x) __at (ADDRESS (x))
#else
# define AT(x)
#endif

typedef struct
{
  char a[3];
  const char *p;
} rec_t;

const char * const AT (00) absChar = "AB";
const void * const AT (08) absVoid = (void *) "CD";
const char * const AT (10) absElem = &"EFG"[1];
const rec_t AT (18) absRec = { "HI", "JK" };
const char * const AT (40) absArr[2] = { "UV", "WX" };

/* one literal for an object at an absolute address and an object that the
   linker places */
const char * const AT (28) absSame = "same";
const char * const relSame = "same";

/* integers with the address of an element of a string literal */
const uintptr_t elemInt = (uintptr_t) &"LMN"[1];
const uintptr_t AT (30) absElemInt = (uintptr_t) &"OPQ"[2];

/* an integer with the address of a string literal */
const uintptr_t AT (38) absInt = (uintptr_t) "RST";

#define STR(u) ((const char *) (u))

void
testPointer (void)
{
  ASSERT (absChar[0] == 'A');
  ASSERT (absChar[1] == 'B');
  ASSERT (absChar[2] == 0);

  ASSERT (STR (absVoid)[0] == 'C');
  ASSERT (STR (absVoid)[1] == 'D');

  ASSERT (absElem[-1] == 'E');
  ASSERT (absElem[0] == 'F');

  ASSERT (absRec.a[0] == 'H');
  ASSERT (absRec.a[1] == 'I');
  ASSERT (absRec.p[0] == 'J');
  ASSERT (absRec.p[1] == 'K');

  ASSERT (absArr[0][1] == 'V');
  ASSERT (absArr[1][0] == 'W');

  ASSERT (absSame[0] == 's');
  ASSERT (absSame[3] == 'e');
  ASSERT (relSame[0] == 's');
  ASSERT (relSame[4] == 0);

#ifdef ADDRESS
  ASSERT ((unsigned int) (unsigned long int) &absChar == ADDRESS (00));
  ASSERT ((unsigned int) (unsigned long int) &absRec == ADDRESS (18));
  ASSERT ((unsigned int) (unsigned long int) &absSame == ADDRESS (28));
#endif
}

void
testInteger (void)
{
  ASSERT (STR (elemInt)[-1] == 'L');
  ASSERT (STR (elemInt)[0] == 'M');

  ASSERT (STR (absElemInt)[-2] == 'O');
  ASSERT (STR (absElemInt)[0] == 'Q');

  ASSERT (STR (absInt)[0] == 'R');
  ASSERT (STR (absInt)[2] == 'T');

#ifdef ADDRESS
  ASSERT ((unsigned int) (unsigned long int) &absElemInt == ADDRESS (30));
#endif
}
