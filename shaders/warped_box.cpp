#include "../helper.hpp"

#define PI 3.14159265359
#define SURF_DIST 0.001

static Matrix<double, 2, 2> rot_2d(double angle) {
    double s = std::sin(angle), c = std::cos(angle);
    return Matrix({{c, -s}, {s, c}});
}

static double sd_box(const Vec3 &p, const Vec3 &b) {
    Vec3 q = abs(p) - b;
    return length(max(q, 0.0)) +
           std::min(std::max(q.x(), std::max(q.y(), q.z())), 0.0);
}

static double sd_warped_box(struct vars &u, const Vec3 &p, const Vec3 &disp) {
    Vec3 tp = p - disp;

    tp.xy() = matmul(rot_2d(tp.z() * .35), tp.xy());

    double t2 = u.time * .5;
    tp.yz() = matmul(rot_2d(PI * sin(t2) + PI / 2), tp.yz());
    tp.xy() = matmul(rot_2d(PI * cos(t2)), tp.xy());

    const double size = 2.;
    const double thickness = .7;

    double d =
        sd_box(tp, Vec3({size - thickness, size - thickness, size + .1}));
    d = std::min(
        d, sd_box(tp, Vec3({size - thickness, size + .1, size - thickness})));
    d = std::min(
        d, sd_box(tp, Vec3({size + .1, size - thickness, size - thickness})));

    return std::max(sd_box(tp, Vec3(size)), -d);
}

static double sd_scene(struct vars &u, const Vec3 &p) {
    return sd_warped_box(u, p, Vec3({0, 0, 8}));
}

static Vec3 get_normal(struct vars &u, const Vec3 &p) {
    Vec2 c({0, 0.001});
    double base = sd_scene(u, p);
    return normalize(
        Vec3({base - sd_scene(u, p - c.yxx()), base - sd_scene(u, p - c.xyx()),
              base - sd_scene(u, p - c.xxy())}));
}

static bool ray_march(struct vars &u, const Vec3 &ro, const Vec3 &rd,
                      double &out_t) {
    out_t = 0;
    for (int i = 0; i < 80; i++) {
        Vec3 p = ro + rd * out_t;
        double d = sd_scene(u, p);
        if (d <= SURF_DIST)
            return true;
        out_t += d;
        if (out_t > 200)
            break;
    }
    return false;
}

char warped_box_func(struct vars &u) {
    Vec2 mx = u.resolution / 40;
    Vec2 uv = (u.coords / u.resolution - .5) * 2. * mx;

    uv.x() /= 2.2;

    Vec3 ro = Vec3(0);
    Vec3 rd = normalize(Vec3({uv.x(), uv.y(), 2}));

    double dist = 0;
    if (ray_march(u, ro, rd, dist)) {
        Vec3 p = ro + rd * dist;
        Vec3 n = get_normal(u, p);
        Vec3 light_dir = normalize(Vec3({0, 0, -2}));
        return intensity(std::max(dot(n, light_dir), 0.3));
    }

    return intensity(0.);
}
