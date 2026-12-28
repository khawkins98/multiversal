#include <DataBrowser.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(sizeof(DataBrowserTableViewColumnID)==4,"32-bit column identity");
CHECK(sizeof(DataBrowserTableViewHiliteStyle)==4,"32-bit highlighting style");
CHECK(sizeof(UInt16)==2 && sizeof(Boolean)==1,"pixel dimensions and geometry flags");
CHECK(kDataBrowserTableViewMinimalHilite==0 && kDataBrowserTableViewFillHilite==1,"documented highlighting styles");
static OSStatus (*volatile metric0)(ControlRef,UInt16*)=GetDataBrowserTableViewColumnWidth;
static OSStatus (*volatile metric1)(ControlRef,UInt16)=SetDataBrowserTableViewColumnWidth;
static OSStatus (*volatile metric2)(ControlRef,UInt16*)=GetDataBrowserTableViewRowHeight;
static OSStatus (*volatile metric3)(ControlRef,UInt16)=SetDataBrowserTableViewRowHeight;
static OSStatus (*volatile metric4)(ControlRef,DataBrowserTableViewColumnID,UInt16*)=GetDataBrowserTableViewNamedColumnWidth;
static OSStatus (*volatile metric5)(ControlRef,DataBrowserTableViewColumnID,UInt16)=SetDataBrowserTableViewNamedColumnWidth;
static OSStatus (*volatile metric6)(ControlRef,Boolean*,Boolean*)=GetDataBrowserTableViewGeometry;
static OSStatus (*volatile metric7)(ControlRef,Boolean,Boolean)=SetDataBrowserTableViewGeometry;
static OSStatus (*volatile metric8)(ControlRef,DataBrowserTableViewHiliteStyle*)=GetDataBrowserTableViewHiliteStyle;
static OSStatus (*volatile metric9)(ControlRef,DataBrowserTableViewHiliteStyle)=SetDataBrowserTableViewHiliteStyle;
int main(void){return metric0==0 || metric1==0 || metric2==0 || metric3==0 || metric4==0 || metric5==0 || metric6==0 || metric7==0 || metric8==0 || metric9==0;}
