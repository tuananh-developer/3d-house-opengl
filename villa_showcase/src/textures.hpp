#pragma once

#include <GL/gl.h>

namespace aurelia {

struct ProceduralTextures {
    GLuint limestone = 0;
    GLuint grass = 0;
    GLuint paving = 0;
    GLuint wood = 0;
    GLuint roofSlate = 0;
    GLuint poolTile = 0;
    GLuint caustic = 0;
    GLuint marble = 0;
    GLuint concrete = 0;
    GLuint brushedMetal = 0;
};

const ProceduralTextures& getTextures();
void initTextures();

}  // namespace aurelia
