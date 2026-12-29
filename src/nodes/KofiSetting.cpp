#include <rhatt/ui/nodes/KofiSetting.hpp>

#include <rhatt/ns.hpp>

#include <rhatt/ui/anchor.hpp>
#include <rhatt/ui/consts.hpp>
#include <rhatt/ui/utils.hpp>

#include <rhatt/ui/nodes/WebSprite.hpp>

#include <rhatt/util/strings.hpp>
#include <rhatt/util/colors.hpp>

#include <cue/Util.hpp>
#include <cue/RepeatingBackground.hpp>

#include <Geode/ui/BoxedLabel.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>
#include <Geode/ui/ButtonBackgroundSprite.hpp>

#include <Geode/utils/web.hpp>

#include <Geode/loader/Mod.hpp>

#include <Geode/cocos/misc_nodes/CCClippingNode.h>

using namespace geode::prelude;
using namespace cw;

namespace cw::impl {
    inline auto addGradient(CCClippingNode* clip, std::optional<int> zOrder = std::nullopt) {
        auto grad = CCLayerGradient::create(to4B(colors::rat::pink, 125), to4B(colors::rat::gray, 125), { 45.0f, 45.0f });
        grad->ignoreAnchorPointForPosition(false);
        grad->setContentSize(clip->getContentSize());
        grad->setBlendFunc({ GL_ONE, GL_ONE_MINUS_SRC_ALPHA });
        grad->setOpacity(100);
        grad->setZOrder(zOrder.value_or(CW_HIGHEST_Z));

        clip->addChildAtPosition(grad, Anchor::Center, {}, anchor::center);

        return grad;
    }
};

Result<std::shared_ptr<SettingV3>> KofiSettingV3::parse(std::string key, std::string modID, cw::json::Value const& json) {
    auto res = std::make_shared<KofiSettingV3>();
    auto root = checkJson(json, "KofiSettingV3");

    res->init(std::move(key), std::move(modID), root);
    res->parseNameAndDescription(root);
    res->parseEnableIf(root);

    root.checkUnknownKeys();

    return root.ok(std::static_pointer_cast<SettingV3>(res));
}

bool KofiSettingV3::load(cw::json::Value const&) {
    return true;
}

bool KofiSettingV3::save(cw::json::Value&) const {
    return true;
}

bool KofiSettingV3::isDefaultValue() const noexcept {
    return true;
}

void KofiSettingV3::reset() {}

SettingNodeV3* KofiSettingV3::createNode(float width) {
    return KofiSettingNodeV3::create(std::static_pointer_cast<KofiSettingV3>(shared_from_this()), width);
}

bool KofiSettingNodeV3::init(std::shared_ptr<KofiSettingV3> setting, float width) {
    if (!SettingNodeV3::init(setting, width)) return false;

    setContentHeight(getContentHeight() * 1.675f);
    updateLayout();

    getNameMenu()->setVisible(false);
    getButtonMenu()->setVisible(false);

    auto clip = CCClippingNode::create(getChildByType<CCLayerColor>());
    clip->setContentSize(getContentSize());
    clip->setAlphaThreshold(0.0f);

    addChildAtPosition(clip, Anchor::Center, {}, anchor::center);

    auto bgSpr = getRandomGameBg();

    auto bg = cue::RepeatingBackground::create(bgSpr.c_str(), 0.375f, cue::RepeatMode::X, clip->getContentSize());
    bg->setColor(colors::darkGray);
    bg->setOpacity(200);
    bg->setSpeed(0.375f);
    bg->setZOrder(-9);

    clip->addChildAtPosition(bg, Anchor::BottomLeft, {}, anchor::left);

    impl::addGradient(clip, -8);

    auto btnSpr = ButtonBackgroundSprite::createWithNodeLabel(
        CCSprite::createWithSpriteFrameName("particle_357_001.png"),
        "Support me on Ko-fi!",
        cw::font::gold,
        "btn_base_kofi.png"_rat
    );
    btnSpr->setPadding(Padding{ 12.5f, 6.75f, 15.0f, 6.75f });
    btnSpr->setNodeScale(1.75f);
    btnSpr->setLabelScale(0.425f);

    btnSpr->getBG()->getLayout<AxisLayout>()->setAxisAlignment(AxisAlignment::Start);
    btnSpr->getBG()->updateLayout();

    btnSpr->getLabel()->setPositionY(btnSpr->getLabel()->getPositionY() + 2.5f);

    auto btn = Button::createWithNode(
        btnSpr,
        [bgSpr = std::move(bgSpr)](auto) {
            Notification::create("Opening in browser...", NotificationIcon::Loading)->show();
            web::openLinkInBrowser("https://cwrk.cc/kofi");
        }
    );
    btn->setID("support-me-btn");
    btn->setScale(0.5f);
    btn->setScaleMultiplier(1.125f);

    addChildAtPosition(btn, Anchor::Center, { 0.0f, -10.0f });

    auto label = BoxedLabel::create("<cc>Enjoying my work?</c> Feel free to <cd>support me</c> through my <cp>Ko-fi page</c> to help continue my projects!", cw::font::chat, getContentWidth() - 12.5f);
    label->setID("label-box");
    label->setTextScale(0.5f);
    label->setBoxOpacity(200);

    addChildAtPosition(label, Anchor::Center, { 0.0f, 12.5f });

    static auto const isImgPlus = Loader::get()->isModLoaded("prevter.imageplus");

    auto wiggly = CCSprite::create(isImgPlus ? "wiggly.gif"_rat : "wiggly.png"_rat);
    wiggly->setID("little-guy");
    wiggly->setZOrder(CW_HIGHEST_Z);

    cue::rescaleToMatch(wiggly, 50.0f);

    clip->addChildAtPosition(wiggly, Anchor::BottomLeft, { 50.0f, -(wiggly->getScaledContentHeight()) }, false);

    wiggly->runAction(
        CCEaseExponentialOut::create(
            CCMoveTo::create(
                0.375f,
                { wiggly->getPositionX(), 12.5f }
            )
        )
    );

    updateState(nullptr);

    return true;
}

void KofiSettingNodeV3::updateState(CCNode* invoker) {
    SettingNodeV3::updateState(invoker);
}

void KofiSettingNodeV3::onCommit() {}
void KofiSettingNodeV3::onResetToDefault() {}

KofiSettingNodeV3* KofiSettingNodeV3::create(std::shared_ptr<KofiSettingV3> setting, float width) {
    auto ret = new KofiSettingNodeV3();
    if (ret->init(setting, width)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}

bool KofiSettingNodeV3::hasUncommittedChanges() const noexcept {
    return false;
}

bool KofiSettingNodeV3::hasNonDefaultValue() const noexcept {
    return false;
}

std::shared_ptr<KofiSettingV3> KofiSettingNodeV3::getSetting() const noexcept {
    return std::static_pointer_cast<KofiSettingV3>(SettingNodeV3::getSetting());
}

bool KofiPopup::init(std::optional<ZStringView> bgSpr) {
    if (!Popup::init(275.0f, 160.0f, "GJ_square04.png")) return false;

    setID("kofi"_rat);
    setTitle("Support my work!");
    setCloseButtonSpr(CircleButtonSprite::createWithSpriteFrameName("close.png"_gode, 0.875f, CircleBaseColor::Pink), 0.825f);

    m_bgSprite->setZOrder(-9);

    auto bgClip = CCClippingNode::create(m_bgSprite);
    bgClip->setZOrder(-2);
    bgClip->setContentSize(m_mainLayer->getContentSize());
    bgClip->setAlphaThreshold(0.0f);

    m_mainLayer->addChildAtPosition(bgClip, Anchor::Center, {}, anchor::center);

    auto bg = cue::RepeatingBackground::create((bgSpr.value_or(getRandomGameBg())).c_str(), 0.5f, cue::RepeatMode::X, m_mainLayer->getContentSize());
    bg->setColor(colors::darkGray);
    bg->setSpeed(0.5f);

    bgClip->addChild(bg, -1);

    impl::addGradient(bgClip);

    auto border = cue::createBackground(
        ccpAdd(m_bgSprite->getScaledContentSize(), { 1.25f, 1.25f }),
        {
            .opacity = 255,
            .texture = "GJ_square07.png",
            .zOrder = -1,
            .id = "",
        }
    );

    m_mainLayer->addChildAtPosition(border, Anchor::Center);

    auto label = BoxedLabel::create("You may choose to <cd>donate a humble amount</c> or <cg>pay for a mod commission</c> as a means to support me. <cy>Press the badge below</c> to get started.", font::chat, m_mainLayer->getContentWidth() - 20.0f);
    label->setTextScale(0.5f);
    label->setBoxColor(colors::rat::gray);
    label->setBoxOpacity(255);

    m_mainLayer->addChildAtPosition(label, Anchor::Top, { 0.0f, -35.0f }, anchor::top);

    auto supportBtn = Button::createWithSpriteFrameName(
        "badge_cw_kofi.png"_rat,
        [](auto) {
            web::openLinkInBrowser("https://cwrk.cc/kofi");
        }
    );
    supportBtn->setID("donate-btn");
    supportBtn->setScaleMultiplier(1.125f);
    supportBtn->setEnabled(false);
    supportBtn->setScale(0.0f);

    static constexpr auto SUPPORT_BTN_SCALE = 1.75f;

    supportBtn->setClickAnimation(CCEaseExponentialOut::create(CCScaleTo::create(0.275f, SUPPORT_BTN_SCALE * supportBtn->getScaleMultiplier())));
    supportBtn->setReleaseAnimation(CCEaseSineOut::create(CCScaleTo::create(0.325f, SUPPORT_BTN_SCALE)));

    m_mainLayer->addChildAtPosition(supportBtn, Anchor::Center, { 0.0f, -27.5f });

    static constexpr auto PARTICLE_STRING = "30,2065,2,885,3,705,155,3,156,4,21,1006,22,1006,145,50a-1a1.25a0.25a25a90a0a20a0a40a40a0a0a0a0a0a0a6a4a0a0a1a0a1a0a1a0a1a0a3a2a0a0a1a0a1a0a1a0a1a0a0a0a0a0a0a42a100a0a-360a0a0a2a1a0a0a0a41a0a0a0a0a0a0a0a0a0a0a0a0a0a0;";

    auto particles = GameToolbox::particleFromString(PARTICLE_STRING, CCParticleSystemQuad::create(), false);
    particles->setScale(1.125f);
    particles->setStartColor(to4F(to4B(colors::rat::gray)));
    particles->setZOrder(-1);

    particles->stopSystem();

    bgClip->addChildAtPosition(particles, Anchor::Center, { 0.0f, -27.5f }, anchor::center, false);

    supportBtn->runAction(
        CCSequence::createWithTwoActions(
            CCEaseExponentialInOut::create(
                CCScaleTo::create(0.875f, SUPPORT_BTN_SCALE)
            ),
            CallFuncExt::create(
                [particles, supportBtn]() {
                    particles->resetSystem();
                    particles->update(0.125f);

                    supportBtn->setEnabled(true);
                }
            )
        )
    );

    cw::addHelpButton(
        m_mainLayer,
        "<cc>Thank you for enjoying my mods</c>, and <cd>thanks for considering supporting me</c>!"
    );

    auto discordBtn = Button::createWithSpriteFrameName(
        "gj_discordIcon_001.png",
        [](auto) {
            cw::popups::showDiscord();
        }
    );
    discordBtn->setID("discord-btn");
    discordBtn->setScale(0.875f);
    discordBtn->setScaleMultiplier(1.25f);

    m_mainLayer->addChildAtPosition(discordBtn, Anchor::BottomLeft, { 20.0f, 20.0f });

    return true;
}

KofiPopup* KofiPopup::create(std::optional<ZStringView> bg) {
    auto ret = new KofiPopup();
    if (ret->init(bg)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}