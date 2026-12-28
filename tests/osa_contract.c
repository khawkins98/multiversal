#include <OSA.h>
#include <stddef.h>
typedef char osa_id_width[(sizeof(OSAID)==4)?1:-1];
typedef char osa_error_width[(sizeof(OSAError)==4)?1:-1];
static pascal OSErr active(int32_t refCon) { return refCon ? (OSErr)-128 : (OSErr)noErr; }
#ifdef OSA_REJECT_WIDE_CALLBACK
static pascal int32_t wrong(int32_t refCon) { return refCon; }
#endif
int main(void)
{
    ComponentInstance ci = OpenDefaultComponent(kOSAComponentType, kOSAGenericScriptingComponentSubtype);
    OSAActiveUPP upp = NewOSAActiveUPP(active);
    OSAID script = kOSANullScript, result = kOSANullScript, loaded = kOSANullScript;
    AEDesc source = {typeNull, NULL}, stored = {typeNull, NULL}, text = {typeNull, NULL};
    OSAError err;
    OSErr (*closeProc)(ComponentInstance) = CloseComponent;
#ifdef OSA_REJECT_NARROW_RESULT
    OSErr (*bad)(ComponentInstance, OSAID) = OSADispose;
    (void)bad;
#endif
#ifdef OSA_REJECT_WIDE_CALLBACK
    OSAActiveProcPtr bad = wrong;
    (void)bad;
#endif
    if (!ci) { DisposeOSAActiveUPP(upp); return 1; }
    err = OSASetActiveProc(ci, upp, 0);
    if (!err) err = OSACompile(ci, &source, kOSAModeNeverInteract, &script);
    if (!err) err = OSAStore(ci, script, typeOSAGenericStorage, kOSAModeNull, &stored);
    if (!err) err = OSALoad(ci, &stored, kOSAModeNull, &loaded);
    if (!err) err = OSAExecute(ci, loaded, kOSANullScript, kOSAModeNeverInteract, &result);
    if (err == errOSAScriptError) OSAScriptError(ci, kOSAErrorMessage, typeChar, &text);
    else if (!err) OSADisplay(ci, result, typeChar, kOSAModeDisplayForHumans, &text);
    if (result) OSADispose(ci, result);
    if (loaded) OSADispose(ci, loaded);
    if (script) OSADispose(ci, script);
    AEDisposeDesc(&text); AEDisposeDesc(&stored);
    OSASetActiveProc(ci, NULL, 0);
    closeProc(ci);
    DisposeOSAActiveUPP(upp);
    upp = NewOSAActiveUPP(active);
    err = InvokeOSAActiveUPP(0, upp);
    DisposeOSAActiveUPP(upp);
    return (int)err;
}
