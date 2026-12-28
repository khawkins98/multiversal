#include <Multiverse.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(sizeof(ControlPartCode)==2 && sizeof(EventModifiers)==2 && sizeof(Point)==4,"published classic click scalar widths");
CHECK((EventModifiers)-1==0xFFFF,"unsigned event modifier bits");
#ifdef REJECT_SIGNED_MODIFIERS
ControlPartCode (*signed_modifiers)(ControlRef,Point,SInt16,ControlActionUPP)=HandleControlClick;
int main(void){return signed_modifiers==0;}
#else
static ControlPartCode (*volatile click)(ControlRef,Point,EventModifiers,ControlActionUPP)=HandleControlClick;
int main(void){return click==0;}
#endif
