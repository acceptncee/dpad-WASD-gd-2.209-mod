#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

static CCPoint worldPos(CCNode* n) {
    return n->getParent()->convertToWorldSpace(n->getPosition());
}

// Pick an arrow by where it sits on screen.
// dir: 0 = left, 1 = right, 2 = up, 3 = down
static CCMenuItemSpriteExtra* findArrow(CCArray* arrows, int dir) {
    if (!arrows || arrows->count() != 4) return nullptr;
    auto score = [dir](CCNode* n) {
        auto p = worldPos(n);
        return dir == 0 ? -p.x : dir == 1 ? p.x : dir == 2 ? p.y : -p.y;
    };
    CCMenuItemSpriteExtra* best = nullptr;
    for (auto btn : CCArrayExt<CCMenuItemSpriteExtra*>(arrows)) {
        if (!best || score(btn) > score(best)) best = btn;
    }
    return best;
}

class $modify(EditorUI) {
    void keyDown(enumKeyCodes key, double timestamp) {
        int dir = key == KEY_A ? 0 : key == KEY_D ? 1 : key == KEY_W ? 2 : key == KEY_S ? 3 : -1;
        auto kb = CCKeyboardDispatcher::get();
        bool selected = m_selectedObject || (m_selectedObjects && m_selectedObjects->count() > 0);

        // Ctrl/Alt shortcuts and everything else behave as usual.
        if (dir >= 0 && selected && !kb->getControlKeyPressed() && !kb->getAltKeyPressed()) {
            if (auto arrow = findArrow(m_dpadArrowButtons, dir)) {
                arrow->activate(); // same as clicking it, so it uses the selected size
                return;
            }
            log::warn("Arrow buttons not found");
        }

        EditorUI::keyDown(key, timestamp);
    }
};
