/* enum-tag-typedef.c
   Test enum tags and following declarators that share names with typedefs,
   C11 repeated enum typedefs, and typedef names in enumerators and C23
   underlying type specifiers.
 */

#include <testfwk.h>

typedef unsigned char t;

/* Define an enum whose tag matches its typedef name. */
typedef enum foo { FOO_A, FOO_B, FOO_C } foo;

/* Declare the enum tag first, then add a typedef with the same name. */
enum bar { BAR_A, BAR_B };
typedef enum bar bar;

/* Use a typedef name inside enumerator constant expressions. */
typedef enum e { E_A = sizeof (t), E_B = (t)3 } e_t;

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
typedef enum foo foo;
typedef enum e e_t;

typedef const enum e ce_t;
typedef const enum e ce_t;
#else
typedef const enum e ce_t;
#endif

enum foo gf;
enum bar gb = BAR_B;
foo gf2;
e_t ge = E_B;
ce_t *pc = &ge;

/* Declare enum members shadowing typedefs, then members using typedefs. */
struct o { enum foo m; enum e t; enum bar e_t; t x; foo n; };
struct o go;

enum foo next (enum foo v);

enum foo
next (enum foo v)
{
  return (enum foo)(v + 1);
}

void
testTag (void)
{
  enum foo l = FOO_B;
  enum foo *p = &gf;

  *p = next (l);
  gf2 = gf;
  ASSERT (gf == FOO_C);
  ASSERT (gf2 == FOO_C);
  ASSERT (gb == BAR_B);
  ASSERT (*pc == 3);
  ASSERT (sizeof (enum foo) == sizeof (foo));
  ASSERT ((enum bar)1 == BAR_B);
}

void
testHide (void)
{
  enum e t, e_t;
  enum foo foo = FOO_C;

  t = E_B;
  e_t = E_A;
  ASSERT (t == 3);
  ASSERT (e_t == 1);
  ASSERT (foo == FOO_C);
}

void
testLocalTypedef (void)
{
  typedef enum e t;
  t v = E_B;

  ASSERT (v == 3);
  ASSERT (sizeof (t) == sizeof (enum e));
}

void
testMember (void)
{
  go.m = FOO_B;
  go.t = E_B;
  go.e_t = BAR_B;
  go.x = 4;
  go.n = go.m;
  ASSERT (go.m + go.t + go.e_t + go.x + go.n == 10);
}

/* Follow an if without an else so the parser reads enum as lookahead. */
void
testAfterStatement (void)
{
  unsigned char i = 0;

  if (gb == BAR_B)
    i = 2;
  enum foo l = FOO_B;
  ASSERT (i + l == 3);
}

#ifdef __SDCC
_Pragma("std_c23")

/* Use a typedef name as a C23 enum type specifier. */
typedef enum baz : t { BAZ_A = sizeof (t), BAZ_B } baz;
enum baz : t;

enum baz gz = BAZ_B;
#endif

void
testTyped (void)
{
#ifdef __SDCC
  ASSERT (gz == 2);
  ASSERT (sizeof (enum baz) == sizeof (t));
#endif
}
