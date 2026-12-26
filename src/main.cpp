#include <rhatt/ui/nodes/KofiSetting.hpp>

#include <Geode/loader/Mod.hpp>
#include <Geode/loader/ModEvent.hpp>

using namespace geode::prelude;

$on_mod(Loaded) {
    (void)Mod::get()->registerCustomSettingType("kofi", &cw::KofiSettingV3::parse);
}