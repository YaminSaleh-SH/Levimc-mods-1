#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>

namespace {
constexpr char kIcon[] = R"svg(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 20 20" shape-rendering="crispEdges">
<path fill="#d3cbc3" d="M0 0h20v2H0zM0 2h2v18H0z"/>
<path fill="#231f1e" d="M18 1h2v19H1v-2h17z"/>
<path fill="#948980" d="M2 2h16v16H2z"/>
<path fill="#262835" d="M9 3h2v1h1v1h1V4h1v1h1v2h-1v1h1v1h1v2h-1v1h-1v1h1v2h-1v1h-1v-1h-1v1h-1v1H9v-1H8v-1H7v1H6v-1H5v-2h1v-1H5v-1H4V9h1V8h1V7H5V5h1V4h1v1h1V4h1z"/>
<path fill="#c2c8dc" d="M9 4h2v2h2V5h1v2h-1v2h2v2h-2v2h1v2h-1v-1h-2v2H9v-2H7v1H6v-2h1v-2H5V9h2V7H6V5h1v1h2z"/>
<path fill="#262835" d="M9 8h2v1h1v2h-1v1H9v-1H8V9h1z"/>
<path fill="#948980" d="M9 9h2v2H9z"/>
</svg>)svg";

class GameModeMod {
public:
  static GameModeMod &instance() {
    static GameModeMod mod;
    return mod;
  }
  GameModeMod() : mSelf(*ll::mod::NativeMod::current()) {}

  bool load() { return true; }

  bool enable() {
    bool ok = pl::modmenu::ModuleBuilder("gamemode.module", "Game Mode")
        .modId(mSelf.getId())
        .description("Toggle game mode (needs the behavior pack)")
        .defaultEnabled(true)
        .registerModule();
    if (!ok) return false;

    return pl::modmenu::ButtonBuilder("gamemode.button", "Game Mode")
        .moduleId("gamemode.module")
        .modId(mSelf.getId())
        .label("G")
        .svgIcon(kIcon)
        .androidKeyCode(16) // Android KEYCODE_9: hotbar slot 9
        .behavior(pl::modmenu::ButtonBehavior::Click)
        .registerButton();
  }

  bool disable() {
    pl::modmenu::unregisterButton("gamemode.button");
    pl::modmenu::unregisterModule("gamemode.module");
    return true;
  }

private:
  ll::mod::NativeMod &mSelf;
};
} // namespace

PL_REGISTER_MOD(GameModeMod, GameModeMod::instance())
