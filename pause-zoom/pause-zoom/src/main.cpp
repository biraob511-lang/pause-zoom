#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/CCMouseDispatcher.hpp>
#include <algorithm>
#include <cmath>

#ifdef GEODE_IS_WINDOWS
#include <Windows.h>
#endif

using namespace geode::prelude;

class ZoomController;
static ZoomController* g_active = nullptr;

#ifdef GEODE_IS_WINDOWS
// GetAsyncKeyState lê o mouse do sistema inteiro,
// então só vale quando a janela do jogo está em foco.
static bool gameFocused() {
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    return pid == GetCurrentProcessId();
}
#endif

// Nó invisível que fica dentro do PauseLayer. Enquanto o menu de pausa existe,
// ele controla o zoom e o arrastar do PlayLayer e restaura tudo ao fechar.
class ZoomController : public CCNode {
protected:
    Ref<CCNode> m_target;       // o PlayLayer (retido, então é seguro mesmo se a fase fechar)
    CCPoint m_origPos;
    float m_origScale = 1.f;
    bool m_zoomed = false;
    bool m_menuHidden = false;

    bool m_dragging = false;
    bool m_lmbWasDown = false;
    bool m_loggedUpdate = false;
    CCPoint m_lastMouse;

    static constexpr float kMaxZoom = 20.f;

    void onEnter() override {
        CCNode::onEnter();
        if (m_target) {
            m_origPos = m_target->getPosition();
            m_origScale = m_target->getScale();
        }
        g_active = this;
        this->scheduleUpdate();
    }

    void onExit() override {
        this->unscheduleUpdate();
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

    // Arrastar com o botão esquerdo: só com zoom e com o menu escondido
    // (assim não atrapalha os cliques nos botões do menu de pausa).
    void update(float dt) override {
        CCNode::update(dt);
#ifdef GEODE_IS_WINDOWS
        if (!m_target) return;

        if (!m_loggedUpdate) {
            m_loggedUpdate = true;
            log::info("Pause Zoom: update do arrastar esta rodando");
        }

        bool focused = gameFocused();
        bool lmb = focused && (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        bool canPan = m_zoomed && m_menuHidden;
        CCPoint mouse = cocos::getMousePos();

        // diagnóstico: avisa uma vez por clique quando o arrastar não pode começar
        if (lmb && !m_lmbWasDown && !canPan) {
            log::info("Pause Zoom: clique ignorado (com zoom: {}, menu escondido: {})", m_zoomed, m_menuHidden);
        }
        m_lmbWasDown = lmb;

        if (lmb && canPan) {
            if (m_dragging) {
                m_target->setPosition(m_target->getPosition() + (mouse - m_lastMouse));
            }
            m_dragging = true;
            m_lastMouse = mouse;
        } else {
            m_dragging = false;
        }
#endif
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
            // voltou ao normal: restaura posição e escala originais.
            // O menu NÃO reaparece sozinho (a não ser que a opção esteja ligada).
            m_target->setScale(m_origScale);
            m_target->setPosition(m_origPos);
            if (m_zoomed && mod->getSettingValue<bool>("show-menu-at-min-zoom")) {
                this->setMenuHidden(false);
            }
            m_zoomed = false;
            m_dragging = false;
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
