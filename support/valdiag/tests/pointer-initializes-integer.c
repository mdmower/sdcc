/* pointer-initializes-integer.c

   A pointer that initializes an integer member, element, or parameter of
   an inline function without a cast gets warning 155 at the line of the
   initializer. It gets warning 322 at that line as well when the integer
   type cannot represent all values of the pointer type.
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

/* Members and elements of automatic objects. */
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

/* Members and elements of compound literals. */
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

/* A member of an object with static storage duration in a function. */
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

/* An integer type that cannot represent all values of the pointer type. */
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

/* A parameter of an inline function. */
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

/* An assignment in a statement. */
#ifdef TEST6
void
e1 (void)
{
  unsigned long u;

  u = gp; /* WARNING(SDCC) */ /* IGNORE(GCC) */
  r = u;
}
#endif

/* A cast does not need a diagnostic. */
#ifdef TEST7
void
k1 (void)
{
  struct s x = {.b = (unsigned long)gp};
  unsigned long a[2] = {(unsigned long)gp, 0};

  r = x.b + a[0] + sizeof ((struct s){.b = (unsigned long)gp});
}
#endif

/* Initializers on a line after the line of the declaration or of the
   compound literal. Each gets its diagnostics at its own line only. */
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
