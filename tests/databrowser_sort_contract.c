#include <DataBrowser.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(sizeof(DataBrowserPropertyID)==4,"32-bit column identity");
CHECK(sizeof(DataBrowserSortOrder)==2,"16-bit sorting order");
CHECK(kDataBrowserOrderUndefined==0 && kDataBrowserOrderIncreasing==1 && kDataBrowserOrderDecreasing==2,"sorting values");
static OSStatus (*volatile get_order)(ControlRef,DataBrowserSortOrder*)=GetDataBrowserSortOrder;
static OSStatus (*volatile set_order)(ControlRef,DataBrowserSortOrder)=SetDataBrowserSortOrder;
static OSStatus (*volatile get_property)(ControlRef,DataBrowserPropertyID*)=GetDataBrowserSortProperty;
static OSStatus (*volatile set_property)(ControlRef,DataBrowserPropertyID)=SetDataBrowserSortProperty;
int main(void){return get_order==0 || set_order==0 || get_property==0 || set_property==0;}
