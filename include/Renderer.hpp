#pragma once

#include "RenderableBatch.hpp"
#include "Camera.hpp"
#include "Shader.hpp"
#include "geometry.hpp"

namespace render {

class Renderer {
    using TrBatch     = RenderableBatch<gmt::Triangle,  GL_TRIANGLES>;
    using IntSegBatch = RenderableBatch<gmt::Segment3D, GL_LINES>;

    TrBatch trs{};
    TrBatch int_trs{};
    IntSegBatch int_segs{};

    Shader shader;
    float saved_aspect{};

    public:

    Renderer(const Camera &camera_, Shader &&shader_); 

    void set_shader(Shader shader_);
    void update_viewport(Window &window);
    void draw(const gmt::ObjsData &objs, const Camera &camera);
    void clear() const;

    private:
    void configure_gl_state() const;
    void init_matrices(const Camera &camera) const;
    void apply_camera(const Camera &camera) const;
};

}
