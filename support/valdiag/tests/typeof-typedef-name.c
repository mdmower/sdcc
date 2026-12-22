/* typeof-typedef-name.c

   Check diagnostics for typedef names following typeof or typeof_unqual
   specifiers, and for typedef names starting a subsequent K&R parameter
   declaration.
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

/* Redeclaring a typedef is not allowed before C11. */
#ifdef TEST3_C99
typedef int T;			/* IGNORE */
typedef __typeof (int) T;	/* ERROR(SDCC) */ /* IGNORE(GCC) */
#endif

/* A declaration cannot specify both typeof and a typedef name as types. */
#ifdef TEST4
#ifdef __SDCC
_Pragma("std_c23")
#endif
typedef int T;
typeof (int) T x;		/* ERROR */
#endif

/* A subsequent K&R parameter declaration may start with a typedef name. */
#ifdef TEST5_C99
typedef int T;
int f (a, b) int a; T b; { return a + b; }
int g (a, b) __typeof (int) a; T b; { return a + b; }
#endif
