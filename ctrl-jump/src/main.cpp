#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

// Enquanto a fase está rodando, olha se o Ctrl está pressionado e
// manda o mesmo comando que o botão de pulo do jogador 1.
class $modify(CtrlJumpPlayLayer, PlayLayer) {
    struct Fields {
        bool ctrlDown = false;
    };

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        bool down = CCKeyboardDispatcher::get()->getControlKeyPressed();
        if (down == m_fields->ctrlDown) return;
        m_fields->ctrlDown = down;

        if (down) {
            this->pushButton(1, false);
        } else {
            this->releaseButton(1, false);
        }
    }
};
