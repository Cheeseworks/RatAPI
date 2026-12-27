# Rat's Library
**Miscellaneous utilities for my mods.**

<cd>by [Cheeseworks](user:6408873)!</c>

---

## About
This mod just has utilities and other convenient stuff I use in my other mods to ease development. *It does not do anything on its own*.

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
};
```

Feel free to explore the headers! The majority of this API contains oversimplified helpers for commonly-used utilities and nodes.

---

![🗨️](frame:gj_discordIcon_001.png?scale=0.375) **If you need help, join my [support Discord server](https://www.dsc.gg/cheeseworks) and ask! :)**