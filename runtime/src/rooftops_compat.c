/*
 * rooftops_compat.c - Windows functions that Rooftops & Alleys (Unreal Engine 5) imports and the shared runtime did not have.
 * The list is the "[missing-import]" lines of the phone's log of 0.1.0 (all 34 at once):
 *  - OpenColorIO_2_3.dll (33): Unreal's OpenColorIO plugin. It converts colour spaces for the editor and for media; the game
 *    does not need it to run. Every function answers "nothing here": no config, no processor (empty shared_ptr), no views.
 *    The first call of each is logged as "[ocio] ... called", so a log shows at once if the game really uses one.
 *    Its one data import (ROLE_INTERCHANGE_SCENE) is in w64_data_import (ue5_compat.c).
 *  - OLEAUT32.dll #200 (GetErrorInfo): no error object.
 */
#define _GNU_SOURCE
#include "w64.h"
#include <stdint.h>
#include <string.h>

const char *w64_current_hostfn(void);
static void said(void)
{
    static const char *seen[64];
    static int n;
    const char *nm = w64_current_hostfn();
    for (int i = 0; i < n; i++) if (seen[i] == nm) return;
    if (n < 64) seen[n++] = nm;
    w64_log("[ocio] %s called: OpenColorIO is not here, it gets an empty answer", nm);
}
static const char k_empty[1] = "";
/* member functions that return a shared_ptr: (this, sret, ...); static ones: (sret, ...). An empty shared_ptr is 16 zero bytes. */
static void o_sp_member(CPU *c) { said(); uint64_t r = A(1); if (r) memset((void *)(uintptr_t)r, 0, 16); RET(r); }
static void o_sp_static(CPU *c) { said(); uint64_t r = A(0); if (r) memset((void *)(uintptr_t)r, 0, 16); RET(r); }
static void o_void(CPU *c) { said(); RETV(); }
static void o_zero(CPU *c) { said(); RET(0); }
static void o_minus1(CPU *c) { said(); RET(0xFFFFFFFFu); }
static void o_true(CPU *c) { said(); RET(1); }
static void o_empty_str(CPU *c) { said(); RET((uint64_t)(uintptr_t)k_empty); }
/* PackedImageDesc: an object of the game's own (on its stack): it gets a table of functions that do nothing, so a call through
 * it, the virtual destructor included, does no harm. */
static uint64_t g_desc_vtbl[16];
static void o_retv(CPU *c) { RETV(); }
static void o_ret0(CPU *c) { RET(0); }
static void o_desc_ctor(CPU *c)
{
    said();
    if (!g_desc_vtbl[0]) {
        uint64_t v = w64_hostfn("OpenColorIO::ImageDesc::(virtual)", o_ret0), d = w64_hostfn("OpenColorIO::ImageDesc::~ImageDesc", o_retv);
        for (int i = 0; i < 16; i++) g_desc_vtbl[i] = v;
        g_desc_vtbl[0] = d;
    }
    uint64_t self = A(0);
    if (self) { wr64(self, (uint64_t)(uintptr_t)g_desc_vtbl); wr64(self + 8, 0); }
    RET(self);
}
/* OLEAUT32 GetErrorInfo(reserved, IErrorInfo **out): S_FALSE, no error object */
static void o_geterrorinfo(CPU *c) { if (A(1)) wr64(A(1), 0); RET(1); }

#define OCIO "OpenColorIO_2_3.dll"
static const w64_export_t rooftops_exports[] = {
    { OCIO, "?getIndexForColorSpace@Config@OpenColorIO_v2_3@@QEBAHPEBD@Z", o_minus1 },
    { OCIO, "?getColorSpace@Config@OpenColorIO_v2_3@@QEBA?AV?$shared_ptr@$$CBVColorSpace@OpenColorIO_v2_3@@@std@@PEBD@Z", o_sp_member },
    { OCIO, "?getCanonicalName@Config@OpenColorIO_v2_3@@QEBAPEBDPEBD@Z", o_empty_str },
    { OCIO, "?getProcessor@Config@OpenColorIO_v2_3@@QEBA?AV?$shared_ptr@$$CBVProcessor@OpenColorIO_v2_3@@@std@@AEBV?$shared_ptr@$$CBVContext@OpenColorIO_v2_3@@@4@PEBD1@Z", o_sp_member },
    { OCIO, "?getProcessor@Config@OpenColorIO_v2_3@@QEBA?AV?$shared_ptr@$$CBVProcessor@OpenColorIO_v2_3@@@std@@AEBV?$shared_ptr@$$CBVContext@OpenColorIO_v2_3@@@4@PEBD11W4TransformDirection@2@@Z", o_sp_member },
    { OCIO, "?addColorSpace@Config@OpenColorIO_v2_3@@QEAAXAEBV?$shared_ptr@$$CBVColorSpace@OpenColorIO_v2_3@@@std@@@Z", o_void },
    { OCIO, "?getNumViews@Config@OpenColorIO_v2_3@@QEBAHPEBD@Z", o_zero },
    { OCIO, "?getView@Config@OpenColorIO_v2_3@@QEBAPEBDPEBDH@Z", o_empty_str },
    { OCIO, "?getCurrentContext@Config@OpenColorIO_v2_3@@QEBA?AV?$shared_ptr@$$CBVContext@OpenColorIO_v2_3@@@std@@XZ", o_sp_member },
    { OCIO, "?setStringVar@Context@OpenColorIO_v2_3@@QEAAXPEBD0@Z", o_void },
    { OCIO, "?createEditableCopy@Context@OpenColorIO_v2_3@@QEBA?AV?$shared_ptr@VContext@OpenColorIO_v2_3@@@std@@XZ", o_sp_member },
    { OCIO, "?getCacheID@Config@OpenColorIO_v2_3@@QEBAPEBDXZ", o_empty_str },
    { OCIO, "?createEditableCopy@Config@OpenColorIO_v2_3@@QEBA?AV?$shared_ptr@VConfig@OpenColorIO_v2_3@@@std@@XZ", o_sp_member },
    { OCIO, "??1PackedImageDesc@OpenColorIO_v2_3@@UEAA@XZ", o_void },
    { OCIO, "??0PackedImageDesc@OpenColorIO_v2_3@@QEAA@PEAXJJW4ChannelOrdering@1@W4BitDepth@1@_J33@Z", o_desc_ctor },
    { OCIO, "?CreateFromBuiltinConfig@Config@OpenColorIO_v2_3@@SA?AV?$shared_ptr@$$CBVConfig@OpenColorIO_v2_3@@@std@@PEBD@Z", o_sp_static },
    { OCIO, "?apply@CPUProcessor@OpenColorIO_v2_3@@QEBAXAEBVImageDesc@2@@Z", o_void },
    { OCIO, "?isNoOp@CPUProcessor@OpenColorIO_v2_3@@QEBA_NXZ", o_true },
    { OCIO, "?getOptimizedCPUProcessor@Processor@OpenColorIO_v2_3@@QEBA?AV?$shared_ptr@$$CBVCPUProcessor@OpenColorIO_v2_3@@@std@@W4BitDepth@2@0W4OptimizationFlags@2@@Z", o_sp_member },
    { OCIO, "?setTransform@ColorSpace@OpenColorIO_v2_3@@QEAAXAEBV?$shared_ptr@$$CBVTransform@OpenColorIO_v2_3@@@std@@W4ColorSpaceDirection@2@@Z", o_void },
    { OCIO, "?setEncoding@ColorSpace@OpenColorIO_v2_3@@QEAAXPEBD@Z", o_void },
    { OCIO, "?setBitDepth@ColorSpace@OpenColorIO_v2_3@@QEAAXW4BitDepth@2@@Z", o_void },
    { OCIO, "?setFamily@ColorSpace@OpenColorIO_v2_3@@QEAAXPEBD@Z", o_void },
    { OCIO, "?getFamily@ColorSpace@OpenColorIO_v2_3@@QEBAPEBDXZ", o_empty_str },
    { OCIO, "?clearAliases@ColorSpace@OpenColorIO_v2_3@@QEAAXXZ", o_void },
    { OCIO, "?setName@ColorSpace@OpenColorIO_v2_3@@QEAAXPEBD@Z", o_void },
    { OCIO, "?createEditableCopy@ColorSpace@OpenColorIO_v2_3@@QEBA?AV?$shared_ptr@VColorSpace@OpenColorIO_v2_3@@@std@@XZ", o_sp_member },
    { OCIO, "?Create@ColorSpace@OpenColorIO_v2_3@@SA?AV?$shared_ptr@VColorSpace@OpenColorIO_v2_3@@@std@@XZ", o_sp_static },
    { OCIO, "?GetProcessorFromConfigs@Config@OpenColorIO_v2_3@@SA?AV?$shared_ptr@$$CBVProcessor@OpenColorIO_v2_3@@@std@@AEBV?$shared_ptr@$$CBVContext@OpenColorIO_v2_3@@@4@AEBV?$shared_ptr@$$CBVConfig@OpenColorIO_v2_3@@@4@PEBD0122W4TransformDirection@2@@Z", o_sp_static },
    { OCIO, "?GetProcessorFromConfigs@Config@OpenColorIO_v2_3@@SA?AV?$shared_ptr@$$CBVProcessor@OpenColorIO_v2_3@@@std@@AEBV?$shared_ptr@$$CBVContext@OpenColorIO_v2_3@@@4@AEBV?$shared_ptr@$$CBVConfig@OpenColorIO_v2_3@@@4@PEBD012@Z", o_sp_static },
    { OCIO, "?CreateFromFile@Config@OpenColorIO_v2_3@@SA?AV?$shared_ptr@$$CBVConfig@OpenColorIO_v2_3@@@std@@PEBD@Z", o_sp_static },
    { OCIO, "?Create@MatrixTransform@OpenColorIO_v2_3@@SA?AV?$shared_ptr@VMatrixTransform@OpenColorIO_v2_3@@@std@@XZ", o_sp_static },
    { "OLEAUT32.dll", "#200", o_geterrorinfo },
    { "OLEAUT32.dll", "GetErrorInfo", o_geterrorinfo },
    { 0 }
};
__attribute__((constructor)) static void rooftops_compat_init(void) { w64_register_fallback(rooftops_exports); }
