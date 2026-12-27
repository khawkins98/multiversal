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
template<typename A, typename B> struct same_type { enum { value = 0 }; };
template<typename A> struct same_type<A, A> { enum { value = 1 }; };
typedef pascal void (*ExpectedEvent)(NavEventCallbackMessage, NavCBRecPtr, void *);
typedef pascal Boolean (*ExpectedPreview)(NavCBRecPtr, void *);
typedef pascal Boolean (*ExpectedFilter)(AEDesc *, void *, void *, NavFilterModes);
typedef char event_type[same_type<NavEventProcPtr, ExpectedEvent>::value ? 1 : -1];
typedef char preview_type[same_type<NavPreviewProcPtr, ExpectedPreview>::value ? 1 : -1];
typedef char filter_type[same_type<NavObjectFilterProcPtr, ExpectedFilter>::value ? 1 : -1];
#endif

#if TARGET_RT_MAC_CFM
/* Pascal stack-based encoding: 4-byte arguments occupy successive 2-bit
 * slots starting at bit 6; a one-byte result occupies bit 4. */
typedef char event_procinfo[(uppNavEventProcInfo == 0xFC0) ? 1 : -1];
typedef char preview_procinfo[(uppNavPreviewProcInfo == 0x3D0) ? 1 : -1];
typedef char filter_procinfo[(uppNavObjectFilterProcInfo == 0x3FD0) ? 1 : -1];
#endif

/* Exercise UPP creation, including the CFM routine-descriptor macros. */
void create_callbacks(void)
{
    NavEventUPP event = NewNavEventUPP(event_callback);
    NavPreviewUPP preview = NewNavPreviewUPP(preview_callback);
    NavObjectFilterUPP filter = NewNavObjectFilterUPP(filter_callback);
    DisposeNavEventUPP(event);
    DisposeNavPreviewUPP(preview);
    DisposeNavObjectFilterUPP(filter);
}

/* Ensure callers can consume, rather than silently discard, each decision. */
Boolean callback_decisions(NavCBRecPtr record, AEDesc *item)
{
    return preview_proc(record, 0) && filter_proc(item, 0, 0, 0);
}
