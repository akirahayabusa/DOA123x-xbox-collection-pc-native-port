// Dead or Alive Xtreme Beach Volleyball's D3D library (D3D8 1.0.4928, January 2003) numbers states and shapes its calls as
// 5849 does, but keeps its device object's fields in other places. The game itself never looks into the device object; these
// library functions do, and the loader has the fields at 5849's places, so they cannot run as they are.
#include "d3d/device.h"
#include "d3d/dispatch.h"
#include "d3d/state.h"
#include "d3d/xd3d.h"

#include <cstring>

namespace xd3d {

uint32_t *vis_report(uint32_t Index); // device.cpp

namespace x4928 {

void __stdcall GetViewport(Viewport *pViewport)
{
    DTRACE("%p", pViewport);
    *pViewport = g_st.viewport;
}

void __stdcall GetScreenSpaceOffset(float *pX, float *pY) // 0x1E39F0: what SetScreenSpaceOffset was given
{
    DTRACE("%p, %p", pX, pY);
    *pX = *(const float *)(g_dev + DEV_SCREENOFFSET_X) - screen_offset_base();
    *pY = *(const float *)(g_dev + DEV_SCREENOFFSET_Y) - screen_offset_base();
}

// 0x1E3890: reports of 16 bytes (time, pixels, status; -1 = not there yet) in pages of 256
HRESULT __stdcall GetVisibilityTestResult(uint32_t Index, uint32_t *pResult, uint64_t *pTimeStamp)
{
    DTRACE("%u, %p, %p", Index, pResult, pTimeStamp);
    const uint32_t *report = vis_report(Index);
    if (!report || report[3] == ~0u) return (HRESULT)0x88760828; // D3DERR_TESTINCOMPLETE
    *pResult = report[2];
    if (pTimeStamp) memcpy(pTimeStamp, report, 8);
    return D3D_OK;
}

// 0x1E4660. D3D__IndexData, which inline DrawIndexedPrimitive adds the start index to, is two dwords before the texture states.
HRESULT __stdcall SetIndices(Resource *pIndexData, uint32_t BaseVertexIndex)
{
    DTRACE("%p, %u", pIndexData, BaseVertexIndex);
    ((uint32_t *)(uintptr_t)g_layout.texture_state)[-2] = pIndexData ? pIndexData->Data : 0;
    *(uint32_t *)(g_dev + DEV_BASEVERTEX) = BaseVertexIndex;
    return D3D_OK;
}

} // namespace x4928

using namespace x4928;

#define HN(addr, name, fn, params, ret) {addr, name, (void *)&fn, params, ret}
static const Hle kTable[] = { // found by name (tools/gen_aux_tables.py)
    HN(0x00000000, "D3DDevice_GetViewport", GetViewport, "s", false),
    HN(0x00000000, "D3DDevice_GetScreenSpaceOffset", GetScreenSpaceOffset, "s s", false),
    HN(0x00000000, "D3DDevice_GetVisibilityTestResult", GetVisibilityTestResult, "s s s", true),
    HN(0x00000000, "D3DDevice_SetIndices", SetIndices, "s s", true),
};

#include "auxtab/d3d4928_tables.inc"

} // namespace xd3d
