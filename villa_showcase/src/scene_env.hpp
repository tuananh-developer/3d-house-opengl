#pragma once

#include "math_types.hpp"

namespace aurelia {

void drawSkyAndBackdrop(const RenderContext& ctx);
void drawEnvironmentOpaque(const RenderContext& ctx);
void drawEnvironmentShadowCasters(const RenderContext& ctx);
void drawEnvironmentTransparent(const RenderContext& ctx);

}  // namespace aurelia
