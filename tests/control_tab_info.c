/* Classic version-zero tab metadata; C and C++ on both targets. */
#include <Multiverse.h>
#include <stddef.h>
#define CHECK(name, expression) typedef char name[(expression) ? 1 : -1]
CHECK(tab_size, sizeof(ControlTabInfoRec) == 260);
CHECK(tab_version, offsetof(ControlTabInfoRec, version) == 0);
CHECK(tab_icon, offsetof(ControlTabInfoRec, iconSuiteID) == 2);
CHECK(tab_name, offsetof(ControlTabInfoRec, name) == 4);
CHECK(tab_string, sizeof(((ControlTabInfoRec *)0)->name) == 256);
CHECK(tab_large, kControlTabLargeProc == 128);
CHECK(tab_small, kControlTabSmallProc == 129);
CHECK(tab_rect_tag, kControlTabContentRectTag == 0x72656374);
CHECK(tab_enabled_tag, kControlTabEnabledFlagTag == 0x656e6162);
CHECK(tab_info_tag, kControlTabInfoTag == 0x74616269);

/* Negative resource IDs must remain signed. Version zero uses Pascal text. */
ControlTabInfoRec control_tab_example = { 0, -128, { 3, 'T', 'a', 'b' } };
