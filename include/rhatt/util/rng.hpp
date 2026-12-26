#pragma once

#include "../ns.hpp"

#include "../ui/utils.hpp"

#include <Geode/utils/random.hpp>

namespace cw::rng {
    namespace internal {
        using namespace geode::utils::random;
    };

    template <Number T = int>
    inline T get(T max, T min = (T)0) {
        if constexpr (std::is_integral_v<T>) return internal::generate<T>(min, max + (T)1);
        return internal::generate<T>(min, max);
    }

    CW_API_DLL bool flip();

    CW_API_DLL double fast();
    CW_API_DLL bool chance(double percent);
    CW_API_DLL float pc(size_t precision = 2);

    inline constexpr double chanceToDelayPct(double chance) noexcept {
        chance = std::clamp(chance, 0.0, 100.0);
        return 1.0 - (chance / 100.0);
    }
};