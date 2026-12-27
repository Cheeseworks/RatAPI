#include <rhatt/json/Include.h>

using namespace geode::prelude;
using namespace cw;

Result<CCPoint> json::Serialize<CCPoint>::fromJson(Value const& value) {
    CCPoint out;

    GEODE_UNWRAP_INTO(out.x, value["x"].asFloat());
    GEODE_UNWRAP_INTO(out.y, value["y"].asFloat());

    return Ok(out);
}

json::Value json::Serialize<CCPoint>::toJson(CCPoint const& value) {
    Value out;
    out["x"] = value.x;
    out["y"] = value.y;

    return out;
}

Result<CCSize> json::Serialize<CCSize>::fromJson(Value const& value) {
    CCSize out;

    GEODE_UNWRAP_INTO(out.width, value["width"].asFloat());
    GEODE_UNWRAP_INTO(out.height, value["height"].asFloat());

    return Ok(out);
}

json::Value json::Serialize<CCSize>::toJson(CCSize const& value) {
    Value out;
    out["width"] = value.width;
    out["height"] = value.height;

    return out;
}

Result<asp::Duration> json::Serialize<asp::Duration>::fromJson(Value const& value) {
    GEODE_UNWRAP_INTO(auto _utime, value.asUInt());
    return Ok(asp::Duration::fromSecs(_utime));
}

json::Value json::Serialize<asp::Duration>::toJson(asp::Duration const& value) {
    return Value{ value.seconds() };
}

Result<asp::SystemTime> json::Serialize<asp::SystemTime>::fromJson(Value const& value) {
    GEODE_UNWRAP_INTO(auto _utime, value.asUInt());
    return Ok(asp::SystemTime::fromUnix(_utime));
}

json::Value json::Serialize<asp::SystemTime>::toJson(asp::SystemTime const& value) {
    return Value{ value.timeSinceEpoch() };
}