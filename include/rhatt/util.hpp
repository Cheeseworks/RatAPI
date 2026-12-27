#pragma once

#include <asp/fs.hpp>

#include <Geode/cocos/cocoa/CCGeometry.h>

#include <Geode/binding/FMODAudioEngine.hpp>

namespace cw {

    namespace sfx {
        inline void play(geode::ZStringView file) {
            (void)FMODAudioEngine::sharedEngine()->playEffectAsync(file);
        }
    };

    namespace anchor {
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

    namespace fs = asp::fs;
};