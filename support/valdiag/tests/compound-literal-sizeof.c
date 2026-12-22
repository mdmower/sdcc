/* compound-literal-sizeof.c

   Check initializer diagnostics for compound literals inside unevaluated
   sizeof, _Countof, and typeof operands, where no object is emitted.
 */

#ifdef __SDCC
#pragma std_c2y
#endif

#define ARRAY_SIZE(array) (sizeof (array) / sizeof ((array)[0]))

struct s
{
  unsigned char a;
  unsigned int b;
};

int x;
char c;
int g[4];
void fn (void);

/* File-scope compound literals require constant initializers (C11 6.5.2.5p3). */
#ifdef TEST1
unsigned char a1 = sizeof ((int[]){x}); /* ERROR(SDCC) */ /* IGNORE(GCC) */
unsigned char a2 = _Countof ((int[]){x}); /* ERROR(SDCC) */ /* IGNORE(GCC) */
typeof ((int[]){x}) a3; /* ERROR(SDCC) */ /* IGNORE(GCC) */
unsigned char a4 = sizeof ((int){x}); /* ERROR(SDCC) */ /* IGNORE(GCC) */
unsigned char a5 = sizeof ((const int[]){x}); /* ERROR(SDCC) */ /* IGNORE(GCC) */
#endif

/* Excess initializer elements for a struct, array, or scalar warn. */
#ifdef TEST2
unsigned char b1 = sizeof ((struct s){1, 2, 3}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
unsigned char b2 = sizeof ((int[2]){1, 2, 3}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
unsigned char b3 = _Countof ((int[2]){1, 2, 3}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
typeof ((int[2]){1, 2, 3}) b4; /* WARNING(SDCC) */ /* IGNORE(GCC) */
unsigned char b5 = sizeof ((const int[2]){1, 2, 3}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
unsigned char b6 = sizeof ((int){1, 2}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
#endif

/* Incompatible pointer initializer from char * to int * warns. */
#ifdef TEST3
unsigned char p1 = sizeof ((int *[]){&c}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
unsigned char p2 = _Countof ((int *[]){&c}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
typeof ((int *[]){&c}) p3; /* WARNING(SDCC) */ /* IGNORE(GCC) */
unsigned char p4 = sizeof ((int *){&c}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
#endif

/* Valid file-scope compound literal initializers produce no diagnostics. */
#ifdef TEST4
unsigned char v1 = sizeof ((int *[]){&x, g, &g[2]});
unsigned char v2 = sizeof ((const char *[]){"ab", "cd"});
unsigned char v3 = sizeof ((char[]){"abc"});
unsigned char v4 = sizeof ((struct s){.b = 1});
unsigned char v5 = sizeof ((void (*[]) (void)){fn});
unsigned char v6 = ARRAY_SIZE (((unsigned int[]){1, 2, 3}));
unsigned char v7 = _Countof ((int[]){[3] = 1}); /* IGNORE(GCC) */
typeof ((const char *[]){"ef"}) v8; /* IGNORE(GCC) */
unsigned char v9 = sizeof (sizeof ((long[]){1, 2}));
unsigned char v10 = sizeof ((const struct s){1, 2});
unsigned char v11[sizeof ((unsigned char[]){1, 2, 3})];
#endif

/* Function-scope literals allow non-constant initializers but still warn on
   excess elements or incompatible pointers. */
#ifdef TEST5
unsigned char f1 (void)
{
  return sizeof ((int[]){x});
}

unsigned char f2 (void)
{
  return sizeof ((int[2]){1, 2, 3}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}

unsigned char f3 (void)
{
  return _Countof ((int *[]){&c}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}
#endif
