// banjo-nx: the boot-time choice between banjo-nx's native renderer and Renut's (banjo_renut_select.h); futari-nx
// (2026-10-19): Futari's key, futari_renderer.
#include "renut_engine/gpu/banjo_renut_select.h"

#include <string>

#include <rex/cvar.h>
#include <rex/logging.h>
// futari_recomp (2026-12-19): the Switch deko3d glue isn't vendored here, so its includes are gone.

REXCVAR_DEFINE_STRING(futari_renderer, "default", "Futari",
                      "Renderer, chosen at boot. default = Futari's own (futari_renderer_native chooses the native "
                      "PM4-ring renderer or the emulated Xenos GPU). renut = Renut's Direct3D-level renderer "
                      "(github.com/masterspike52/reNut, by reNut and masterspike52, through banjo-nx): Futari's "
                      "Direct3D runs natively through plume (Vulkan on the PC, deko3d on the Switch), with no PM4 ring "
                      "and no EDRAM model; its own renut_* keys apply")
    .allowed({"default", "renut"})
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

namespace banjo::renut_gpu {

namespace detail {
int8_t g_active = 0;
bool LatchActive() {
  static const bool active = [] {
    const bool renut = REXCVAR_GET(futari_renderer) == "renut";
    // futari_recomp (2026-12-19): the Switch deko3d glue isn't vendored here, so its missing-GLSL check is gone.
    return renut;
  }();
  g_active = active ? 1 : -1;
  return active;
}
std::string g_fallback_reason;  // futari_recomp (2026-11-07): FallBackToDefault's
}  // namespace detail

// futari_recomp (2026-11-07): see banjo_renut_select.h.
void FallBackToDefault(const std::string& why) {
  if (detail::g_active != 0) {
    REXLOG_ERROR("Renderer: the fallback to the default renderer came after the choice was made ({}); ignored", why);
    return;
  }
  detail::g_fallback_reason = why;
  detail::g_active = -1;
}

const std::string& FallbackReason() { return detail::g_fallback_reason; }  // futari_recomp (2026-11-07)

}  // namespace banjo::renut_gpu

// The game cores' forwarding (futari_renut_core_hooks.cpp): the entries in FUTARI_RENUT_CORE_ENTRIES order while
// Renut's renderer is chosen, null otherwise (GetProcAddress on the PC, the final link on the Switch).
#if defined(_WIN32)
#define FUTARI_RENUT_EXPORT extern "C" __declspec(dllexport)
#else
#define FUTARI_RENUT_EXPORT extern "C" __attribute__((visibility("default")))
#endif
namespace {
using Entry = void (*)(PPCContext&, uint8_t*);
#define FUTARI_RENUT_ENTRY_POINTER(name) &futari_renut_entry_##name,
const Entry kCoreEntries[FUTARI_RENUT_CORE_COUNT + 1] = {FUTARI_RENUT_CORE_ENTRIES(FUTARI_RENUT_ENTRY_POINTER) nullptr};
#undef FUTARI_RENUT_ENTRY_POINTER
}  // namespace
FUTARI_RENUT_EXPORT const Entry* FutariRenutEntries(uint32_t* count) {
  if (count) *count = FUTARI_RENUT_CORE_COUNT;
  return banjo::renut_gpu::Active() ? kCoreEntries : nullptr;
}

// A core's entry that may free the game's own memory (D3DResource_Destroy / _Release): through the core's XMemFree,
// whose heap is the core's (d3d/hooks/resource.cpp GameXMemFree).
namespace renut::gpu {
extern thread_local PPCFunc* g_core_xmemfree;
}  // namespace renut::gpu
FUTARI_RENUT_EXPORT void FutariRenutCallWithFree(uint32_t index, PPCContext* ctx, uint8_t* base, PPCFunc* xmemfree) {
  PPCFunc* const was = renut::gpu::g_core_xmemfree;
  renut::gpu::g_core_xmemfree = xmemfree;
  kCoreEntries[index](*ctx, base);
  renut::gpu::g_core_xmemfree = was;
}
