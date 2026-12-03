/* pointer-constant-subtract.c

   An integer constant that is subtracted from a pointer constant gets the
   checks of an integer constant that is added. For a pointer to void the
   compiler warns that it takes the size of void as 1.
 */

#ifdef __SDCC
/* warning 88 is for the cast of a literal to a generic pointer */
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
