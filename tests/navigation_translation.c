/* Translation policies from the February 1998 reference, pp. 61-62. */
#include <Navigation.h>
#define CHECK(name, expression) typedef char name[(expression) ? 1 : -1]
CHECK(policy_width, sizeof(NavTranslationOptions) == 4);
CHECK(policy_unsigned, (NavTranslationOptions)-1 > 0);
CHECK(in_place, kNavTranslateInPlace == 0);
CHECK(copy, kNavTranslateCopy == 1);

/* The caller owns a valid reply. No record allocation or layout is assumed.
   Manual translation can preserve the original; save completion uses in-place. */
OSErr navigation_translate(NavReplyRecord *reply, Boolean preserveOriginal)
{
    NavTranslationOptions policy = preserveOriginal ? kNavTranslateCopy :
                                                    kNavTranslateInPlace;
    return NavTranslateFile(reply, policy);
}
OSErr navigation_complete_save(NavReplyRecord *reply)
{
    return NavCompleteSave(reply, kNavTranslateInPlace);
}
