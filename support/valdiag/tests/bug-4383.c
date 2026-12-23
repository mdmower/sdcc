/* bug-4383.c

   Case values are compared by their whole values. Values that differ above
   bit 31 are different cases for a condition of more than 32 bits, and a
   case range may have 0x7fffffff and 0x80000000.
 */

long long x;
unsigned long long u;
unsigned long w;
long l;
int i;

#ifdef __SDCC
#pragma std_c2y
#elif defined(__GNUC__)
/* GCC implements case ranges as an extension. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif

#ifdef TEST1
/* Case values with equal low 32 bits are valid. */
char foo (void)
{
  switch (x)
    {
      case 0x100000000LL:
        return 1;
      case 0LL:
        return 2;
      case -0x100000000LL:
        return 3;
      case 0x1ffffffffLL:
        return 4;
      case -1:
        return 5;
      default:
        return 0;
    }
}
#endif

#ifdef TEST2
/* One value above 32 bits in two cases, with two types. */
char foo (void)
{
  switch (x)
    {
      case 0x100000000LL:       /* IGNORE */
        return 1;
      case 0x100000000ULL:      /* ERROR */
        return 2;
      default:
        return 0;
    }
}
#endif

#ifdef TEST3
/* A case inside an earlier range above 32 bits. */
char foo (void)
{
  switch (x)
    {
      case 0x100000000LL ... 0x100000010LL:     /* IGNORE */
        return 1;
      case 0x100000008LL:       /* ERROR */
        return 2;
      default:
        return 0;
    }
}
#endif

#ifdef TEST4
/* A range that starts inside an earlier range above 32 bits. */
char foo (void)
{
  switch (u)
    {
      case 0x7ffffffffffffff0ULL ... 0x8000000000000010ULL:     /* IGNORE */
        return 1;
      case 0x8000000000000010ULL ... 0x8000000000000020ULL:     /* ERROR */
        return 2;
      default:
        return 0;
    }
}
#endif

#ifdef TEST5
/* Ranges across 0x80000000 and across 0x8000000000000000 are valid, and so
   are cases with the low 32 bits of their values. */
char foo (void)
{
  switch (w)
    {
      case 0x7ffffff0 ... 0x80000010:
        return 1;
      default:
        return 0;
    }
}

char bar (void)
{
  switch (u)
    {
      case 0x7ffffffffffffff0ULL ... 0x8000000000000010ULL:
        return 1;
      case 0x8000000000000011ULL:
        return 2;
      case 0xfffffff0:
        return 3;
      case 0x10 ... 0x20:
        return 4;
      default:
        return 0;
    }
}
#endif

#ifdef TEST6
/* A range whose first value is above its last value is empty. */
char foo (void)
{
  switch (w)
    {
      case 3000000000 ... 2:    /* WARNING */
        return 1;               /* IGNORE */
      default:
        return 0;
    }
}
#endif

#ifdef TEST7
char foo (void)
{
  switch (u)
    {
      case 0x8000000000000000ULL ... 0x7fffffffffffffffULL:     /* WARNING */
        return 1;               /* IGNORE */
      default:
        return 0;
    }
}
#endif

#ifdef TEST8
/* The conversion to a type of at most 32 bits makes these values equal. */
char foo (void)
{
  switch (i)
    {
      case -1:                  /* IGNORE */
        return 1;
      case 0xffffffff:          /* ERROR */
        return 2;
      default:
        return 0;
    }
}
#endif

#ifdef TEST9
/* A value of a range after the conversion to a type of 32 bits. */
char foo (void)
{
  switch (l)
    {
      case -5 ... -2:           /* IGNORE */
        return 1;
      case 0xfffffffc:          /* ERROR */
        return 2;
      default:
        return 0;
    }
}
#endif

#ifdef TEST10
/* The conversion to a type of 64 bits makes these values equal. */
char foo (void)
{
  switch (x)
    {
      case 0xffffffffffffffffULL:       /* IGNORE */
        return 1;
      case -1:                  /* ERROR */
        return 2;
      default:
        return 0;
    }
}
#endif

#ifdef TEST11
/* A range that has a value of an earlier range after the conversion to a
   type of 32 bits. */
char foo (void)
{
  switch (w)
    {
      case 0x7ffffff0 ... 0x80000010:   /* IGNORE */
        return 1;
      case -0x80000000LL ... -0x7ffffff0LL:     /* ERROR */
        return 2;
      default:
        return 0;
    }
}
#endif

#ifdef TEST12
/* One bound of the range is from 0x80000000 to 0xffffffff. The conversion
   to the type of the condition puts the first value above the last value. */
char foo (void)
{
  switch (l)
    {
      case 0x7ffffff0 ... 0x80000010:   /* WARNING(SDCC) */
        return 1;               /* IGNORE */
      default:
        return 0;
    }
}

char bar (void)
{
  switch (w)
    {
      case 0xfffffff0 ... 5:    /* WARNING */
        return 1;               /* IGNORE */
      default:
        return 0;
    }
}
#endif

#ifdef TEST13
/* The conversion to a signed type of 32 bits puts the first value of each
   range below its last value, and 7 is not a value of the second range. */
char foo (void)
{
  switch (l)
    {
      case 0xfffffff0 ... 5:    /* IGNORE(GCC) */
        return 1;
      case -50 ... 0xffffffe0:  /* IGNORE(GCC) */
        return 2;
      case 7:                   /* IGNORE(GCC) */
        return 3;
      default:
        return 0;
    }
}
#endif

#ifdef TEST14
/* With a condition of 64 bits, the bounds keep their values, and 7 is a
   value of the range. */
char foo (void)
{
  switch (x)
    {
      case -50 ... 0xffffffe0:  /* IGNORE */
        return 1;
      case 7:                   /* ERROR */
        return 2;
      default:
        return 0;
    }
}
#endif
