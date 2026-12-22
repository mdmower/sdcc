/* typeof-typedef-name.c

   The identifier after a typeof or typeof_unqual specifier is the name that
   the declaration declares, also when a typedef of that name is visible.
   C11 allows a typedef that repeats an earlier typedef when it denotes the
   same type.
 */

#ifdef TEST1
#ifdef __SDCC
_Pragma("std_c23")
#endif
typedef int T;
typedef typeof (int) T;
typedef typeof (0) T;
typedef typeof_unqual (0) T;
typedef typeof (T) T;
typedef int F (void);
typedef typeof (int (void)) F;
typedef typeof_unqual (int (void)) F;
T object;
F *pointer;

int f (typeof (0) T)
{
  typeof (object) F = T;
  return F;
}
#endif

#ifdef TEST2
#ifdef __SDCC
_Pragma("std_c23")
#endif
typedef long T;			/* IGNORE */
typedef typeof (int) T;		/* ERROR */
typedef int F (void);		/* IGNORE */
typedef typeof (int (int)) F;	/* ERROR */
#endif

/* Standards before C11 do not allow a second typedef of a name. */
#ifdef TEST3_C99
typedef int T;			/* IGNORE */
typedef __typeof (int) T;	/* ERROR(SDCC) */ /* IGNORE(GCC) */
#endif

/* A typedef name after the specifier is a second type specifier. */
#ifdef TEST4
#ifdef __SDCC
_Pragma("std_c23")
#endif
typedef int T;
typeof (int) T x;		/* ERROR */
#endif

/* In a K&R-style function definition, a parameter declaration that follows
   another one can begin with a typedef name. */
#ifdef TEST5_C99
typedef int T;
int f (a, b) int a; T b; { return a + b; }
int g (a, b) __typeof (int) a; T b; { return a + b; }
#endif
