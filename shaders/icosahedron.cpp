#include "../helper.hpp"

#define PI 3.14159265359
#define SURF_DIST 0.001

#define PHI (1.61803398875)

static Vec3 icosa1 = normalize(Vec3({1., 1., 1.}));
static Vec3 icosa2 = normalize(Vec3({0., PHI, 1.}));
static Vec3 icosa3 = normalize(Vec3({PHI, 1., 0.}));

static float sd_icosahedron(Vec3 p, double r) {
    p = abs(p);
    double d = dot(p, icosa1) - r;
    d = std::max(d, dot(p, icosa2) - r);
    d = std::max(d, dot(p, icosa3) - r);
    d = std::max(d, dot(p, icosa3.zxy()) - r);
    d = std::max(d, dot(p, icosa3.yzx()) - r);
    return d;
}

static Matrix<double, 2, 2> rot_2d(double angle) {
    double s = std::sin(angle), c = std::cos(angle);
    return Matrix({{c, -s}, {s, c}});
}

static double sd_scene(struct vars &u, const Vec3 &p) {
    Vec3 tp = p - Vec3({0., 0., 3.});

    double t2 = u.time * .5;
    tp.yz() = matmul(rot_2d(PI * sin(t2) + PI / 2), tp.yz());
    tp.xy() = matmul(rot_2d(PI * cos(t2)), tp.xy());

    return sd_icosahedron(tp, 1.);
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

char icosahedron_func(struct vars &u) {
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
