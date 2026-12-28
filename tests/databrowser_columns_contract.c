#include <DataBrowser.h>
#include <stddef.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(sizeof(DataBrowserPropertyDesc)==12,"three 32-bit property fields");
CHECK(offsetof(DataBrowserPropertyDesc,propertyType)==4 && offsetof(DataBrowserPropertyDesc,propertyFlags)==8,"property fields");
CHECK(sizeof(DataBrowserListViewHeaderDesc)==46,"version-zero classic list header");
CHECK(offsetof(DataBrowserListViewHeaderDesc,minimumWidth)==4 && offsetof(DataBrowserListViewHeaderDesc,maximumWidth)==6 && offsetof(DataBrowserListViewHeaderDesc,titleOffset)==8,"header dimensions");
CHECK(offsetof(DataBrowserListViewHeaderDesc,titleString)==10 && offsetof(DataBrowserListViewHeaderDesc,initialOrder)==14,"title and sort fields");
CHECK(offsetof(DataBrowserListViewHeaderDesc,btnFontStyle)==16 && offsetof(DataBrowserListViewHeaderDesc,btnContentInfo)==40,"nested Appearance records");
CHECK(sizeof(DataBrowserListViewColumnDesc)==58 && offsetof(DataBrowserListViewColumnDesc,headerBtnDesc)==12,"classic packed column description");
CHECK(kDataBrowserListViewLatestHeaderDesc==0 && kDataBrowserListViewAppendColumn==-1,"version and append constants");
CHECK(kDataBrowserTextType==0x74657874 && kDataBrowserIconAndTextType==0x7469636E,"display FourCCs");
static OSStatus (*volatile add_column)(ControlRef,DataBrowserListViewColumnDesc*,DataBrowserTableViewColumnIndex)=AddDataBrowserListViewColumn;
int main(void){return add_column==0;}
