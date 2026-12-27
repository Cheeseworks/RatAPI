#pragma once

#include "../ns.hpp"

#include "../util/strings.hpp"

namespace cw {
    namespace font {
        static constexpr auto big = "bigFont.fnt";
        static constexpr auto gold = "goldFont.fnt";
        static constexpr auto chat = "chatFont.fnt";

        namespace geode {
            static constexpr auto mono = "mdFontMono.fnt"_gode;
            static constexpr auto regular = "mdFont.fnt"_gode;
            static constexpr auto italic = "mdFontI.fnt"_gode;
            static constexpr auto bold = "mdFontB.fnt"_gode;
            static constexpr auto boldItalic = "mdFontBI.fnt"_gode;
        };
    };

    namespace sprites {
        namespace squares {
            static constexpr auto white = "white-square.png"_gode;
            static constexpr auto black = "black-square.png"_gode;
        };

        static constexpr auto close = "close.png"_gode;
        static constexpr auto info = "GJ_infoIcon_001.png";
    };
};