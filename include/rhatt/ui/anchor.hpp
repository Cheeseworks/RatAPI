#pragma once

#include "../ns.hpp"

#include <Geode/cocos/cocoa/CCGeometry.h>

namespace cw::anchor {
    static constexpr cocos2d::CCPoint top_left = { 0.0f, 1.0f };
    static constexpr cocos2d::CCPoint top = { 0.5f, 1.0f };
    static constexpr cocos2d::CCPoint top_right = { 1.0f, 1.0f };

    static constexpr cocos2d::CCPoint left = { 0.0f, 0.5f };
    static constexpr cocos2d::CCPoint center = { 0.5f, 0.5f };
    static constexpr cocos2d::CCPoint right = { 1.0f, 0.5f };

    static constexpr cocos2d::CCPoint bottom_left = { 0.0f, 0.0f };
    static constexpr cocos2d::CCPoint bottom = { 0.5f, 0.0f };
    static constexpr cocos2d::CCPoint bottom_right = { 1.0f, 0.0f };
};