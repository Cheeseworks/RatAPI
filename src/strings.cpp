#include <rhatt/util/strings.hpp>

using namespace geode::prelude;
using namespace cw;

std::string str::plurals::appendS(std::string_view word, int64_t amount, bool uppercase) {
    return (amount != 1 && amount != -1) ? fmt::format("{}{}", word, uppercase ? "S" : "s") : std::string{ word };
}

std::string str::plurals::versatile(std::string_view singular, std::string_view plural, int64_t amount) {
    return std::string{ (amount != 1 && amount != -1) ? plural : singular };
}