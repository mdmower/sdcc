/* bug-3357.c

   Check diagnostics for function redeclarations after a definition.
   A second definition after a redeclaration must be rejected for both
   external and static functions, while declarations before and after
   a single definition are valid.
 */

#ifdef TEST1
int f (int c)
{
  return c;
}

int f (int c);

int f (int c) /* ERROR */
{
  return c + 1;
}
#endif

#ifdef TEST2
/* Surrounding a single definition with declarations produces no diagnostic. */
int g (int c);

int g (int c)
{
  return c;
}

int g (int c);
extern int g (int c);
#endif

#ifdef TEST3
static int h (int c)
{
  return c;
}

static int h (int c);

static int h (int c) /* ERROR */
{
  return c + 1;
}

int i (void)
{
  return h (1);
}
#endif
