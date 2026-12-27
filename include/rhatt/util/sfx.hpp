#pragma once

#include "../ns.hpp"

#include <Geode/binding/FMODAudioEngine.hpp>

namespace cw::sfx {
    inline void play(geode::ZStringView file) {
        (void)FMODAudioEngine::sharedEngine()->playEffectAsync(file);
    }
};