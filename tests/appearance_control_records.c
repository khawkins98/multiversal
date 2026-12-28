#include <Multiverse.h>
#include <stddef.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(sizeof(ControlFontStyleRec)==24,"classic control font record");
CHECK(offsetof(ControlFontStyleRec,flags)==0 && offsetof(ControlFontStyleRec,font)==2 && offsetof(ControlFontStyleRec,size)==4,"font fields");
CHECK(offsetof(ControlFontStyleRec,style)==6 && offsetof(ControlFontStyleRec,mode)==8 && offsetof(ControlFontStyleRec,just)==10,"style fields");
CHECK(offsetof(ControlFontStyleRec,foreColor)==12 && offsetof(ControlFontStyleRec,backColor)==18,"color fields");
CHECK(sizeof(ControlContentType)==2,"signed 16-bit content discriminator");
CHECK(sizeof(ControlButtonContentInfo)==6 && offsetof(ControlButtonContentInfo,u)==2,"classic content union packing");
CHECK(kControlContentTextOnly==0 && kControlContentIconRef==132,"content type identifiers");
void control_icon_content(ControlButtonContentInfo *content,IconRef icon){content->contentType=kControlContentIconRef;content->u.iconRef=icon;}
