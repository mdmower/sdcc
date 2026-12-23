/* bug-4383.c

   Verify duplicate, overlap, and empty-range diagnostics for 32-bit and
   64-bit switch cases and case ranges.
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
/* Distinct 64-bit cases sharing low 32 bits compile cleanly. */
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
/* Duplicate 64-bit case values with different signedness. */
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
/* Single case falling inside an earlier 64-bit range. */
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
/* Two 64-bit ranges overlapping at a shared endpoint. */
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
/* Valid ranges across 0x80000000 and 0x8000000000000000, alongside
   32-bit cases matching only the low 32 bits of those ranges. */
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
/* Empty range with lower bound greater than upper bound. */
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
/* Values that collide once converted to at most 32 bits. */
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
/* Case colliding with a range after 32-bit conversion. */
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
/* Values that collide once converted to 64 bits. */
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
/* Overlapping ranges after conversion to 32 bits. */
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
/* Ranges that become empty once bounds in 0x80000000..0xffffffff are
   converted to the 32-bit condition type. */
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
/* On signed 32-bit long, wrapped bounds keep both ranges non-empty and
   leave 7 outside the second range. */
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
/* On 64-bit long long, bounds do not wrap, so 7 falls inside the range. */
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
