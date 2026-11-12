/* bug-4159.c

   Tests diagnostics for repeated struct and union typedefs and for
   identifiers following a struct tag when a matching typedef is in scope.
 */

#ifdef TEST1
typedef struct s s_t;
typedef struct s s_t;
typedef union u u_t;
typedef union u u_t;
typedef struct d { unsigned char a; } d_t;
typedef struct d d_t;
#endif

#ifdef TEST2
struct s { unsigned char a; };
struct r { unsigned char a; };
typedef struct s s_t;	/* IGNORE */
typedef struct r s_t;	/* ERROR */
#endif

/* Repeated typedefs for the same type are disallowed before C11. */
#ifdef TEST3_C99
typedef struct s s_t;	/* IGNORE */
typedef struct s s_t;	/* ERROR(SDCC) */ /* IGNORE(GCC) */
#endif

/* A struct tag followed by a typedef name and another identifier is invalid. */
#ifdef TEST4
typedef unsigned char t;
struct s { unsigned char a; };
struct s t x;		/* ERROR */
#endif
