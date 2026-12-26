#include <rhatt/ui/nodes/KofiSetting.hpp>

#include <rhatt/ns.hpp>

#include <rhatt/ui/consts.hpp>

#include <rhatt/ui/nodes/WebSprite.hpp>

#include <rhatt/util/rng.hpp>
#include <rhatt/util/strings.hpp>

#include <cue/Util.hpp>

#include <Geode/ui/BoxedLabel.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>
#include <Geode/ui/ButtonBackgroundSprite.hpp>

#include <Geode/utils/web.hpp>

#include <Geode/loader/Mod.hpp>

#include <Geode/cocos/misc_nodes/CCClippingNode.h>

using namespace geode::prelude;
using namespace cw;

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
    clip->setAnchorPoint({ 0.5f, 0.5f });
    clip->setContentSize(getContentSize());
    clip->setAlphaThreshold(0.0f);

    addChildAtPosition(clip, Anchor::Center);

    auto bg = CCSprite::create(fmt::format("game_bg_{:02}_001.png", rng::get(59, 1)).c_str());
    bg->setScale(getContentWidth() / bg->getScaledContentWidth());
    bg->setColor({ 75, 75, 75 });
    bg->setOpacity(200);
    bg->setZOrder(-9);

    clip->addChildAtPosition(bg, Anchor::Center, { 0.0f, bg->getScaledContentHeight() * 0.2f });

    auto bgGrad = CCLayerGradient::create({ 165, 80, 150, 125 }, { 50, 40, 45, 125 }, { 45.0f, 45.0f });
    bgGrad->setAnchorPoint({ 0.5f, 0.5f });
    bgGrad->ignoreAnchorPointForPosition(false);
    bgGrad->setContentSize(clip->getContentSize());
    bgGrad->setBlendFunc({ GL_ONE, GL_ONE_MINUS_SRC_ALPHA });
    bgGrad->setOpacity(100);
    bgGrad->setZOrder(-8);

    clip->addChildAtPosition(bgGrad, Anchor::Center);

    auto btnSpr = ButtonBackgroundSprite::createWithNodeLabel(
        CCSprite::createWithSpriteFrameName("particle_357_001.png"),
        "Support me on Ko-fi!",
        cw::font::gold,
        "GE_button_03.png"_gode
    );
    btnSpr->setPadding(Padding{ 12.5f, 6.75f, 15.0f, 6.75f });
    btnSpr->setNodeScale(1.75f);
    btnSpr->setLabelScale(0.425f);

    btnSpr->getBG()->getLayout<AxisLayout>()->setAxisAlignment(AxisAlignment::Start);
    btnSpr->getBG()->updateLayout();

    btnSpr->getLabel()->setPositionY(btnSpr->getLabel()->getPositionY() + 2.5f);

    auto btn = Button::createWithNode(
        btnSpr,
        [](auto) {
            KofiPopup::create()->show();
        }
    );
    btn->setID("support-me-btn");
    btn->setScale(0.5f);
    btn->setScaleMultiplier(1.125f);

    addChildAtPosition(btn, Anchor::Center, { 0.0f, -10.0f });

    auto label = BoxedLabel::create("Enjoying my work? Feel free to <cd>support me</c> or <cg>commission a mod for yourself</c> through my <cp>Ko-fi page</c>!", cw::font::chat, getContentWidth() - 12.5f);
    label->setID("label-box");
    label->setTextScale(0.5f);
    label->setBoxOpacity(200);

    addChildAtPosition(label, Anchor::Center, { 0.0f, 12.5f });

    static auto isImgPlus = Loader::get()->isModLoaded("prevter.imageplus");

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

bool KofiPopup::init() {
    if (!Popup::init(270.0f, 150.0f, "GJ_square04.png")) return false;

    setID("kofi"_spr);
    setTitle("Support my work!");
    setCloseButtonSpr(CircleButtonSprite::createWithSpriteFrameName("close.png"_gode, 0.875f, CircleBaseColor::Pink), 0.825f);

    cw::addHelpButton(
        m_mainLayer,
        "<cd>Thank you for your support!</c>"
    );

    auto discordBtn = Button::createWithSpriteFrameName(
        "gj_discordIcon_001.png",
        [](auto) {
            cw::popups::showDiscord();
        }
    );
    discordBtn->setID("discord-btn");
    discordBtn->setScale(0.875f);

    m_mainLayer->addChildAtPosition(discordBtn, Anchor::BottomLeft, { 20.0f, 20.0f });

    return true;
}

KofiPopup* KofiPopup::create() {
    auto ret = new KofiPopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}