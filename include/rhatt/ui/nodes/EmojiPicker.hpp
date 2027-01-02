#pragma once

#include "../../ns.hpp"

#include "../consts.hpp"

#include <Geode/ui/TextInput.hpp>

namespace cw::ui {
    class CW_API_DLL EmojiPicker final : public cocos2d::CCNode {
    private:
        struct Impl;
        std::unique_ptr<Impl> m_impl;

    protected:
        EmojiPicker();
        ~EmojiPicker();

        bool init(geode::TextInput* sender, cocos2d::CCSize const& size, geode::ZStringView bg);

    public:
        static EmojiPicker* create(geode::TextInput* sender, cocos2d::CCSize const& size = { 225.0f, 160.0f }, geode::ZStringView bg = cw::sprites::slices::white);

        geode::NineSlice* getBG() const noexcept;
    };
};