#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/EditLevelLayer.hpp>

using namespace geode::prelude;

static std::string g_lockedLevelName = "";

class $modify(LockedLevelInfoLayer, LevelInfoLayer) {
    void onPlay(CCObject* sender) {
        std::string currentName = this->m_level->m_levelName;

        if (g_lockedLevelName.empty()) {
            g_lockedLevelName = currentName;
            FLAlertLayer::create(
                "Niveau Verrouille",
                "Tu es maintenant bloque sur <cy>" + currentName + "</c> (et ses copies) !",
                "OK"
            )->show();
            return;
        }

        if (currentName == g_lockedLevelName) {
            LevelInfoLayer::onPlay(sender);
        } else {
            FLAlertLayer::create(
                "Acces Refuse",
                "Tu ne peux jouer qu'a <cy>" + g_lockedLevelName + "</c> ou sa copie !",
                "OK"
            )->show();
        }
    }
};

class $modify(LockedEditLevelLayer, EditLevelLayer) {
    void onPlay(CCObject* sender) {
        std::string currentName = this->m_level->m_levelName;

        if (g_lockedLevelName.empty()) {
            g_lockedLevelName = currentName;
        }

        if (currentName == g_lockedLevelName) {
            EditLevelLayer::onPlay(sender);
        } else {
            FLAlertLayer::create(
                "Acces Refuse",
                "Tu ne peux jouer qu'a <cy>" + g_lockedLevelName + "</c> ou sa copie !",
                "OK"
            )->show();
        }
    }
};
