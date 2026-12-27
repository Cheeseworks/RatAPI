#pragma once

#include "../ns.hpp"

#include "../Macros.h"

#include "strings.hpp"

#include <Geode/utils/web.hpp>

#include <Geode/loader/Mod.hpp>

namespace cw {
    namespace web = geode::utils::web;

    namespace request {
        CW_API_DLL web::WebRequest base(uint64_t timeout = 10, geode::Mod* mod = geode::Mod::get());

        CW_API_DLL geode::utils::web::WebRequest setBytes(geode::utils::web::WebRequest other, geode::ByteVector data);
    };
};