#include <DataBrowser.h>
#include <stddef.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(kDataBrowserLatestCallbacks==0,"published callback structure version");
CHECK(sizeof(DataBrowserCallbacks)==44 && offsetof(DataBrowserCallbacks,version)==0,"ten opaque pointer slots after version");
CHECK(sizeof(DataBrowserItemDataUPP)==4 && offsetof(DataBrowserCallbacks,u.v1.itemDataCallback)==4,"itemDataCallback offset");
CHECK(sizeof(DataBrowserItemCompareUPP)==4 && offsetof(DataBrowserCallbacks,u.v1.itemCompareCallback)==8,"itemCompareCallback offset");
CHECK(sizeof(DataBrowserItemNotificationUPP)==4 && offsetof(DataBrowserCallbacks,u.v1.itemNotificationCallback)==12,"itemNotificationCallback offset");
CHECK(sizeof(DataBrowserAddDragItemUPP)==4 && offsetof(DataBrowserCallbacks,u.v1.addDragItemCallback)==16,"addDragItemCallback offset");
CHECK(sizeof(DataBrowserAcceptDragUPP)==4 && offsetof(DataBrowserCallbacks,u.v1.acceptDragCallback)==20,"acceptDragCallback offset");
CHECK(sizeof(DataBrowserReceiveDragUPP)==4 && offsetof(DataBrowserCallbacks,u.v1.receiveDragCallback)==24,"receiveDragCallback offset");
CHECK(sizeof(DataBrowserPostProcessDragUPP)==4 && offsetof(DataBrowserCallbacks,u.v1.postProcessDragCallback)==28,"postProcessDragCallback offset");
CHECK(sizeof(DataBrowserItemHelpContentUPP)==4 && offsetof(DataBrowserCallbacks,u.v1.itemHelpContentCallback)==32,"itemHelpContentCallback offset");
CHECK(sizeof(DataBrowserGetContextualMenuUPP)==4 && offsetof(DataBrowserCallbacks,u.v1.getContextualMenuCallback)==36,"getContextualMenuCallback offset");
CHECK(sizeof(DataBrowserSelectContextualMenuUPP)==4 && offsetof(DataBrowserCallbacks,u.v1.selectContextualMenuCallback)==40,"selectContextualMenuCallback offset");
static OSStatus data_callback(ControlRef browser,DataBrowserItemID item,DataBrowserPropertyID property,DataBrowserItemDataRef data,Boolean setValue){(void)browser;(void)item;(void)property;(void)data;(void)setValue;return 0;}
static Boolean compare_callback(ControlRef browser,DataBrowserItemID one,DataBrowserItemID two,DataBrowserPropertyID property){(void)browser;(void)property;return one<two;}
static OSStatus (*volatile init_callbacks)(DataBrowserCallbacks*)=InitDataBrowserCallbacks;
static OSStatus (*volatile set_callbacks)(ControlRef,const DataBrowserCallbacks*)=SetDataBrowserCallbacks;
static DataBrowserItemDataUPP (*volatile new_data)(DataBrowserItemDataProcPtr)=NewDataBrowserItemDataUPP;
static DataBrowserItemCompareUPP (*volatile new_compare)(DataBrowserItemCompareProcPtr)=NewDataBrowserItemCompareUPP;
static void (*volatile dispose_data)(DataBrowserItemDataUPP)=DisposeDataBrowserItemDataUPP;
static void (*volatile dispose_compare)(DataBrowserItemCompareUPP)=DisposeDataBrowserItemCompareUPP;
/* Constructors transfer owned opaque handles to the caller; no descriptor is synthesized. */
DataBrowserItemDataUPP construct_data_callback(void){return new_data(data_callback);}
DataBrowserItemCompareUPP construct_compare_callback(void){return new_compare(compare_callback);}
/* The client keeps these supplied UPPs alive while the control can invoke them. */
OSStatus configure_callbacks(ControlRef browser,DataBrowserCallbacks *callbacks,DataBrowserItemDataUPP data,DataBrowserItemCompareUPP compare){
 callbacks->version=kDataBrowserLatestCallbacks;
 OSStatus status=init_callbacks(callbacks);
 if(status) return status;
 callbacks->u.v1.itemDataCallback=data;
 callbacks->u.v1.itemCompareCallback=compare;
 return set_callbacks(browser,callbacks);
}
int main(void){return init_callbacks==0 || set_callbacks==0 || new_data==0 || new_compare==0 || dispose_data==0 || dispose_compare==0;}
