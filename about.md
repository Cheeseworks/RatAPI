# ![🌈](frame:player_special_02_001.png?scale=0.625) Rat's Library
**Miscellaneous utilities for my mods.**

<cd>by [Cheeseworks](user:6408873)!</c>

![🛠](frame:GJ_hammerIcon_001.png?scale=0.425) <cc>This is an **API** mod. It does not contain its own functionality and is *meant to be used by other mods*!</c>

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

![🗨️](frame:gj_discordIcon_001.png?scale=0.375) **If you need help, join my [support Discord server](https://www.dsc.gg/cheeseworks) and ask!** :3