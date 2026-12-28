#include <DataBrowser.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(sizeof(DataBrowserItemID)==4,"32-bit item identity");
CHECK(sizeof(DataBrowserSelectionAnchorDirection)==4,"32-bit direction");
CHECK(sizeof(DataBrowserSetOption)==4,"32-bit selection operation");
CHECK(kDataBrowserNoItem==0,"root/no-item identity");
CHECK(kDataBrowserSelectionAnchorUp==0 && kDataBrowserSelectionAnchorDown==1 && kDataBrowserSelectionAnchorLeft==2 && kDataBrowserSelectionAnchorRight==3,"anchor directions");
CHECK(kDataBrowserItemsAdd==0 && kDataBrowserItemsAssign==1 && kDataBrowserItemsToggle==2 && kDataBrowserItemsRemove==3,"selection operations");
static OSStatus (*volatile get_anchor)(ControlRef,DataBrowserItemID*,DataBrowserItemID*)=GetDataBrowserSelectionAnchor;
static OSStatus (*volatile move_anchor)(ControlRef,DataBrowserSelectionAnchorDirection,Boolean)=MoveDataBrowserSelectionAnchor;
static OSStatus (*volatile select_items)(ControlRef,ItemCount,const DataBrowserItemID*,DataBrowserSetOption)=SetDataBrowserSelectedItems;
OSStatus select_const_items(ControlRef browser,const DataBrowserItemID *items,ItemCount count){return select_items(browser,count,items,kDataBrowserItemsAssign);}
int main(void){return get_anchor==0 || move_anchor==0 || select_items==0;}
