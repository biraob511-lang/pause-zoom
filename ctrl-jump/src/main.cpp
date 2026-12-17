#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Windows.h>
#include <array>
#include <string>

using namespace geode::prelude;

namespace {
    enum Action : int {
        ACT_JUMP_P1,
        ACT_JUMP_P2,
        ACT_LEFT_P1,
        ACT_RIGHT_P1,
        ACT_LEFT_P2,
        ACT_RIGHT_P2,
        ACT_PAUSE,
        ACT_RESTART,
        ACT_PRACTICE,
        ACT_PLACE_CHECKPOINT,
        ACT_REMOVE_CHECKPOINT,
        ACT_COUNT
    };

    constexpr char const* kActionIds[ACT_COUNT] = {
        "jump-p1", "jump-p2", "left-p1", "right-p1", "left-p2", "right-p2",
        "pause", "restart", "practice", "place-checkpoint", "remove-checkpoint"
    };

    int keyToVk(std::string const& name) {
        if (name == "Left Ctrl") return VK_LCONTROL;
        if (name == "Right Ctrl") return VK_RCONTROL;
        if (name == "Left Shift") return VK_LSHIFT;
        if (name == "Right Shift") return VK_RSHIFT;
        if (name == "Left Alt") return VK_LMENU;
        if (name == "Right Alt") return VK_RMENU;
        if (name == "Caps Lock") return VK_CAPITAL;
        if (name == "Tab") return VK_TAB;
        if (name == "Menu Key") return VK_APPS;
        if (name == "Scroll Lock") return VK_SCROLL;
        if (name == "Pause Break") return VK_PAUSE;
        if (name == "Num Lock") return VK_NUMLOCK;
        if (name == "Mouse Middle") return VK_MBUTTON;
        if (name == "Mouse 4") return VK_XBUTTON1;
        if (name == "Mouse 5") return VK_XBUTTON2;
        return 0;
    }

    bool gameFocused() {
        HWND fg = GetForegroundWindow();
        if (!fg) return false;
        DWORD pid = 0;
        GetWindowThreadProcessId(fg, &pid);
        return pid == GetCurrentProcessId();
    }

    template <class T>
    void tryPause(T* layer) {
        if constexpr (requires { layer->pauseGame(false); }) {
            layer->pauseGame(false);
        } else if constexpr (requires { layer->pauseGame(); }) {
            layer->pauseGame();
        } else {
            log::warn("pauseGame not found in this game version");
        }
    }

    template <class T>
    void tryCreateCheckpoint(T* layer) {
        if constexpr (requires { layer->createCheckpoint(); }) {
            layer->createCheckpoint();
        } else {
            log::warn("createCheckpoint not found in this game version");
        }
    }

    template <class T>
    void tryRemoveCheckpoint(T* layer) {
        if constexpr (requires { layer->removeLastCheckpoint(); }) {
            layer->removeLastCheckpoint();
        } else {
            log::warn("removeLastCheckpoint not found in this game version");
        }
    }
}

class $modify(ExtraKeysPlayLayer, PlayLayer) {
    struct Fields {
        std::array<bool, ACT_COUNT> wasDown{};
    };

    void runAction(int action, bool down) {
        switch (action) {
            case ACT_JUMP_P1:  this->handleButton(down, 1, true);  break;
            case ACT_JUMP_P2:  this->handleButton(down, 1, false); break;
            case ACT_LEFT_P1:  this->handleButton(down, 2, true);  break;
            case ACT_RIGHT_P1: this->handleButton(down, 3, true);  break;
            case ACT_LEFT_P2:  this->handleButton(down, 2, false); break;
            case ACT_RIGHT_P2: this->handleButton(down, 3, false); break;
            case ACT_PAUSE:
                if (down) tryPause(this);
                break;
            case ACT_RESTART:
                if (down) this->resetLevel();
                break;
            case ACT_PRACTICE:
                if (down) this->togglePracticeMode(!this->m_isPracticeMode);
                break;
            case ACT_PLACE_CHECKPOINT:
                if (down) tryCreateCheckpoint(this);
                break;
            case ACT_REMOVE_CHECKPOINT:
                if (down) tryRemoveCheckpoint(this);
                break;
            default: break;
        }
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        bool focused = gameFocused();
        auto mod = Mod::get();

        for (int i = 0; i < ACT_COUNT; ++i) {
            int vk = keyToVk(mod->getSettingValue<std::string>(kActionIds[i]));
            bool down = focused && vk != 0 && (GetAsyncKeyState(vk) & 0x8000) != 0;

            if (down == m_fields->wasDown[i]) continue;
            m_fields->wasDown[i] = down;
            this->runAction(i, down);
        }
    }
};
