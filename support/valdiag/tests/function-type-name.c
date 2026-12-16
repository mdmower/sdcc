/* function-type-name.c

   A function type name gives the type of the function declarator that has an
   identifier at the same place. A second declaration with that declarator is
   accepted, and a declaration with another type is an error.
 */

#pragma std_c23

#ifdef TEST1
int foo (int);
typeof_unqual (int (*)(int)) pfoo1;
typeof_unqual (int (int)) foo;
typeof_unqual (int (int)) *pfoo2;
typeof (int (int)) foo;
typeof (int (int)) *pfoo3;
typeof (int (*)(int)) pfoo4;
#endif

#ifdef TEST2
typeof (int (void)) f0;
int f0 (void);
typeof (int ()) f1;
int f1 (void);
typeof (char *(char *, long)) f2;
char *f2 (char *, long);
typeof (int (int, ...)) f3;
int f3 (int, ...);
typeof (int (...)) f4;
int f4 (...);
typeof (int (*(int))(long)) f5;
int (*f5 (int))(long);
typeof (void (int (int), char *(void))) f6;
void f6 (int (*)(int), char *(*)(void));
typeof (int (*)(...)) p7;
int (*p7)(...);
void f8 (int (int), char *(void));
void f8 (int (*)(int), char *(*)(void));
#endif

#ifdef TEST3
/* A pointer before a parameter list belongs to the return type. */
typeof (char *(void)) f1;
char *f1 (void);
typeof (char **(int)) f2;
char **f2 (int);
void f3 (char *(void));
void f3 (char *(*)(void));
#endif

#ifdef TEST4
typeof (char *(void)) g; /* IGNORE */
char g (void); /* ERROR */
#endif

#ifdef TEST5
/* An empty parameter list applies to the whole declarator before it. */
typeof (int (*(int))()) f;
int (*f (int))(void);
typedef int (*R)(void);
R (*p)(int);
typeof (int (*(*)(int))()) p;
R a[2];
typeof (int (*[2])()) a;
static_assert (sizeof (int (*[2])()) == sizeof (int (*[2])(void)));
#endif

#ifdef TEST6
typeof (int (int)) g; /* IGNORE */
long g (int); /* ERROR */
#endif

#ifdef TEST7
typeof (int (int, long)) g; /* IGNORE */
int g (long, int); /* ERROR */
#endif

#ifdef TEST8
int z = sizeof (int (int)); /* ERROR */
#endif

#ifdef TEST9
/* Functions do not return arrays. */
typeof (int (int)[3]) g; /* ERROR */
#endif

#ifdef TEST10
/* Tags that a parameter list declares have prototype scope. */
typeof (int (struct s { int i; } *)) g;
struct s { char c; };
void h (int (struct t { int i; } *));
struct t { char c; };
#endif
