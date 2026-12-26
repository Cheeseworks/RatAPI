#pragma once

#include "../ns.hpp"

#include "../util/strings.hpp"

#include "../ui/consts.hpp"

#include <Geode/ui/Button.hpp>

#include <Geode/loader/Mod.hpp>

#include <Geode/binding/ProfilePage.hpp>
#include <Geode/binding/FLAlertLayer.hpp>

namespace cw {
    CW_API_DLL int getHighestZ();

    using AlertCallback = geode::Function<void(FLAlertLayer*, bool)>;
    CW_API_DLL FLAlertLayer* showAlert(geode::ZStringView title, std::string content, geode::ZStringView btn1, std::optional<geode::ZStringView> btn2 = std::nullopt, AlertCallback callback = nullptr, float width = 350.0f, bool cancelledByEscape = false);

    CW_API_DLL geode::Button* addHelpButton(cocos2d::CCNode* to, std::string content, bool useMarkdown = false, float btnScale = 0.75f, cocos2d::CCPoint const& offset = {});
    CW_API_DLL ProfilePage* showProfile(int accountID, bool ownProfile = false);

    namespace popups {
        CW_API_DLL FLAlertLayer* showDiscord();
        CW_API_DLL void showSupport(std::optional<geode::ZStringView> bg = std::nullopt);

        CW_API_DLL void showMod(geode::Mod* mod = geode::Mod::get());
        CW_API_DLL void showChangelog(geode::Mod* mod = geode::Mod::get());
        CW_API_DLL void showKeybinds(std::optional<geode::KeybindCategory> category = std::nullopt, geode::Mod* mod = geode::Mod::get());
        CW_API_DLL void showIssueReports(geode::Mod* mod = geode::Mod::get());
    };

    CW_API_DLL geode::Button* createProfileBtn(GJUserScore* user, geode::ZStringView font = cw::font::big);
    CW_API_DLL geode::Button* createProfileBtn(std::string username, int accountID, geode::ZStringView font = cw::font::big);

    CW_API_DLL geode::ZStringView getRandomGameBg();
    CW_API_DLL geode::ZStringView getRandomGameGrnd();
};