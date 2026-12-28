/* Independent callback contract checks. Compile as both C and C++ against
 * generated CIncludes; no Apple headers are needed.
 * Apple: Programming With Navigation Services in Mac OS 9,
 * Creating Application-Defined Functions, pp. 37-40 (Boolean decisions).
 */
#include <Navigation.h>

static pascal void event_callback(NavEventCallbackMessage message,
                                 NavCBRecPtr record, void *data)
{
    (void)message; (void)record; (void)data;
}

static pascal Boolean preview_callback(NavCBRecPtr record, void *data)
{
    (void)record; (void)data;
    return true;
}

static pascal Boolean filter_callback(AEDesc *item, void *info, void *data,
                                     NavFilterModes mode)
{
    (void)item; (void)info; (void)data; (void)mode;
    return false;
}

/* These initializers enforce the complete signatures in both languages. */
NavEventProcPtr event_proc = event_callback;
NavPreviewProcPtr preview_proc = preview_callback;
NavObjectFilterProcPtr filter_proc = filter_callback;

#ifdef __cplusplus
typedef pascal void (*ExpectedEvent)(NavEventCallbackMessage, NavCBRecPtr, void *);
typedef pascal Boolean (*ExpectedPreview)(NavCBRecPtr, void *);
typedef pascal Boolean (*ExpectedFilter)(AEDesc *, void *, void *, NavFilterModes);
/* Typed assignments preserve calling-convention checks without passing GCC's
 * attributed Pascal pointer types through template arguments. */
ExpectedEvent expected_event = event_proc;
ExpectedPreview expected_preview = preview_proc;
ExpectedFilter expected_filter = filter_proc;
#endif

#if TARGET_RT_MAC_CFM
/* Pascal encoding: parameter size slots start at bit 6. Filter modes
 * occupy two bytes; the other parameters occupy four. Boolean uses bit 4. */
typedef char event_procinfo[(uppNavEventProcInfo == 0xFC0) ? 1 : -1];
typedef char preview_procinfo[(uppNavPreviewProcInfo == 0x3D0) ? 1 : -1];
typedef char filter_procinfo[(uppNavObjectFilterProcInfo == 0x2FD0) ? 1 : -1];
#endif

/* Exercise UPP creation, including the CFM routine-descriptor macros. */
void create_callbacks(void)
{
    NavEventUPP event = NewNavEventUPP(event_callback);
    NavPreviewUPP preview = NewNavPreviewUPP(preview_callback);
    NavObjectFilterUPP filter = NewNavObjectFilterUPP(filter_callback);
    /* Non-CFM disposal is a no-op; creation still checks the signatures. */
    (void)event; (void)preview; (void)filter;
    DisposeNavEventUPP(event);
    DisposeNavPreviewUPP(preview);
    DisposeNavObjectFilterUPP(filter);
}

/* Ensure callers can consume, rather than silently discard, each decision. */
Boolean callback_decisions(NavCBRecPtr record, AEDesc *item)
{
    return preview_proc(record, 0) && filter_proc(item, 0, 0, 0);
}
