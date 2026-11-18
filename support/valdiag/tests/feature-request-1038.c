/* feature-request-1038.c

   Diagnostics for overlapping case ranges, adjacent ranges, and
   out-of-range bounds when ranges are kept as bound pairs.
 */

int x;

#ifdef __SDCC
#pragma std_c2y
#elif defined(__GNUC__)
/* GCC implements case ranges as an extension. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif

#ifdef TEST1
/* Single case falling strictly inside an earlier range. */
char foo (void)
{
  switch (x)
    {
      case 100 ... 150:         /* IGNORE */
        return 1;
      case 149:                 /* ERROR */
        return 2;
      default:
        return 0;
    }
}
#endif

#ifdef TEST2
/* Single case matching the upper bound of an earlier range. */
char foo (void)
{
  switch (x)
    {
      case 100 ... 150:         /* IGNORE */
        return 1;
      case 150:                 /* ERROR */
        return 2;
      default:
        return 0;
    }
}
#endif

#ifdef TEST3
/* Range whose lower bound overlaps the upper bound of an earlier range. */
char foo (void)
{
  switch (x)
    {
      case 100 ... 150:         /* IGNORE */
        return 1;
      case 150 ... 160:         /* ERROR */
        return 2;
      default:
        return 0;
    }
}
#endif

#ifdef TEST4
/* Range extending up to an earlier single case. */
char foo (void)
{
  switch (x)
    {
      case 150:                 /* IGNORE */
        return 1;
      case 100 ... 150:         /* ERROR */
        return 2;
      default:
        return 0;
    }
}
#endif

#ifdef TEST5
/* Range completely enclosing an earlier range. */
char foo (void)
{
  switch (x)
    {
      case 120 ... 130:         /* IGNORE */
        return 1;
      case 100 ... 150:         /* ERROR */
        return 2;
      default:
        return 0;
    }
}
#endif

#ifdef TEST6
/* Adjacent single cases and ranges in arbitrary order are valid. */
char foo (void)
{
  switch (x)
    {
      case 151:
        return 1;
      case 100 ... 150:
        return 2;
      case 99:
        return 3;
      case -20 ... 98:
        return 4;
      case 152 ... 160:
        return 5;
      default:
        return 0;
    }
}
#endif

#ifdef TEST7
/* Ranges reaching the minimum or maximum of the controlling type produce no warning. */
char foo (unsigned char c)
{
  switch (c)
    {
      case 0 ... 99:
        return 1;
      case 200 ... 255:
        return 2;
      default:
        return 0;
    }
}
#endif

#ifdef TEST8
/* Range whose upper bound exceeds the controlling type's range. */
char foo (unsigned char c)
{
  switch (c)                    /* WARNING(SDCC) */
    {
      case 200 ... 256:         /* IGNORE(GCC) */
        return 1;
      default:
        return 0;
    }
}
#endif
