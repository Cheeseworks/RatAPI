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

        namespace slices {
            static constexpr auto brown = "GJ_square01.png";
            static constexpr auto blue = "GJ_square02.png";
            static constexpr auto green = "GJ_square03.png";
            static constexpr auto purple = "GJ_square04.png";
            static constexpr auto gray = "GJ_square05.png";
            static constexpr auto white = "GJ_square06.png";

            static constexpr auto blank = "GJ_square07.png";

            static constexpr auto round = "GJ_squareB_01.png";

            static constexpr auto geode = "GE_square01.png"_gode;
            static constexpr auto geode_alt = "GE_square02.png"_gode;

            static constexpr auto aqua = "GE_square03.png"_gode;
        };

        static constexpr auto close = "close.png"_gode;

        static constexpr auto info = "GJ_infoIcon_001.png";
        static constexpr auto warning = "info-warning.png"_gode;
        static constexpr auto alert = "info-alert.png"_gode;
    };
};