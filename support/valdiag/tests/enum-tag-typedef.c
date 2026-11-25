/* enum-tag-typedef.c

   Tags and typedef names are in different name spaces. An enum tag can be
   the name of a visible typedef, and so can an identifier that follows an
   enum tag. C11 allows a typedef that repeats an earlier typedef when it
   denotes the same type.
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

/* Standards before C11 do not allow a second typedef of a name. */
#ifdef TEST3_C99
typedef enum e { A, B } e_t;	/* IGNORE */
typedef enum e e_t;		/* ERROR(SDCC) */ /* IGNORE(GCC) */
#endif

/* A typedef name after the tag is a second type specifier. */
#ifdef TEST4
typedef unsigned char t;
enum e { A, B };
enum e t x;			/* ERROR */
#endif

/* A typedef name as the enum type specifier. GCC warns about an enum type
   specifier when the standard is older than C23. */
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
