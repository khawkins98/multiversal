#include <Quickdraw.h>
/* Exact pre-carrier macros: the optimized GCC bounds regression control. */
#ifdef LOWMEM_BASELINE_ACCESS
#undef LMGetHiliteRGB
#undef LMSetHiliteRGB
#define LMGetHiliteRGB() (*(RGBColor*)0x0DA0)
#define LMSetHiliteRGB(val) (*(RGBColor*)0x0DA0 = val)
#endif
RGBColor read_hilite(void) { return LMGetHiliteRGB(); }
void write_hilite(RGBColor value) { LMSetHiliteRGB(value); }
RGBColor *address_hilite(void) { return &LMGetHiliteRGB(); }
unsigned long read_hilite_twice(void)
{
    unsigned long first = LMGetHiliteRGB().red;
    return first + LMGetHiliteRGB().red;
}
void copy_hilite(void) { RGBColor value = LMGetHiliteRGB(); LMSetHiliteRGB(value); }
