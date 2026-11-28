#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/EditLevelLayer.hpp>

using namespace geode::prelude;

static std::string g_lockedLevelName = "";

// Fonction pour demander confirmation via une fenêtre Oui/Non
void showLockConfirmation(std::string levelName, std::function<void()> onConfirm) {
    auto alert = FLAlertLayer::create(
        "Verrouiller le niveau",
        "Veux-tu vraiment te bloquer sur <cy>" + levelName + "</c> ? (Impossible d'en changer sans relancer le jeu)",
        "Annuler",
        "Oui",
        [onConfirm](FLAlertLayer* layer, bool btn2) {
            // btn2 vaut true si on clique sur "Oui"
            if (btn2) {
                onConfirm();
            }
        }
    );
    alert->show();
}

class $modify(LockedLevelInfoLayer, LevelInfoLayer) {
    void onPlay(CCObject* sender) {
        std::string currentName = this->m_level->m_levelName;

        if (g_lockedLevelName.empty()) {
            showLockConfirmation(currentName, [this, sender]() {
                g_lockedLevelName = this->m_level->m_levelName;
                FLAlertLayer::create(
                    "Niveau Verrouille !",
                    "Le jeu est maintenant bloque sur <cy>" + g_lockedLevelName + "</c>.",
                    "OK"
                )->show();
                LevelInfoLayer::onPlay(sender);
            });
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
            showLockConfirmation(currentName, [this, sender]() {
                g_lockedLevelName = this->m_level->m_levelName;
                FLAlertLayer::create(
                    "Niveau Verrouille !",
                    "Le jeu est maintenant bloque sur <cy>" + g_lockedLevelName + "</c>.",
                    "OK"
                )->show();
                EditLevelLayer::onPlay(sender);
            });
            return;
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
