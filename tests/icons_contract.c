/* Original checks derived from public Apple reference facts. */
#include <Icons.h>
#define CHECK(n,e) typedef char n[(e)?1:-1]
CHECK(icon_width, sizeof(IconRef)==4);
CHECK(flags_width, sizeof(IconServicesUsageFlags)==4);
CHECK(flags_unsigned, (IconServicesUsageFlags)-1 > 0);
CHECK(normal_usage, kIconServicesNormalUsageFlag == 0);
OSErr (pascal *get_icon)(const FSSpec *, IconRef *, int16_t *) = GetIconRefFromFile;
OSErr (pascal *release_icon)(IconRef) = ReleaseIconRef;
OSErr (pascal *plot_icon)(const Rect *, IconAlignmentType, IconTransformType, IconServicesUsageFlags, IconRef) = PlotIconRef;
#ifdef REJECT_SIGNATURE
OSStatus (pascal *bad)(IconRef) = ReleaseIconRef;
#endif
#ifdef REJECT_OPAQUE
CHECK(opaque_must_be_incomplete, sizeof(*((IconRef)0)) > 0);
#endif
int main(void) { return get_icon == 0 || release_icon == 0 || plot_icon == 0; }
