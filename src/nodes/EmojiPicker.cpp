// #include <rhatt/ui/nodes/EmojiPicker.hpp>

// #include <rhatt/ui/anchor.hpp>
// #include <rhatt/ui/layout.hpp>

// #include <cue/Util.hpp>

// #include <Geode/ui/Button.hpp>
// #include <Geode/ui/ScrollLayer.hpp>
// #include <Geode/ui/Scrollbar.hpp>

// using namespace geode::prelude;
// using namespace cw;

// struct EmojiPicker::Impl final {
//     Ref<TextInput> textInput = nullptr;
//     NineSlice* bg = nullptr;
// };

// EmojiPicker::EmojiPicker() : m_impl(std::make_unique<Impl>()) {}
// EmojiPicker::~EmojiPicker() = default;

// bool EmojiPicker::init(TextInput* sender, CCSize const& size, ZStringView bg) {
//     m_impl->textInput = sender;

//     if (!CCNode::init()) return false;

//     setAnchorPoint(cw::anchor::center);
//     ignoreAnchorPointForPosition(false);
//     setContentSize(size);
//     setVisible(false);

//     m_impl->bg = cue::attachBackground(
//         this,
//         {
//             .sidePadding = 0.0f,
//             .verticalPadding = 0.0f,
//             .texture = bg.c_str(),
//             .id = "",
//         }
//     );

//     auto closeBtn = Button::createWithSpriteFrameName(
//         "GJ_closeBtn_001.png",
//         [this](auto) {
//             setVisible(false);
//         }
//     );
//     closeBtn->setID("close-btn");

//     addChildAtPosition(closeBtn, Anchor::TopLeft);

//     auto listLayout = cw::layout::createRow(1.25f)
//                           ->setMainAxisScaling(AxisScaling::None);

//     auto list = ScrollLayer::create({ getContentWidth() - 20.0f, getContentHeight() - 8.75f });
//     list->setID("emote-list");

//     list->m_contentLayer->setLayout(listLayout);

//     auto const& emojis = sender->getContentLabel()->getEmojiRegistry();
//     auto seqs = emojis.getSequences();

//     for (auto const& s : seqs) {
//         if (auto entry = emojis.find(s)) {
//             auto btn = Button::createWithNode(
//                 CCSprite::createWithSpriteFrame(entry->getEmoji()->getFrame()),
//                 [this, s](auto) {
//                     if (auto const str = string::utf32ToUtf8(s); str.isOk()) m_impl->textInput->setString(fmt::format("{}{}", m_impl->textInput->getString(), str.unwrap()));
//                 }
//             );
//             btn->setScaleMultiplier(1.125f);

//             list->m_contentLayer->addChild(btn);
//         };
//     };

//     list->m_contentLayer->updateLayout();
//     list->scrollToTop();

//     addChildAtPosition(list, Anchor::Left, { 5.0f, 0.0f }, anchor::left);

//     auto listScroll = Scrollbar::create(list);

//     addChildAtPosition(listScroll, Anchor::Right, { -5.0f, 0.0f }, anchor::right);

//     return true;
// }

// NineSlice* EmojiPicker::getBG() const noexcept {
//     return m_impl->bg;
// }

// EmojiPicker* EmojiPicker::create(TextInput* sender, CCSize const& size, ZStringView bg) {
//     auto ret = new EmojiPicker();
//     if (ret->init(sender, size, bg)) {
//         ret->autorelease();
//         return ret;
//     };

//     delete ret;
//     return nullptr;
// }