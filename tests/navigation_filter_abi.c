/* Navigation Services Reference: NavFilterModes is SInt16. */
#include <Navigation.h>

typedef char filter_mode_width[sizeof(NavFilterModes) == 2 ? 1 : -1];
typedef char filter_mode_signed[(NavFilterModes)-1 < 0 ? 1 : -1];
#if TARGET_RT_MAC_CFM
typedef char filter_mode_procinfo[uppNavObjectFilterProcInfo == 0x2FD0 ? 1 : -1];
#endif

/* A public function keeps its Pascal epilogue available for inspection at O2. */
#ifdef __cplusplus
extern "C" {
#endif
pascal Boolean NavigationFilterABI(AEDesc *item, void *info, void *user,
                                  NavFilterModes mode)
{
    (void)item; (void)info; (void)user;
    return mode < 0;
}
#ifdef __cplusplus
}
#endif

/* Enforce the scalar type independently of the callback typedef. */
typedef pascal Boolean (*SignedShortFilter)(AEDesc *, void *, void *, int16_t);
SignedShortFilter signed_short_filter = NavigationFilterABI;
NavObjectFilterProcPtr declared_filter = NavigationFilterABI;

#ifdef NAV_FILTER_REJECT_OLD_WIDTH
static pascal Boolean OldWidthFilter(AEDesc *item, void *info, void *user,
                                    uint32_t mode)
{
    (void)item; (void)info; (void)user; (void)mode;
    return false;
}
NavObjectFilterProcPtr incompatible_filter = OldWidthFilter;
#endif
