#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/CCMouseDispatcher.hpp>
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

class ZoomController;
static ZoomController* g_active = nullptr;

// Nó invisível que fica dentro do PauseLayer. Enquanto o menu de pausa existe,
// ele controla o zoom do PlayLayer e restaura tudo quando o menu é fechado.
class ZoomController : public CCNode {
protected:
    Ref<CCNode> m_target;       // o PlayLayer (retido, então é seguro mesmo se a fase fechar)
    CCPoint m_origPos;
    float m_origScale = 1.f;
    bool m_zoomed = false;
    bool m_menuHidden = false;

    static constexpr float kMaxZoom = 20.f;

    void onEnter() override {
        CCNode::onEnter();
        if (m_target) {
            m_origPos = m_target->getPosition();
            m_origScale = m_target->getScale();
        }
        g_active = this;
    }

    void onExit() override {
        if (m_target) {
            m_target->setScale(m_origScale);
            m_target->setPosition(m_origPos);
        }
        if (auto pause = this->getParent()) {
            pause->setVisible(true);
        }
        if (g_active == this) {
            g_active = nullptr;
        }
        CCNode::onExit();
    }

    void setMenuHidden(bool hidden) {
        m_menuHidden = hidden;
        // CCMenu ignora toques quando algum ancestral está invisível,
        // então esconder o PauseLayer também desativa os botões.
        if (auto pause = this->getParent()) {
            pause->setVisible(!hidden);
        }
    }

public:
    static ZoomController* create(CCNode* target) {
        auto ret = new ZoomController();
        if (ret->init()) {
            ret->m_target = target;
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    void toggleMenu() {
        this->setMenuHidden(!m_menuHidden);
    }

    // y vem do scroll do mouse. Retorna true se o scroll foi consumido.
    bool handleScroll(float y) {
        if (!m_target || y == 0.f) return false;

        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("alt-disables-zoom") &&
            CCKeyboardDispatcher::get()->getAltKeyPressed()) {
            return false;
        }

        // O GD entrega o scroll com o sinal invertido: scroll para cima => y < 0.
        float steps = mod->getSettingValue<bool>("invert-scroll") ? y : -y;
        float sensitivity = static_cast<float>(mod->getSettingValue<double>("zoom-sensitivity"));
        float factor = std::pow(1.1f, steps * sensitivity);

        float current = m_target->getScale();
        float minScale = m_origScale;
        float maxScale = m_origScale * kMaxZoom;
        float newScale = std::clamp(current * factor, minScale, maxScale);
        if (newScale == current) return true;

        if (newScale <= minScale + 0.001f) {
            // voltou ao normal: restaura posição e escala originais
            m_target->setScale(m_origScale);
            m_target->setPosition(m_origPos);
            if (m_zoomed && mod->getSettingValue<bool>("auto-show-menu")) {
                this->setMenuHidden(false);
            }
            m_zoomed = false;
            return true;
        }

        // zoom em torno do cursor: guarda o ponto local sob o mouse,
        // aplica a escala e corrige a posição para o ponto ficar no mesmo lugar.
        CCPoint mouse = cocos::getMousePos();
        CCPoint local = m_target->convertToNodeSpace(mouse);
        m_target->setScale(newScale);
        CCPoint after = m_target->convertToWorldSpace(local);
        m_target->setPosition(m_target->getPosition() + (mouse - after));

        if (!m_zoomed && mod->getSettingValue<bool>("auto-hide-menu")) {
            this->setMenuHidden(true);
        }
        m_zoomed = true;
        return true;
    }
};

class $modify(ZoomPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        if (auto playLayer = PlayLayer::get()) {
            if (auto controller = ZoomController::create(playLayer)) {
                controller->setID("zoom-controller"_spr);
                this->addChild(controller);
            }
        }
    }
};

class $modify(ZoomMouseDispatcher, CCMouseDispatcher) {
    bool dispatchScrollMSG(float y, float x) {
        if (g_active && g_active->handleScroll(y)) {
            return true;
        }
        return CCMouseDispatcher::dispatchScrollMSG(y, x);
    }
};

$execute {
    listenForKeybindSettingPresses("toggle-menu", [](Keybind const&, bool down, bool repeat, double) {
        if (down && !repeat && g_active) {
            g_active->toggleMenu();
        }
    });
}
