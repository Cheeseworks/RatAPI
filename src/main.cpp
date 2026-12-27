#include <rhatt/ui/nodes/KofiSetting.hpp>

#include <Geode/loader/Mod.hpp>
#include <Geode/loader/ModEvent.hpp>

using namespace geode::prelude;
using namespace cw;

$on_mod(Loaded) {
    (void)Mod::get()->registerCustomSettingType("kofi", &KofiSettingV3::parse);
}