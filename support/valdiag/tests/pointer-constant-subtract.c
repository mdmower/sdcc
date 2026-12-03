/* pointer-constant-subtract.c

   Subtracting an integer constant from a constant void * runs the same
   pointer-arithmetic checks as addition and emits warning 178 for the
   size of void.
 */

#ifdef __SDCC
/* Suppress warning 88 (W_LITERAL_GENERIC) when casting literals to generic pointers. */
#pragma disable_warning 88
#endif

#ifdef TEST1
void *p;

void f (void)
{
  p = (void *) 0x4000 + 0x100; /* WARNING */
  p = (void *) 0x4000 - 0x100; /* WARNING */
}
#endif
