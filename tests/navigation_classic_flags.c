/* Classic configuration values from the February 1998 reference, pp. 53-56. */
#include <Navigation.h>
#define CHECK(name, expression) typedef char name[(expression) ? 1 : -1]
CHECK(flags_width, sizeof(NavDialogOptionFlags) == 4);
CHECK(default_value, kNavDefaultNavDlogOptions == 0xE4);
CHECK(all_files, kNavAllFilesInPopup == 0x10);
CHECK(stationery, kNavAllowStationery == 0x20);
CHECK(invisible, kNavAllowInvisibleFiles == 0x100);
CHECK(aliases, kNavDontResolveAliases == 0x200);
CHECK(location, kNavSelectDefaultLocation == 0x400);
CHECK(readable, kNavSelectAllReadableItem == 0x800);
CHECK(default_composition, kNavDefaultNavDlogOptions ==
      (kNavDontAddTranslateItems | kNavAllowStationery |
       kNavAllowPreviews | kNavAllowMultipleFiles));
CHECK(disjoint_masks, (kNavAllFilesInPopup | kNavAllowStationery |
      kNavAllowInvisibleFiles | kNavDontResolveAliases |
      kNavSelectDefaultLocation | kNavSelectAllReadableItem) == 0xF30);

/* Configure an initialized options record without erasing unrelated settings. */
void navigation_classic_flags(NavDialogOptions *options)
{
    options->dialogOptionFlags |= kNavAllFilesInPopup | kNavAllowInvisibleFiles |
        kNavDontResolveAliases | kNavSelectDefaultLocation;
    options->dialogOptionFlags &= ~(NavDialogOptionFlags)kNavAllowStationery;
}
#ifdef NAV_REJECT_LATER_FLAG
NavDialogOptionFlags unsupported_flag = kNavSupportPackages;
#endif
