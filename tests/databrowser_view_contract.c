#include <DataBrowser.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(sizeof(DataBrowserViewStyle)==4,"32-bit view style");
CHECK(kDataBrowserListView==0x6c737476,"list view FourCC");
CHECK(kDataBrowserColumnView==0x636c6d76,"column view FourCC");
static OSStatus (*volatile createBrowser)(WindowRef,const Rect*,DataBrowserViewStyle,ControlRef*)=CreateDataBrowserControl;
static OSStatus (*volatile getStyle)(ControlRef,DataBrowserViewStyle*)=GetDataBrowserViewStyle;
static OSStatus (*volatile setStyle)(ControlRef,DataBrowserViewStyle)=SetDataBrowserViewStyle;
int main(void){return createBrowser==0||getStyle==0||setStyle==0;}
