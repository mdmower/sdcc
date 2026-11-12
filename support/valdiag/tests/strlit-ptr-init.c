/* strlit-ptr-init.c

   Initializing a pointer to void with a string literal must compile without
   diagnostics, including pointers to code memory on mcs51 (which must not
   trigger warning 18, "Initializer different levels of indirections").
 */

#ifdef TEST1
const void *p = "AB";
const void * const cp = "CD";
#ifdef __SDCC_mcs51
const void __code *q = "EF";
const void __code * const cq = "GH";
#endif
#endif
