#pragma once

#include "matrix.hpp"
#include "vector.hpp"
#include "vector_ops.hpp"

struct vars {
    Vec2 coords;
    Vec2 resolution;
    double time;
};

typedef std::function<char(struct vars &)> shader_fn;

void shader_loop(shader_fn fn);
char intensity(double val);
