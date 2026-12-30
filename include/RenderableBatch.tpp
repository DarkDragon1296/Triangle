#pragma once

#include "geometry.hpp"

#include <utility>
#include <iostream>

namespace render
{

template <typename T, GLenum MODE> 
RenderableBatch<T, MODE>::RenderableBatch() {
    init_gl_handles();
    bind_buffer_data({});
}

template <typename T, GLenum MODE>
RenderableBatch<T, MODE>::RenderableBatch(RenderableBatch &&rhs) noexcept
    : vbo{std::exchange(rhs.vbo, 0)}, 
      vao{std::exchange(rhs.vao, 0)} {}

template <typename T, GLenum MODE>
RenderableBatch<T, MODE> &RenderableBatch<T, MODE>::
                          operator=(RenderableBatch &&rhs) noexcept
{
    if (this == &rhs)
        return *this;

    cleanup_gl_handles();

    vao = std::exchange(rhs.vao, 0);
    vbo = std::exchange(rhs.vbo, 0);

    return *this;
}

template <typename T, GLenum MODE>
RenderableBatch<T, MODE>::~RenderableBatch() {
    cleanup_gl_handles();
}

template <typename T, GLenum MODE>
void RenderableBatch<T, MODE>::draw(const std::vector<T> &batch)
{
    assert(vao != 0 && vbo != 0);

    GLsizei vertices_amount = static_cast<GLsizei>(batch.size());
    bind_buffer_data(batch);

    if constexpr (MODE == GL_POINTS)
    {
        /* DO NOTHING */
    }
    else if constexpr (MODE == GL_LINES)
    {
        vertices_amount *= 2;
    }
    else if constexpr (MODE == GL_TRIANGLES)
    {
        vertices_amount *= 3;
    }
    else
    {
        static_assert(false, "Unknown render mode");
    }

    glBindVertexArray(vao);
    glDrawArrays(MODE, 0, vertices_amount);
}

template <typename T, GLenum MODE>
void RenderableBatch<T, MODE>::init_gl_handles() {
    assert(vao == 0 && vbo == 0);

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
}

template <typename T, GLenum MODE>
void RenderableBatch<T, MODE>::bind_buffer_data(const std::vector<T> &batch) {
    assert(vbo != 0);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(batch.size() * sizeof(T)), 
                 batch.data(), GL_STATIC_DRAW);

    glBindVertexArray(vao);

    if constexpr (MODE == GL_POINTS || MODE == GL_LINES)
    {
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
                              sizeof(glm::vec3), (void*)0);
        glEnableVertexAttribArray(0);
    }
    else if constexpr (MODE == GL_TRIANGLES)
    {
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(gmt::Vertex),
                              reinterpret_cast<void *>
                              (offsetof(gmt::Vertex, pos)));

        glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(gmt::Vertex),
                            reinterpret_cast<void *>
                            (offsetof(gmt::Vertex, n)));

        glEnableVertexAttribArray(0);
        glEnableVertexAttribArray(1);
    }
    else
    {
        static_assert(false, "Unknown render mode");
    }

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
}


template <typename T, GLenum MODE>
void RenderableBatch<T, MODE>::cleanup_gl_handles() noexcept {
    if (vao != 0) {
        glDeleteVertexArrays(1, &vao);
        vao = 0;
    }
    if (vbo != 0) {
        glDeleteBuffers(1, &vbo);
        vbo = 0;
    }
}

} // namespace render