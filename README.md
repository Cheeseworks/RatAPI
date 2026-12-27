<div align="center">
<h1><a href="https://geode-sdk.org/mods/cheeseworks.api"><img src="logo.png" width="25" alt="The mod's logo." /></a> Rat's Library</h1>

[![Mod Version](https://api.geode-sdk.org/v1/mods/cheeseworks.api/status_badge?stat=version)](https://geode-sdk.org/mods/cheeseworks.api)
[![Downloads](https://api.geode-sdk.org/v1/mods/cheeseworks.api/status_badge?stat=downloads)](https://geode-sdk.org/mods/cheeseworks.api)
[![Geometry Dash Version](https://api.geode-sdk.org/v1/mods/cheeseworks.api/status_badge?stat=gd_version)](https://geode-sdk.org/mods/cheeseworks.api)
[![Geode Version](https://api.geode-sdk.org/v1/mods/cheeseworks.api/status_badge?stat=geode_version)](https://geode-sdk.org/mods/cheeseworks.api)

[![ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://kofi.cheeseworks.gay/)
</div>

---

## About
This mod just has utilities and other convenient stuff I use in my other mods to ease development.

---

### Use
This mod contains common sprites and UI nodes that my other mods make use of. It also has a lot of convenient utilities carried over from the previous *[rhatt's geode sillies](https://github.com/Cheeseworks/rhatts-geode-sillies)* library. This mod was made to allow internal changes and bugfixes to carry over to my other mods without having to manually update each one, and of course, to reduce binary size on each mod.

First, note everything is under the **`cw::`** namespace. Avoid declaring `using namespace cw;`.

```cpp
#include <rhatt/prelude.h>

class $modify(MenuLayer) {
    bool init() {
        auto rawr = cw::WebSprite::create({ 67.0f, 42.0f });
        // and do stuff...
    }
}; // :3
```

Feel free to explore the headers! The majority of this API contains oversimplified helpers for commonly-used utilities and nodes.

#### `WebSprite`
> `<rhatt/ui/nodes/WebSprite.hpp>`

A container node for a `geode::LazySprite` that allows customizing web request data and provides a simpler API.

#### `NumberInputPopup`
> `<rhatt/ui/nodes/NumberInputPopup.hpp>`

A [proposed Geode feature](https://github.com/geode-sdk/geode/pull/2315) that serves as a clean alternative to Rob's `SetIDPopup` which replaces the delegate with a `geode::Function` callback and provides more customization.

#### `DelegateDirector`
> `<rhatt/util/DelegateDirector.hpp>`

An overengineered, possibly silly singleton that inherits a bunch of user and level-related delegates and provides a cleaner callback-based API. This is how badly I *didn't* wanna deal with manually parsing Boomlings web requests...

---

### Changelog
###### What's new?!
**[📜 View the latest updates and patches](./changelog.md)**

### Issues
###### What's wrong?!
**[⚠️ Report a problem with the mod](../../issues/)**

### Development
###### Work with the mod directly.
**[⌨️ Check the API out](./include/)**