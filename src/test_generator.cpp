#include "test_generator.hpp"
#include "geometry.hpp"
#include <glm/ext.hpp>

namespace test_gen {

using namespace gmt;

ObjsData TEST_OBJECTS() {
    TrData tr_data{};
    #if 1
    generate_triangle_test(tr_data);
    #endif

    #if 0
    generate_triangle_field(objs_data.tr_data);
    #endif

    return calculate_intersections(tr_data);
}

void generate_triangle_test(gmt::TrData &tr_data) {
    float deg_angle[3];
    float rad_angle[3];

    for (int i = 0; i < TRIANGLES_AMOUNT; i++) {
        Triangle triangle;

        deg_angle[0] = (float)i / TRIANGLES_AMOUNT * 360.0f + DEG_ROTATION_1; 
        deg_angle[1] = (float)i / TRIANGLES_AMOUNT * 360.0f + DEG_ROTATION_2; 
        deg_angle[2] = (float)i / TRIANGLES_AMOUNT * 360.0f; 

        rad_angle[0] = glm::radians(deg_angle[0]); 
        rad_angle[1] = glm::radians(deg_angle[1]); 
        rad_angle[2] = glm::radians(deg_angle[2]); 

        triangle.vertices[0].pos[0] = RADIUS_1 * glm::cos(rad_angle[0]);
        triangle.vertices[0].pos[1] = RADIUS_1 * glm::sin(rad_angle[0]);
        triangle.vertices[0].pos[2] = static_cast<float>(OFFSET_1) +
                                      static_cast<float>(i) / 400.0f;

        triangle.vertices[1].pos[0] = RADIUS_2 * glm::cos(rad_angle[1]);
        triangle.vertices[1].pos[1] = RADIUS_2 * glm::sin(rad_angle[1]);
        triangle.vertices[1].pos[2] = static_cast<float>(OFFSET_2) +
                                      static_cast<float>(i) / 500.0f;

        triangle.vertices[2].pos[0] = RADIUS_3 * glm::cos(rad_angle[2]);
        triangle.vertices[2].pos[1] = RADIUS_3 * glm::sin(rad_angle[2]);
        triangle.vertices[2].pos[2] = static_cast<float>(i) / 500.0f;

        tr_data.push_tr(triangle);
    }
}

void generate_triangle_field(gmt::TrData &tr_data) {
    for (int i = 1; i < SPIRAL_AMOUNT + 1; i++) {
        Triangle triangle;
        float angle = glm::radians(float(ANGLE_STEP * i));
        float r = 0.05f * float(i);

        triangle.vertices[0].pos[0] = 1.2f * r * glm::cos(angle);
        triangle.vertices[0].pos[2] = 1.2f * r * glm::sin(angle);
        triangle.vertices[0].pos[1] = 0.0f;

        triangle.vertices[1].pos[0] = r * glm::cos(angle);
        triangle.vertices[1].pos[2] = r * glm::sin(angle);
        triangle.vertices[1].pos[1] = 0.01f * float(i);

        triangle.vertices[2].pos[0] = 1.3f * r * glm::cos(angle);
        triangle.vertices[2].pos[2] = 1.3f * r * glm::sin(angle);
        triangle.vertices[2].pos[1] = 0.02f * float(i);

        tr_data.push_tr(triangle);
    }

}

}
