#pragma once

#include <vector>
#include "geometry.hpp"

namespace test_gen {

enum TriangleTestProperties {
    TRIANGLES_AMOUNT = 1000,
    RADIUS_1 = 8,
    RADIUS_2 = -10,
    RADIUS_3 = 10,
    OFFSET_1 = 2,
    OFFSET_2 = 2,
    DEG_ROTATION_1 = 90,
    DEG_ROTATION_2 = 180
};

enum TriangleSpiralPropeties{
    SPIRAL_AMOUNT = 1000,
    ANGLE_STEP = 1
};

void TEST_OBJECTS(gmt::ObjsData &obj_data);
void generate_triangle_test (gmt::TrData &tr_data);
void generate_triangle_field(gmt::TrData &tr_data);

}
