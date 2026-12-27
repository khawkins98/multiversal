/* Public Navigation Services Reference: invocation arguments, UPP last,
 * and Boolean preview/filter results. No Apple headers are required. */
#include <Navigation.h>

static pascal void event(NavEventCallbackMessage message, NavCBRecPtr record,
                         void *data)
{
    (void)message; (void)record; (void)data;
}
static pascal Boolean preview(NavCBRecPtr record, void *data)
{
    (void)record; (void)data;
    return true;
}
static pascal Boolean filter(AEDesc *item, void *info, void *data,
                            NavFilterModes mode)
{
    (void)item; (void)info; (void)data; (void)mode;
    return false;
}

/* Taking addresses enforces the helper return types and argument order. */
void (*invoke_event)(NavEventCallbackMessage, NavCBRecPtr, void *, NavEventUPP)
    = InvokeNavEventUPP;
Boolean (*invoke_preview)(NavCBRecPtr, void *, NavPreviewUPP)
    = InvokeNavPreviewUPP;
Boolean (*invoke_filter)(AEDesc *, void *, void *, NavFilterModes,
                         NavObjectFilterUPP) = InvokeNavObjectFilterUPP;

Boolean invoke_callbacks(NavCBRecPtr record, AEDesc *item, void *data)
{
    NavEventUPP e = NewNavEventUPP(event);
    NavPreviewUPP p = NewNavPreviewUPP(preview);
    NavObjectFilterUPP f = NewNavObjectFilterUPP(filter);
    Boolean result;
    InvokeNavEventUPP(0, record, data, e);
    result = InvokeNavPreviewUPP(record, data, p);
    result = result && InvokeNavObjectFilterUPP(item, 0, data, 0, f);
    DisposeNavEventUPP(e);
    DisposeNavPreviewUPP(p);
    DisposeNavObjectFilterUPP(f);
    return result;
}
