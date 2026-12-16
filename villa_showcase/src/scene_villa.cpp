#include "scene_villa.hpp"
#include "stark_residence.hpp"

namespace aurelia {
void drawVillaOpaque(const RenderContext& ctx) {
    drawStarkResidenceOpaque(ctx);
}
void drawVillaShadowCasters(const RenderContext& ctx) {
    drawStarkResidenceShadowCasters(ctx);
}
void drawVillaTransparent(const RenderContext& ctx) {
    drawStarkResidenceTransparent(ctx);
}
} // namespace aurelia
