#include "Renderer.hpp"
#include "Window.hpp"
#include "Timer.hpp"
#include "test_generator.hpp"
#include <iostream>

const char *vshader_path = "src/shaders/vertex_shader.vs";
const char *fshader_path = "src/shaders/fragment_shader.fs";

using namespace render;
using namespace test_gen;
using namespace gmt;
using namespace utils;

int run_app();

int main(void) {
    if (glfwInit() == GLFW_FALSE) {
        std::cout << "Failed to inialialize GLFW" << std::endl;
        return EXIT_FAILURE;
    }

    int exit_code = run_app();
    glfwTerminate();
    return exit_code;
}

int run_app() {
    double start_time = glfwGetTime();

    //ObjsData objs = TEST_OBJECTS();
    ObjsData objs{};
    Triangle tr;
    tr.vertices[0].pos = glm::vec3(0.0f, 0.0f, 0.0f);
    tr.vertices[1].pos = glm::vec3(5.0f, 5.0f, 0.0f);
    tr.vertices[2].pos = glm::vec3(0.0f, 5.0f, 0.0f);
    tr.vertices[0].n = glm::normalize(glm::cross(tr.vertices[1].pos - tr.vertices[0].pos,
                                                 tr.vertices[2].pos - tr.vertices[0].pos));
    tr.vertices[1].n = tr.vertices[0].n;
    tr.vertices[2].n = tr.vertices[0].n;
    objs.trs.push_back(tr);

    std::optional<Window> opt = Window::create(WIDTH, HEIGHT, "triangles");
    if (!opt.has_value()) {
        std::cout << "Failed to initialize window" << std::endl;
        return EXIT_FAILURE;
    }
    Window &window = *opt;

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return EXIT_FAILURE;
    }

    Camera camera{};

    Renderer renderer = {
        camera,
        Shader{vshader_path, fshader_path},
    };

    double end_time = glfwGetTime();
    std::cout << "Objs time = " << end_time - start_time << "s" << std::endl;

    Timer timer;

    while (!glfwWindowShouldClose(window.get())) {
        timer.update_accumulator();

        while(timer.can_step()) {
            process_input(window, camera, timer.get_delta_time());
            timer.take_step();
        }

        renderer.clear();
        renderer.draw(objs, camera);

        glfwSwapBuffers(window.get());
        glfwPollEvents();
    }

    return EXIT_SUCCESS;
}
