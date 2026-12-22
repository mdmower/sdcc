/* compound-literal-unevaluated.c

   In a function, the initializer of a compound literal in the operand of
   sizeof or _Countof is not evaluated. It gets the diagnostics that the
   initializer of a literal in an expression that is evaluated gets.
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

/* A pointer to char initializes a pointer to int. */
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

/* A constant that the type of the object does not have. */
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

/* An integer for a pointer and a pointer for an integer, without a cast. */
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

/* void is not an object type. */
#ifdef TEST4
void
v1 (void)
{
  r = sizeof ((void){}); /* ERROR(SDCC) */ /* IGNORE(GCC) */
}
#endif

/* Initializers that do not need a diagnostic. The operand does not read y. */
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

/* After an error in an operand of the conditional operator that has a
   compound literal or a comma operator, the compiler goes on to the next
   function. */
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

/* The diagnostics for the initializer of a scalar literal have the line of
   the literal. */
#ifdef TEST7
unsigned char
s1 (void)
{
  return sizeof ((char *){"ab"}); /* WARNING(SDCC) */ /* IGNORE(GCC) */
}
#endif
