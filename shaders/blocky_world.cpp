#include "../helper.hpp"

#define SURF_DIST 0.001
#define VERY_FAR 9999999.

static unsigned int wang_hash(unsigned int seed) {
    seed = uint(seed ^ uint(61)) ^ uint(seed >> uint(16));
    seed *= uint(9);
    seed = seed ^ (seed >> 4);
    seed *= uint(0x27d4eb2d);
    seed = seed ^ (seed >> 15);
    return seed;
}

static float random_float(unsigned int state) {
    return float(wang_hash(state)) / 4294967296.0;
}

static float random_float2(Vec2 uv) {
    unsigned int state =
        std::bit_cast<unsigned int>((float)(uv.x() * 6246.0 + uv.y() * 2296.0));
    return random_float(state);
}

static double sd_box(const Vec3 &p, const Vec3 &b) {
    Vec3 q = abs(p) - b;
    return length(max(q, 0.)) +
           std::min(std::max(q.x(), std::max(q.y(), q.z())), 0.);
}

static double sd_blocks(struct vars &u, Vec3 p) {
    p = p * 3.;
    Vec2 i = floor(p.xz());
    Vec2 f = fract(p.xz()) - .5;

    double min_dist = VERY_FAR;
    for (double x = -3; x < 4; x++) {
        for (double y = -3; y < 4; y++) {
            double h = random_float2(i + Vec2({x, y}));
            h = pow(h, 7.) * 4.;
            min_dist =
                std::min(sd_box(Vec3({f.x(), p.y(), f.y()}) - Vec3({x, 0., y}),
                                Vec3({.5, h, .5})),
                         min_dist);
        }
    }

    return min_dist / 3.;
}

static double sd_scene(struct vars &u, const Vec3 &p) {
    return sd_blocks(u, p);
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

char blocky_world_func(struct vars &u) {
    Vec2 mx = u.resolution / 40;
    Vec2 uv = (u.coords / u.resolution - .5) * 2. * mx;

    uv.x() /= 5.;

    Vec3 ro = Vec3({0, 3, 0});
    Vec3 rd = normalize(Vec3({uv.x(), uv.y(), 2}));

    double dist = 0;
    if (ray_march(u, ro, rd, dist)) {
        Vec3 p = ro + rd * dist;
        Vec3 n = get_normal(u, p);
        Vec3 light_dir = normalize(Vec3({-3, 4, 1}));
        double shadow = 1.;
        if (ray_march(u, p + n * SURF_DIST, light_dir, dist))
            shadow = .3;
        return intensity(std::max(dot(n, light_dir), 0.1) * shadow);
    }

    return intensity(0.);
}
