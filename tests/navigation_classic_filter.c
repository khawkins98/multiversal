/* Four classic mode values: February 1998 reference, p. 62.
 * Scalar type and LocationPopup: later Navigation Services Reference. */
#include <Navigation.h>
#define CHECK(name, expression) typedef char name[(expression) ? 1 : -1]
CHECK(mode_width, sizeof(NavFilterModes) == 2);
CHECK(mode_signed, (NavFilterModes)-1 < 0);
CHECK(browser, kNavFilteringBrowserList == 0);
CHECK(favorites, kNavFilteringFavorites == 1);
CHECK(recents, kNavFilteringRecents == 2);
CHECK(shortcuts, kNavFilteringShortCutVolumes == 3);
CHECK(location, kNavFilteringLocationPopup == 4);

/* A callback can apply different policies without relying on record tails. */
static pascal Boolean classic_filter(AEDesc *item, void *info, void *user,
                                    NavFilterModes mode)
{
    (void)item;
    (void)info;
    (void)user;
    switch (mode) {
    case kNavFilteringBrowserList:
    case kNavFilteringFavorites:
    case kNavFilteringRecents:
    case kNavFilteringShortCutVolumes:
    case kNavFilteringLocationPopup:
        return 1;
    default:
        return 0;
    }
}
NavObjectFilterUPP navigation_classic_filter(void)
{
    return NewNavObjectFilterUPP(classic_filter);
}
