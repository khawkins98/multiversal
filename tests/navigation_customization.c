/* Compile as C and C++ for both targets. No guest execution is implied. */
#include <Navigation.h>
#define CHECK(name, expression) typedef char name[(expression) ? 1 : -1]
CHECK(selector_width, sizeof(NavCustomControlMessage) == 4);
CHECK(selector_signed, (NavCustomControlMessage)-1 < 0);
CHECK(sort_key_width, sizeof(NavSortKeyField) == 2);
CHECK(sort_order_width, sizeof(NavSortOrder) == 2);
CHECK(popup_width, sizeof(NavPopupMenuItem) == 2);
CHECK(selector_0, kNavCtlShowDesktop == 0);
CHECK(selector_1, kNavCtlSortBy == 1);
CHECK(selector_2, kNavCtlSortOrder == 2);
CHECK(selector_3, kNavCtlScrollHome == 3);
CHECK(selector_4, kNavCtlScrollEnd == 4);
CHECK(selector_5, kNavCtlPageUp == 5);
CHECK(selector_6, kNavCtlPageDown == 6);
CHECK(selector_7, kNavCtlGetLocation == 7);
CHECK(selector_8, kNavCtlSetLocation == 8);
CHECK(selector_9, kNavCtlGetSelection == 9);
CHECK(selector_10, kNavCtlSetSelection == 10);
CHECK(selector_11, kNavCtlShowSelection == 11);
CHECK(selector_12, kNavCtlOpenSelection == 12);
CHECK(selector_13, kNavCtlEjectVolume == 13);
CHECK(selector_14, kNavCtlNewFolder == 14);
CHECK(selector_15, kNavCtlCancel == 15);
CHECK(selector_16, kNavCtlAccept == 16);
CHECK(selector_17, kNavCtlIsPreviewShowing == 17);
CHECK(selector_18, kNavCtlAddControl == 18);
CHECK(selector_19, kNavCtlAddControlList == 19);
CHECK(selector_20, kNavCtlGetFirstControlID == 20);
CHECK(selector_21, kNavCtlSelectCustomType == 21);
CHECK(selector_22, kNavCtlSelectAllType == 22);
CHECK(selector_23, kNavCtlGetEditFileName == 23);
CHECK(selector_24, kNavCtlSetEditFileName == 24);
CHECK(selector_25, kNavCtlSelectEditFileName == 25);
CHECK(name_sort, kNavSortNameField == 0);
CHECK(date_sort, kNavSortDateField == 1);
CHECK(ascending, kNavSortAscending == 0);
CHECK(descending, kNavSortDescending == 1);
CHECK(known, kNavAllKnownFiles == 0);
CHECK(readable, kNavAllReadableFiles == 1);
CHECK(all_files, kNavAllFiles == 2);

/* The parameter storage has the documented width, rather than enum width.
   Stop on the first error so a caller can distinguish failed configuration. */
OSErr navigation_customize(NavContext context)
{
    NavSortKeyField key = kNavSortDateField;
    NavSortOrder order = kNavSortDescending;
    NavPopupMenuItem popup = kNavAllReadableFiles;
    OSErr error = NavCustomControl(context, kNavCtlSortBy, &key);
    if (error == 0)
        error = NavCustomControl(context, kNavCtlSortOrder, &order);
    if (error == 0)
        error = NavCustomControl(context, kNavCtlSelectAllType, &popup);
    return error;
}
