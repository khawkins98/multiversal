/* Original public-contract checks; no SDK headers or implementation samples. */
#include <Appearance.h>
#include <stddef.h>
#define CHECK(n, e) typedef char n[(e) ? 1 : -1]
CHECK(brush_width, sizeof(ThemeBrush) == 2);
CHECK(text_width, sizeof(ThemeTextColor) == 2);
CHECK(state_width, sizeof(ThemeDrawState) == 4);
CHECK(part_width, sizeof(ControlPartCode) == 2);
CHECK(brush_signed, (ThemeBrush)-1 < 0);
CHECK(text_signed, (ThemeTextColor)-1 < 0);
CHECK(part_signed, (ControlPartCode)-1 < 0);
CHECK(dialog_brush, kThemeBrushDialogBackgroundActive == 1);
CHECK(list_brush, kThemeBrushListViewBackground == 10);
CHECK(dialog_text, kThemeTextColorDialogActive == 1);
CHECK(list_text, kThemeTextColorListView == 22);
CHECK(inactive_state, kThemeStateInactive == 0);
CHECK(active_state, kThemeStateActive == 1);
CHECK(pressed_state, kThemeStatePressed == 2);

OSStatus (pascal *appearance_register)(void) = RegisterAppearanceClient;
OSStatus (pascal *appearance_unregister)(void) = UnregisterAppearanceClient;
OSStatus (pascal *appearance_window)(WindowPtr, ThemeBrush, Boolean) = SetThemeWindowBackground;
OSStatus (pascal *appearance_background)(ThemeBrush, int16_t, Boolean) = SetThemeBackground;
OSStatus (pascal *appearance_brush)(ThemeBrush, int16_t, Boolean, RGBColor *) = GetThemeBrushAsColor;
OSStatus (pascal *appearance_text)(ThemeTextColor, int16_t, Boolean, RGBColor *) = GetThemeTextColor;
OSStatus (pascal *appearance_list)(const Rect *, ThemeDrawState) = DrawThemeListBoxFrame;
OSStatus (pascal *appearance_focus)(const Rect *, Boolean) = DrawThemeFocusRect;
OSStatus (pascal *appearance_edit)(const Rect *, ThemeDrawState) = DrawThemeEditTextFrame;
OSErr (pascal *appearance_set)(ControlHandle, ControlPartCode, ResType, Size, Ptr) = SetControlData;
OSErr (pascal *appearance_get)(ControlHandle, ControlPartCode, ResType, Size, Ptr, Size *) = GetControlData;
#ifdef APPEARANCE_REJECT_NARROW_STATUS
OSErr (pascal *bad_status)(void) = RegisterAppearanceClient;
#endif
#ifdef APPEARANCE_REJECT_WIDE_PART
OSErr (pascal *bad_part)(ControlHandle, int32_t, ResType, Size, Ptr) = SetControlData;
#endif
/* Force import relocation references to every bounded API. */
int main(void) {
    return appearance_register == 0 || appearance_unregister == 0 || appearance_window == 0 ||
        appearance_background == 0 || appearance_brush == 0 || appearance_text == 0 ||
        appearance_list == 0 || appearance_focus == 0 || appearance_edit == 0 ||
        appearance_set == 0 || appearance_get == 0;
}
