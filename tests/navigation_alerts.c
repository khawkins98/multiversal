/* Public Navigation Services Reference alert constants. Compile as C and C++. */
#include <Navigation.h>
#define CHECK(name, expression) typedef char name[(expression) ? 1 : -1]
CHECK(save_other, kNavSaveChangesOther == 0);
CHECK(save_close, kNavSaveChangesClosingDocument == 1);
CHECK(save_quit, kNavSaveChangesQuittingApplication == 2);
CHECK(reply_save, kNavAskSaveChangesSave == 1);
CHECK(reply_cancel, kNavAskSaveChangesCancel == 2);
CHECK(reply_dont_save, kNavAskSaveChangesDontSave == 3);
CHECK(reply_discard, kNavAskDiscardChanges == 1);
CHECK(reply_keep, kNavAskDiscardChangesCancel == 2);
CHECK(action_width, sizeof(NavAskSaveChangesAction) == 4);
CHECK(save_reply_width, sizeof(NavAskSaveChangesResult) == 4);
CHECK(discard_reply_width, sizeof(NavAskDiscardChangesResult) == 4);

/* Verify that the named constants work with the existing classic API types. */
OSErr navigation_close_alert(NavDialogOptions *options,
                            NavAskSaveChangesResult *reply)
{
    return NavAskSaveChanges(options, kNavSaveChangesClosingDocument, reply,
                             (NavEventUPP)0, (void *)0);
}

Boolean navigation_should_save(NavAskSaveChangesResult reply)
{
    return reply == kNavAskSaveChangesSave;
}

Boolean navigation_should_discard(NavAskDiscardChangesResult reply)
{
    return reply == kNavAskDiscardChanges;
}
