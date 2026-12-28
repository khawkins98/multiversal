#include <DataBrowser.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(sizeof(DataBrowserPropertyFlags)==4 && sizeof(DataBrowserListViewPropertyFlags)==4 && sizeof(DataBrowserTableViewPropertyFlags)==4,"32-bit flag carriers");
CHECK(kDataBrowserPropertyIsMutable==1 && kDataBrowserPropertyIsEditable==kDataBrowserPropertyIsMutable && kDataBrowserDefaultPropertyFlags==0,"editable alias and defaults");
CHECK(kDataBrowserUniversalPropertyFlagsMask==0xFF && kDataBrowserUniversalPropertyFlags==0xFF,"universal range");
CHECK(kDataBrowserPropertyFlagsOffset==8 && kDataBrowserPropertyFlagsMask==(0xFFu<<8),"modifier range");
CHECK(kDataBrowserDoNotTruncateText==(3u<<8) && kDataBrowserTruncateTextAtEnd==(2u<<8) && kDataBrowserTruncateTextAtStart==(1u<<8) && kDataBrowserTruncateTextMiddle==0,"text modifier values");
CHECK(kDataBrowserViewSpecificFlagsOffset==16 && kDataBrowserViewSpecificFlagsMask==(0xFFu<<16),"view-specific range");
CHECK(kDataBrowserTableViewSelectionColumn==(1u<<16) && kDataBrowserListViewSelectionColumn==kDataBrowserTableViewSelectionColumn,"selection column alias");
CHECK(kDataBrowserListViewMovableColumn==(1u<<17) && kDataBrowserListViewSortableColumn==(1u<<18),"classic list column flags");
CHECK(kDataBrowserListViewDefaultColumnFlags==((1u<<17)|(1u<<18)),"combined list default");
DataBrowserPropertyFlags column_flags(void){return kDataBrowserPropertyIsEditable|kDataBrowserTruncateTextAtEnd|kDataBrowserListViewSortableColumn;}
