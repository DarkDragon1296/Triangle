#include "geometry.hpp"
#include "Timer.hpp"

#include <glm/ext.hpp>
#include <GLFW/glfw3.h>
#include <cmath>
#include <algorithm>
#include <iostream>

//#define CALCULATE_SEGMENTS
namespace gmt {

static inline bool fequals(float a, float b);

ObjsData calculate_intersections(TrData &tr_data) {
    ObjsData objs_data{};
    size_t sz = tr_data.get_size();
    std::vector<uint8_t> intersection_bits(sz, 0);

    tr_data.srt.sort();

    int cnt1 = 0;
    int cnt2 = 0;
    int cnt3 = 0;
    int cnt4 = 0;

    for (size_t i = 0; i < sz; i++) {
        size_t max_index = find_max_bx_index(tr_data, i);

        for (size_t j = i + 1; j <= max_index; j++) {
            size_t i1 = tr_data.srt.get_index(i); 
            size_t j1 = tr_data.srt.get_index(j);

            cnt1++;

            #ifndef CALCULATE_SEGMENTS
                if (intersection_bits[i1] && intersection_bits[j1])
                    continue;
            #endif

            cnt2++;

            if (tr_data.bx[i1].dots[1][0] < tr_data.bx[j1].dots[0][0] ||
                tr_data.bx[i1].dots[0][0] > tr_data.bx[j1].dots[1][0] ||
                tr_data.bx[i1].dots[1][1] < tr_data.bx[j1].dots[0][1] ||
                tr_data.bx[i1].dots[0][1] > tr_data.bx[j1].dots[1][1])
            {
                continue;
            }

            cnt3++;

            if (halfspace_test(tr_data.get_tr(i), tr_data.get_tr(j)) ||
                halfspace_test(tr_data.get_tr(j), tr_data.get_tr(i)))
            {
                continue;
            }

            cnt4++;

            [[maybe_unused]]
            bool is_intersect = get_intersection_points(tr_data, objs_data,
                                                        i1, j1);

            #ifndef CALCULATE_SEGMENTS
                if (is_intersect) {
                    intersection_bits[i1] = 1;
                    intersection_bits[j1] = 1;
                }
            #endif
        }
    }

    for (size_t i = 0; i < sz; i++) {
        if(intersection_bits[i] == 1) {
            objs_data.int_trs.push_back(tr_data.get_tr(i));
        } else {
            objs_data.trs.push_back(tr_data.get_tr(i));
        }
    }

    std::cout << cnt1 << " " << cnt2 << " " << cnt3 << " " << cnt4 << std::endl;

    return objs_data;
}

size_t find_max_bx_index(const TrData &tr_data, size_t i) {
    size_t i_srt = tr_data.srt.get_index(i);
    size_t sz = tr_data.get_size() - i - 1;
    size_t max_index = i;
    size_t divider = 1;

    while (sz / divider != 0) {
        size_t tmp_index = max_index + sz / divider;

        if (tmp_index < tr_data.get_size() && tr_data.bx[i_srt].dots[1][2] >
            tr_data.bx[tr_data.srt.get_index(tmp_index)].dots[0][2])
        { 
            max_index = tmp_index;
        }

        divider *= 2;
    }

    return max_index;
}

bool get_intersection_points(TrData tr_data, ObjsData &objs,
                             const size_t i1, const size_t i2)
{
    int dim = get_intersection_dim(tr_data.get_tr(i1),
                                   tr_data.get_tr(i2));
    if (dim == 1) {
        Segment3D segment;
        [[maybe_unused]]
        bool is_exist = get_3d_segment(tr_data, i1, i2, segment);

        #ifdef CALCULATE_SEGMENTS
            if (is_exist)
                objs.int_segs.push_back(segment);
        #endif

        return true;
    }

    return false;
}

bool get_int_triangle(const TrData &tr_data, const size_t i1, const size_t i2,
                      std::vector<Triangle> &int_tr)
{
    std::vector<glm::vec2> dots{};

    #if 0
    Triangle2D tr = convert_tr_3d_2d(tr_data);
    get_int_tr_dots(tr_data, i1, i2, dots);

    #endif

    // TODO: return?
}

/// Returns 'true' if halfspace_test has 
/// determined that subject is entirely in one 
/// of the halfspaces created by divider
bool halfspace_test(const Triangle &tr_divider, const Triangle &tr_subject) {
    bool first_iteration   = true;
    bool in_left_halfspace = false;

    for (uint i = 0; i < 3; i++) {
        float plane_equation_res = glm::dot(tr_divider.vertices[0].n,
                                            tr_subject.vertices[i].pos -
                                            tr_divider.vertices[i].pos); // TODO: if I pre-calculate it?

        if (fequals(plane_equation_res, 0.0f))
            return false;

        if (plane_equation_res < 0.0f) {
            if (!first_iteration && !in_left_halfspace)
                return false;

            in_left_halfspace = true;
        } else {
            if (!first_iteration && in_left_halfspace)
                return false;

            in_left_halfspace = false;
        }

        first_iteration = false;
    }

    return true;
}

int get_intersection_dim(const Triangle &tr1, const Triangle &tr2) {
    float cross_value = glm::length(glm::dot(tr1.vertices[0].n,
                                             tr2.vertices[1].n));

    if (fequals(!cross_value, 1.0f))
        return 1;

    if (!fequals(glm::dot(tr1.vertices[0].n, tr2.vertices[0].pos -
                                             tr1.vertices[0].pos), 0.0f))
    {
        return 0;
    }

    return 2;
}

bool get_3d_segment(const TrData &tr_data, const size_t i1,
                    const size_t i2, Segment3D &seg_3d)
{
    Segment1D seg1{}, seg2{}, seg_1d_res{};
    Line line{};
    bool is_line_exist = get_line(tr_data.get_tr(i1), tr_data.get_tr(i2), line);

    if (!is_line_exist)
        return false;

    bool is_seg1_exist = get_1d_segment(tr_data.get_tr(i1), line, seg1);
    bool is_seg2_exist = get_1d_segment(tr_data.get_tr(i2), line, seg2);

    if (!is_seg1_exist || !is_seg2_exist)
        return false;

    bool is_exist = get_1d_intersection_segment(seg1, seg2, seg_1d_res);

    if (!is_exist)
        return false;

    #ifdef CALCULATE_SEGMENTS
        seg_3d = segment_transform_1d_3d(line, seg_1d_res);
    #endif

    return true;
}

bool get_line(const Triangle &tr1, const Triangle &tr2, Line &line) {
    glm::vec3 e = glm::cross(tr1.vertices[0].n, tr2.vertices[0].n);
    float len   = glm::length(e);

    if (fequals(len, 0.0f))
        return false;

    line.e = e / len;
    float dot_value = glm::dot(tr1.vertices[0].n, tr2.vertices[0].n);
    float det = float(pow(len, 2.0f));

    if (fequals(det, 0.0f))
        return false;

    float a = (glm::dot(tr1.vertices[0].n, tr1.vertices[0].pos) -
               glm::dot(tr2.vertices[0].n, tr2.vertices[0].pos) * dot_value) /
               det;

    float b = (glm::dot(tr2.vertices[0].n, tr2.vertices[0].pos) -
               glm::dot(tr1.vertices[0].n, tr1.vertices[0].pos) * dot_value) /
               det;

    line.offset = a * tr1.vertices[0].n + b * tr2.vertices[0].n;

    return true;
}

bool get_1d_segment(const Triangle &tr, const Line &line, Segment1D &seg) {
    glm::vec3 n = glm::cross(tr.vertices[1].pos - tr.vertices[0].pos,
                             tr.vertices[2].pos - tr.vertices[0].pos);
    glm::vec3 perp = glm::cross(n, line.e);
    float perp_len = glm::length(perp);

    if (fequals(perp_len, 0.0f))
        return false;

    perp /= perp_len;

    float sides[3];
    for (int i = 0; i < 3; ++i)
        sides[i] = glm::dot(tr.vertices[i].pos - line.offset, perp);

    if (!fequals(sides[0], 0.0f) &&
        !fequals(sides[1], 0.0f) &&
        !fequals(sides[2], 0.0f) &&
        ((sides[0] > 0 && sides[1] > 0 && sides[2] > 0) ||
         (sides[0] < 0 && sides[1] < 0 && sides[2] < 0)))
    {
        return false;
    }

    float dd = glm::dot(line.e, line.e);
    float ts[6];
    int cnt = 0;

    for (int i = 0; i < 3; ++i) {
        int j = (i + 1) % 3;
        float sa = sides[i], sb = sides[j];

        if (fequals(sa, 0.0f)) {
            ts[cnt] = glm::dot(tr.vertices[i].pos - line.offset, line.e) / dd;
            cnt++;
        } else if (!fequals(sb, 0.0f) && sa * sb < 0) {
            float s = sa / (sa - sb);
            glm::vec3 P = tr.vertices[i].pos + s * (tr.vertices[j].pos -
                                                    tr.vertices[i].pos);
            ts[cnt] = glm::dot(P - line.offset, line.e) / dd;
            cnt++;
        }
    }

    if (cnt == 0)
        return false;

    float tmin = ts[0], tmax = ts[0];
    for (int i = 1; i < cnt; ++i) {
        if (ts[i] < tmin) tmin = ts[i];
        if (ts[i] > tmax) tmax = ts[i];
    }

    seg.dots[0] = tmin;
    seg.dots[1] = tmax;

    return true;
}

bool get_1d_intersection_segment(Segment1D seg1, Segment1D seg2,
        Segment1D &seg_res) {
    sort_segment_points(seg1);
    sort_segment_points(seg2);
    if (seg1.dots[1] < seg2.dots[0] || seg2.dots[1] < seg1.dots[0])
        return false;
    // TODO: std::min and std:max
    seg_res.dots[0] = seg1.dots[0] > seg2.dots[0] ? seg1.dots[0] : seg2.dots[0];
    seg_res.dots[1] = seg1.dots[1] < seg2.dots[1] ? seg1.dots[1] : seg2.dots[1];

    return true;
}

Segment3D segment_transform_1d_3d(Line line, Segment1D seg_1d) {
    Segment3D seg_3d{};

    seg_3d.dots[0] = line.offset + seg_1d.dots[0] * line.e;
    seg_3d.dots[1] = line.offset + seg_1d.dots[1] * line.e;

    return seg_3d;
} 

void sort_segment_points(Segment1D &seg) {
    if (seg.dots[0] > seg.dots[1]) {
        float tmp = seg.dots[0];
        seg.dots[0] = seg.dots[1];
        seg.dots[1] = tmp;
    }
}

void print_vec3(glm::vec3 v) {
    std::cout << "(" << v[0] << ", " << v[1] << ", " << v[2] << ")";
}

static inline bool fequals(float a, float b) {
    return std::abs(a - b) < 1.0e-6f; //TODO: name the tolerance value
}

int comp_z(const std::pair<size_t, float> &a,
           const std::pair<size_t, float> &b) {
    return b.second > a.second;
}

}
