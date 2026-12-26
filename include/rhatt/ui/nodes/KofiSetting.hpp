#pragma once

#include "../../ns.hpp"

#include <Geode/ui/Popup.hpp>

#include <Geode/loader/Setting.hpp>

namespace cw {
    class CW_API_DLL KofiSettingV3 final : public geode::SettingV3 {
    public:
        static geode::Result<std::shared_ptr<SettingV3>> parse(
            std::string key,
            std::string modID,
            json::Value const& json
        );

        bool load(json::Value const& json) override;
        bool save(json::Value& json) const override;

        bool isDefaultValue() const noexcept override;

        void reset() override;

        geode::SettingNodeV3* createNode(float width) override;
    };

    namespace ui {
        class CW_API_DLL KofiSettingNodeV3 final : public geode::SettingNodeV3 {
        protected:
            void updateState(cocos2d::CCNode* invoker) override;
            void onCommit() override;
            void onResetToDefault() override;

            bool init(std::shared_ptr<KofiSettingV3> setting, float width);

        public:
            static KofiSettingNodeV3* create(std::shared_ptr<KofiSettingV3> setting, float width);

            bool hasUncommittedChanges() const noexcept override;
            bool hasNonDefaultValue() const noexcept override;

            std::shared_ptr<KofiSettingV3> getSetting() const noexcept;
        };

        class CW_API_DLL KofiPopup final : public geode::Popup {
        protected:
            bool init(std::optional<geode::ZStringView> bg);

        public:
            static KofiPopup* create(std::optional<geode::ZStringView> bg = std::nullopt);
        };
    };
};