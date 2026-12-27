#include <rhatt/ui/utils.hpp>

#include <rhatt/ui/nodes/KofiSetting.hpp>

#include <rhatt/util/rng.hpp>

#include <Geode/ui/MDPopup.hpp>
#include <Geode/ui/GeodeUI.hpp>

#include <Geode/utils/web.hpp>

#include <Geode/binding/GJUserScore.hpp>

using namespace geode::prelude;

int cw::getHighestZ() {
    return CW_HIGHEST_Z;
}

FLAlertLayer* cw::showAlert(ZStringView title, std::string content, ZStringView btn1, std::optional<ZStringView> btn2, AlertCallback callback, float width, bool cancelledByEscape) {
    return createQuickPopup(title, std::move(content), btn1, btn2.value_or(ZStringView{ nullptr }), width, std::move(callback), true, cancelledByEscape);
}

Button* cw::addHelpButton(CCNode* to, std::string content, bool useMarkdown, float btnScale, CCPoint const& offset) {
    auto infoBtn = Button::createWithSpriteFrameName(
        sprites::info,
        [cont = std::move(content), useMarkdown](auto) {
            if (useMarkdown) return MDPopup::create(
                                        true,
                                        "Help",
                                        cont,
                                        "OK",
                                        nullptr,
                                        nullptr
            )
                ->show();

            showAlert(
                "Help",
                cont,
                "OK"
            );
        }
    );
    infoBtn->setID("info-btn");
    infoBtn->setScale(btnScale);
    infoBtn->setZOrder(CW_HIGHEST_Z);

    to->addChildAtPosition(infoBtn, Anchor::TopRight, CCPoint{ -15.0f, -15.0f } + offset, false);
    return infoBtn;
}

ProfilePage* cw::showProfile(int accountID, bool ownProfile) {
    auto popup = ProfilePage::create(accountID, ownProfile);
    popup->show();

    return popup;
}

FLAlertLayer* cw::popups::showDiscord() {
    return showAlert(
        "Discord Community",
        "Join <cd>Cheeseworks</c>'s <cb>Discord server</c>?\n"
        "<cs>Get help, report bugs, and chat with other players!</c>",
        "Cancel",
        "OK",
        [](auto, bool ok) {
            if (ok) web::openLinkInBrowser("https://www.dsc.gg/cheeseworks");
        }
    );
}

void cw::popups::showSupport(std::optional<ZStringView> bg) {
    return KofiPopup::create(bg)->show();
}

void cw::popups::showMod(Mod* mod) {
    return openInfoPopup(mod);
}

void cw::popups::showChangelog(Mod* mod) {
    openChangelogPopup(mod);
}

void cw::popups::showKeybinds(std::optional<KeybindCategory> category, Mod* mod) {
    openKeybindsPopup(category, mod);
}

void cw::popups::showIssueReports(Mod* mod) {
    openIssueReportPopup(mod);
}

Button* cw::createProfileBtn(GJUserScore* user, ZStringView font) {
    return createProfileBtn(user->m_userName, user->m_accountID, font);
}

Button* cw::createProfileBtn(std::string username, int accountID, ZStringView font) {
    auto btn = Button::createWithLabel(
        std::move(username),
        font,
        [accountID](auto) {
            showProfile(accountID);
        }
    );
    btn->setID("view-profile-btn");
    btn->setScaleMultiplier(1.125f);

    return btn;
}

std::string cw::getRandomGameBg() {
    return fmt::format("game_bg_{:02}_001.png", rng::get(59, 1));
}

std::string cw::getRandomGameGrnd() {
    return fmt::format("groundSquare_{:02}_001.png", rng::get(22, 1));
}