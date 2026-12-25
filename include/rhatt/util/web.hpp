#pragma once

#include "../ns.hpp"

#include "../Macros.h"

#include "../util.hpp"

#include "strings.hpp"

#include <Geode/utils/web.hpp>

namespace cw {
    namespace web = geode::utils::web;

    namespace request {
        CW_API_DLL web::WebRequest base();

        CW_API_DLL geode::utils::web::WebRequest setBytes(geode::utils::web::WebRequest other, geode::ByteVector data);
    };
};