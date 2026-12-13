#include <Geode/Geode.hpp>
#include <Geode/utils/Keyboard.hpp>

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

// Don't move anything while paused or while a popup is open.
static bool blocked(CCNode* editor) {
    for (CCNode* root : { static_cast<CCNode*>(CCDirector::get()->getRunningScene()), editor }) {
        if (!root) continue;
        for (auto child : CCArrayExt<CCNode*>(root->getChildren())) {
            if (typeinfo_cast<FLAlertLayer*>(child) || typeinfo_cast<EditorPauseLayer*>(child)) return true;
        }
    }
    return false;
}

// Catch the key before the game's keybind system sees it.
$on_mod(Loaded) {
    KeyboardInputEvent().listen([](KeyboardInputData& data) {
        auto key = data.key;
        int dir = key == KEY_A ? 0 : key == KEY_D ? 1 : key == KEY_W ? 2 : key == KEY_S ? 3 : -1;
        if (dir < 0 || data.action == KeyboardInputData::Action::Release) return ListenerResult::Propagate;
        // Shift is fine, Ctrl/Alt shortcuts behave as usual.
        if (data.modifiers.value & (KeyboardModifier::Control | KeyboardModifier::Alt | KeyboardModifier::Super)) {
            return ListenerResult::Propagate;
        }

        auto editor = LevelEditorLayer::get();
        if (!editor || !editor->m_editorUI || editor->m_playbackMode == PlaybackMode::Playing || blocked(editor)) {
            return ListenerResult::Propagate;
        }

        auto ui = editor->m_editorUI;
        bool selected = ui->m_selectedObject || (ui->m_selectedObjects && ui->m_selectedObjects->count() > 0);
        if (!selected) return ListenerResult::Propagate;

        auto arrow = findArrow(ui->m_dpadArrowButtons, dir);
        if (!arrow) {
            log::warn("Arrow buttons not found");
            return ListenerResult::Propagate;
        }
        arrow->activate(); // same as clicking it, so it uses the selected size
        return ListenerResult::Stop;
    }).leak();
}
