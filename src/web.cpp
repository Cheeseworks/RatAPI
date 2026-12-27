#include <rhatt/util/web.hpp>

using namespace geode::prelude;
using namespace cw;

web::WebRequest request::base(uint64_t timeout, Mod* mod) {
    auto loader = Loader::get();

    return web::WebRequest()
        .userAgent(
            fmt::format(
                "{}/{} ({}, Geode {}, GD {})",
                str::remove(mod->getName(), " "),
                mod->getVersion().toVString(false),
                platform::getString(),
                loader->getVersion(),
                loader->getGameVersion()
            )
        )
        .timeout(asp::Duration::fromSecs(timeout));
}

web::WebRequest request::setBytes(geode::utils::web::WebRequest other, ByteVector data) {
    return other.body(std::move(data));
}