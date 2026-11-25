/* enum-tag-typedef.c

   Check diagnostics for enum tags and following declarators that share
   names with typedefs, C11 repeated enum typedefs, pre-C11 rejection of
   repeated typedefs, and C23 enum type specifiers using typedef names.
 */

#ifdef TEST1
typedef unsigned char t;
typedef enum foo { A, B } foo;
typedef enum foo foo;
enum foo g;
typedef enum e { C = sizeof (t), D } e_t;
typedef enum e e_t;

enum e f (void)
{
  enum e t = D;
  return t;
}
#endif

#ifdef TEST2
enum e { A, B };
typedef unsigned long e_t;	/* IGNORE */
typedef enum e e_t;		/* ERROR */
#endif

/* Repeated typedefs are invalid before C11. */
#ifdef TEST3_C99
typedef enum e { A, B } e_t;	/* IGNORE */
typedef enum e e_t;		/* ERROR(SDCC) */ /* IGNORE(GCC) */
#endif

/* An enum tag followed by a typedef name and another identifier is invalid. */
#ifdef TEST4
typedef unsigned char t;
enum e { A, B };
enum e t x;			/* ERROR */
#endif

/* Use a typedef name in C23 enum type specifiers. GCC warns under older
   standards when run with -pedantic. */
#ifdef TEST5
#ifdef __SDCC
_Pragma("std_c23")
#endif
typedef unsigned char t;
typedef enum foo : t { A = sizeof (t), B } foo;	/* IGNORE(GCC) */
enum foo : t;					/* IGNORE(GCC) */
enum foo g;
enum : t { C } h;				/* IGNORE(GCC) */
#endif
