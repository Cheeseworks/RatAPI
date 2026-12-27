#pragma once

#include "DLL.hpp"

#define CW_OWNER 6408873

#define CW_API_ID "cheeseworks.api"
#define CW_GEODE_ID "geode.loader"

#define CW_HIGHEST_Z cocos2d::CCScene::get()->getHighestChildZ() + 1

#define CW_ARGON_UNWRAP(var)                                                                      \
    auto _tRes = co_await argon::startAuth();                                                     \
    if (_tRes.isErr()) co_return cw::WebRes(std::nullptr_t(), std::move(_tRes).unwrapErr(), 402); \
    var = std::move(_tRes).unwrap()