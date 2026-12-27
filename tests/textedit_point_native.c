/* Original native aggregate-return fixture, compiled in its own unit. */
#include <TextEdit.h>
Point textedit_native_result(short vertical, short horizontal)
{
    Point result;
    result.v = vertical;
    result.h = horizontal;
    return result;
}
