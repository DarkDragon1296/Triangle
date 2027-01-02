#include "Renderer.hpp"

namespace render {

Renderer::Renderer(const Camera &camera_, Shader &&shader_)
    : shader{std::move(shader_)}
{
    configure_gl_state();
    shader.use();
    init_matrices(camera_);
}

void Renderer::clear() const {
  glClearColor(0.2f, 0.3f, 0.4f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::draw(const gmt::ObjsData &objs, const Camera &camera) {
    shader.use();
    apply_camera(camera);

    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 8.0f);

    glDisable(GL_POLYGON_OFFSET_FILL);
    glUniform1i(shader.get_uniform_location("isIntersection"), false);
    glUniform3f(shader.get_uniform_location("lightColor"), 1.0f, 0.5f, 0.0f);
    glUniform3f(shader.get_uniform_location("lightPos"), camera.pos[0],
                                                         camera.pos[1],
                                                         camera.pos[2]);
    glUniform3f(shader.get_uniform_location("viewPos"), camera.pos[0],
                                                        camera.pos[1],
                                                        camera.pos[2]);

    trs.draw(objs.trs);

    glUniform1i(shader.get_uniform_location("isIntersection"), true);
    trs.draw(objs.int_trs);
    int_segs.draw(objs.int_segs);
}

void Renderer::configure_gl_state() const {
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glLineWidth(10.0f);
    glEnable(GL_LINE_SMOOTH);
}

void Renderer::apply_camera(const Camera &camera) const {
    glUniformMatrix4fv(shader.get_uniform_location("view"), 
                       1, GL_FALSE, glm::value_ptr(camera.view));
}


void Renderer::init_matrices(const Camera &camera) const {
    glm::mat4 projection = glm::perspective(glm::radians(45.0f),
                                            (float)WIDTH / (float)HEIGHT,
                                            0.1f, 100.0f);

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::rotate(model, glm::radians(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));

    glm::mat3 normal_mat = glm::transpose(glm::inverse(glm::mat3(model)));

    apply_camera(camera);
    glUniformMatrix4fv(shader.get_uniform_location("model"), 
                       1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(shader.get_uniform_location("projection"), 
                       1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(shader.get_uniform_location("uNormalMatrix"), // TODO: update 
                       1, GL_FALSE, glm::value_ptr(normal_mat));
}

}
