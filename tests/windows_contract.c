/* Original checks derived from public Apple reference facts. */
#include <Windows.h>
#define CHECK(n,e) typedef char n[(e)?1:-1]
CHECK(class_width, sizeof(WindowClass)==4);
CHECK(attributes_width, sizeof(WindowAttributes)==4);
CHECK(class_unsigned, (WindowClass)-1 > 0);
CHECK(attributes_unsigned, (WindowAttributes)-1 > 0);
CHECK(floating_class, kFloatingWindowClass == 5);
CHECK(document_class, kDocumentWindowClass == 6);
CHECK(no_attributes, kWindowNoAttributes == 0);
CHECK(close_attribute, kWindowCloseBoxAttribute == 1);
OSStatus (pascal *create_window)(WindowClass, WindowAttributes, const Rect *, WindowRef *) = CreateNewWindow;
OSStatus (pascal *init_floating)(void) = InitFloatingWindows;
#ifdef REJECT_SIGNATURE
OSErr (pascal *bad)(WindowClass, WindowAttributes, const Rect *, WindowRef *) = CreateNewWindow;
#endif
int main(void) { return create_window == 0 || init_floating == 0; }
