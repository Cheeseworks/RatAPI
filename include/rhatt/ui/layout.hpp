#pragma once

#include "../ns.hpp"

#include <Geode/ui/SimpleAxisLayout.hpp>

namespace cw::layout {
    CW_API_DLL geode::SimpleAxisLayout* createRow(float gap = 5.0f, bool reverse = false);
    CW_API_DLL geode::SimpleAxisLayout* createColumn(float gap = 5.0f, bool reverse = false);

    CW_API_DLL geode::SimpleAxisLayout* create(geode::Axis axis, float gap = 5.0f, bool reverse = false);
};