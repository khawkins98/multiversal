#include <DataBrowser.h>
static OSStatus (*volatile sort_container)(ControlRef,DataBrowserItemID,Boolean)=SortDataBrowserContainer;
int main(void){return sort_container==0;}
