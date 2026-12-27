/* Public Point result contract from Inside Macintosh: Text, TextEdit.
 * Compile separately from textedit_point_native.c, without LTO. */
#include <TextEdit.h>

extern Point textedit_native_result(short vertical, short horizontal);

Point textedit_point_at(INTEGER offset, TEHandle text)
{
    return TEGetPoint(offset, text);
}

#if TARGET_CPU_PPC || defined(TEXTEDIT_POINT_68K_ADDRESS)
/* Native imports support address-taking. The 68K trap declaration remains
 * inline-only; this change does not add a 68K addressable library symbol. */
typedef pascal Point (*TextEditPointFunction)(INTEGER, TEHandle);
TextEditPointFunction textedit_point_function = TEGetPoint;
#endif

#ifdef TEXTEDIT_POINT_REJECT_SCALAR
LONGINT textedit_bad_scalar(INTEGER offset, TEHandle text)
{
    return TEGetPoint(offset, text);
}
#endif

int main(void)
{
    struct { unsigned long before; Point point; unsigned long after; } result;
    result.before = 0x1234ABCDUL;
    result.after = 0xABCD1234UL;
    result.point = textedit_native_result(-731, 1237);
#ifdef TEXTEDIT_POINT_68K_ADDRESS
    if (!textedit_point_function) return 1;
#endif
    return result.point.v != -731 || result.point.h != 1237 ||
           result.before != 0x1234ABCDUL || result.after != 0xABCD1234UL;
}
