#include <DataBrowser.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(sizeof(DataBrowserItemDataRef)==4,"opaque item data pointer");
static OSStatus (*volatile add_items)(ControlRef,DataBrowserItemID,ItemCount,const DataBrowserItemID*,DataBrowserPropertyID)=AddDataBrowserItems;
static OSStatus (*volatile set_text)(DataBrowserItemDataRef,CFStringRef)=SetDataBrowserItemDataText;
static OSStatus (*volatile set_icon)(DataBrowserItemDataRef,IconRef)=SetDataBrowserItemDataIcon;
int main(void){return add_items==0 || set_text==0 || set_icon==0;}
