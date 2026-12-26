#include <rhatt/util/rng.hpp>

using namespace geode::prelude;
using namespace cw;

bool rng::flip() {
    return internal::generate<bool>();
}

double rng::fast() {
    return get(100.0, 0.0);
}

bool rng::chance(double percent) {
    percent = std::clamp(percent, 0.0, 100.0);
    return get(100) <= percent;
}

float rng::pc(size_t precision) {
    auto factor = std::powf(10.0f, precision);
    return std::round(get(1.0f) * factor) / factor;
}