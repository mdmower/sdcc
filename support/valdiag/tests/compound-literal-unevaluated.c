/* compound-literal-unevaluated.c

   Diagnostics for compound literal initializers inside unevaluated
   sizeof and _Countof operands in functions, plus error recovery and
   source line reporting.
 */

#ifdef __SDCC
#pragma std_c2y
#endif

struct s
{
  unsigned char a;
  unsigned int b;
};

struct w
{
  unsigned char a;
  int *p;
};

char c;
int *gp;
int r;

/* Initializing an int pointer from a char pointer inside sizeof. */
#ifdef TEST1
unsigned char
p1 (void)
{
  return sizeof ((int *){&c}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}

unsigned char
p2 (unsigned char x)
{
  return x ? sizeof ((int *){&c}) : 0; /* WARNING(SDCC) */ /* IGNORE(GCC) */
}

unsigned char
p3 (void)
{
  return sizeof ((struct w){1, (int *){&c}}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}

unsigned char
p4 (void)
{
  return sizeof ((int *){&c} + 1); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}

unsigned char
p5 (unsigned char x)
{
  unsigned char i;

  for (i = 0; i < sizeof ((int *){&c}); i++) /* WARNING(SDCC) */ /* IGNORE(GCC) */
    x++;
  return x;
}
#endif

/* Out-of-range constant initializers for unsigned char in sizeof and _Countof. */
#ifdef TEST2
unsigned char
o1 (void)
{
  return sizeof ((unsigned char){300}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}

unsigned char
o2 (void)
{
  return sizeof ((unsigned char[]){300, 2}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}

unsigned char
o3 (void)
{
  return _Countof ((unsigned char[]){300, 2}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}

unsigned char
o4 (void)
{
  return sizeof ((struct s){300, 2}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}
#endif

/* Implicit integer-to-pointer and pointer-to-integer conversions. */
#ifdef TEST3
unsigned char
i1 (void)
{
  return sizeof ((int *){5}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}

unsigned char
i2 (void)
{
  return sizeof ((int){gp}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}

unsigned char
i3 (void)
{
  return _Countof ((int *[]){5}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}

unsigned char
i4 (void)
{
  return sizeof ((struct s){.b = gp}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}
#endif

/* Invalid void compound literal inside sizeof. */
#ifdef TEST4
void
v1 (void)
{
  r = sizeof ((void){}); /* ERROR(SDCC) */ /* IGNORE(GCC) */
}
#endif

/* Valid initializers expecting no diagnostics; sizeof does not read y. */
#ifdef TEST5
int two (int a, int b);

unsigned char
n1 (int x)
{
  return sizeof ((int[]){x, 2});
}

unsigned char
n2 (void)
{
  int y;

  return sizeof ((int[]){y, 2});
}

unsigned char
n3 (void)
{
  return sizeof ((const char *[]){"ab", "cd"});
}

unsigned char
n4 (void)
{
  return _Countof ((int *[]){gp, 0}); /* IGNORE(GCC) */
}

unsigned char
n5 (void)
{
  return sizeof ((int[]){two (1, 2), 2});
}
#endif

/* Errors inside ?: operands involving a compound literal or comma
   operator must not abort compilation before later functions are checked. */
#ifdef TEST6
int two (int a, int b); /* IGNORE(GCC) */

void
e1 (int x)
{
  r = x ? two ((int){1}) : 0; /* ERROR */
}

void
e2 (int x)
{
  r = x ? (0, gp * 2) : 0; /* ERROR */
}

void
e3 (int x)
{
  r = x + nosuch; /* ERROR */
}
#endif

/* Warning for a scalar compound literal initializer must report the
   literal's line number rather than -:0. */
#ifdef TEST7
unsigned char
s1 (void)
{
  return sizeof ((char *){"ab"}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}
#endif
