/* pointer-initializes-integer.c

   Verify that initializing an integer aggregate member, array element, or
   inline function parameter with a pointer inside a function reports
   warning 155 (and warning 322 when the integer type is too narrow for
   the pointer) on the initializer's line. Multi-line initializers and
   compound literals, with or without an explicit cast, must not repeat
   warning 322 on another line.
 */

struct s
{
  unsigned char a;
  unsigned long b;
};

struct n
{
  unsigned char a;
  unsigned char b;
};

int *gp;
char gc;
unsigned long r;

/* Initialize automatic struct members and array elements without a cast. */
#ifdef TEST1
void
a1 (void)
{
  struct s x = {.b = gp}; /* WARNING(SDCC) */ /* IGNORE(GCC) */

  r = x.b;
}

void
a2 (void)
{
  struct s x = {1, gp}; /* WARNING(SDCC) */ /* IGNORE(GCC) */

  r = x.b;
}

void
a3 (void)
{
  unsigned long a[2] = {gp, 0}; /* WARNING(SDCC) */ /* IGNORE(GCC) */

  r = a[0];
}

void
a4 (void)
{
  struct s x[2] = {
    {1, 2},
    {.b = gp} /* WARNING(SDCC) */ /* IGNORE(GCC) */
  };

  r = x[1].b;
}
#endif

/* Initialize compound literal members and elements, including in sizeof. */
#ifdef TEST2
void
c1 (void)
{
  r = ((struct s){.b = gp}).b; /* WARNING(SDCC) */ /* IGNORE(GCC) */
}

void
c2 (void)
{
  r = sizeof ((struct s){.b = gp}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}

void
c3 (void)
{
  r = sizeof ((unsigned long[]){gp, 0}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}
#endif

/* Initialize a function-scope static struct member without a cast. */
#ifdef TEST3
struct i
{
  unsigned char a;
  unsigned int b;
};

void
s1 (void)
{
  static struct i x = {.b = &gc}; /* WARNING(SDCC) */ /* IGNORE(GCC) */

  r = x.b;
}
#endif

/* Initialize narrow integers that cannot represent all pointer values. */
#ifdef TEST4
void
n1 (void)
{
  struct n x = {.b = gp}; /* WARNING(SDCC) */ /* DIAG(SDCC, 155) */ /* DIAG(SDCC, 322) */ /* IGNORE(GCC) */

  r = x.b;
}

void
n2 (void)
{
  unsigned char a[2] = {gp, 0}; /* WARNING(SDCC) */ /* DIAG(SDCC, 155) */ /* DIAG(SDCC, 322) */ /* IGNORE(GCC) */

  r = a[0];
}

void
n3 (void)
{
  r = sizeof ((struct n){.b = gp}); /* WARNING(SDCC) */ /* DIAG(SDCC, 155) */ /* DIAG(SDCC, 322) */ /* IGNORE(GCC) */
}
#endif

/* Pass a pointer to an integer parameter of an inline function. */
#ifdef TEST5
static inline unsigned long
same (unsigned long u) /* IGNORE(GCC) */
{
  return u;
}

void
i1 (void)
{
  r = same (gp); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}
#endif

/* Assign a pointer to an integer in a statement. */
#ifdef TEST6
void
e1 (void)
{
  unsigned long u;

  u = gp; /* WARNING(SDCC) */ /* IGNORE(GCC) */
  r = u;
}
#endif

/* Explicit casts to a wide enough integer type produce no diagnostic. */
#ifdef TEST7
void
k1 (void)
{
  struct s x = {.b = (unsigned long)gp};
  unsigned long a[2] = {(unsigned long)gp, 0};

  r = x.b + a[0] + sizeof ((struct s){.b = (unsigned long)gp});
}
#endif

/* Multi-line initializers and compound literals must report warnings
   only on the initializer or cast line, without repeating warning 322. */
#ifdef TEST8
void
m1 (void)
{
  struct n x = {
    .a = 1,
    .b = gp /* WARNING(SDCC) */ /* DIAG(SDCC, 155) */ /* DIAG(SDCC, 322) */ /* IGNORE(GCC) */
  };

  r = x.b;
}

void
m2 (void)
{
  unsigned char a[2] = {
    0,
    gp /* WARNING(SDCC) */ /* DIAG(SDCC, 155) */ /* DIAG(SDCC, 322) */ /* IGNORE(GCC) */
  };

  r = a[1];
}

void
m3 (void)
{
  r = ((struct n){
    .a = 1,
    .b = gp /* WARNING(SDCC) */ /* DIAG(SDCC, 155) */ /* DIAG(SDCC, 322) */ /* IGNORE(GCC) */
  }).b;
}

void
m4 (void)
{
  struct n x = {
    .a = 1,
    .b = (unsigned char)gp /* WARNING(SDCC) */ /* DIAG(SDCC, 322) */ /* IGNORE(GCC) */
  };

  r = x.b;
}
#endif
