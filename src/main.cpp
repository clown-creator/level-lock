#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/EditLevelLayer.hpp>

using namespace geode::prelude;

static std::string g_lockedLevelName = "";

class $modify(LockedLevelInfoLayer, LevelInfoLayer) {
    void onPlay(CCObject* sender) {
        std::string currentName = this->m_level->m_levelName;

        // Si aucun niveau n'est encore verrouillé, on propose de le verrouiller
        if (g_lockedLevelName.empty()) {
            FLAlertLayer::create(
                "Verrouiller ce niveau ?",
                "Veux-tu bloquer le jeu sur <cy>" + currentName + "</c> ?\n(Annuler = jouer normalement sans bloquer)",
                "Annuler",
                "Oui, verrouiller",
                [this, sender, currentName](FLAlertLayer* layer, bool btn2) {
                    if (btn2) {
                        // Si l'utilisateur clique sur "Oui, verrouiller"
                        g_lockedLevelName = currentName;
                        FLAlertLayer::create(
                            "Niveau Verrouille !",
                            "Le jeu est maintenant bloque sur <cy>" + g_lockedLevelName + "</c>.",
                            "OK"
                        )->show();
                        LevelInfoLayer::onPlay(sender);
                    } else {
                        // Si l'utilisateur clique sur "Annuler", on lance le niveau sans le bloquer
                        LevelInfoLayer::onPlay(sender);
                    }
                }
            )->show();
            return;
        }

        // Si un niveau est déjà verrouillé, on vérifie si c'est le bon ou une copie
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
            FLAlertLayer::create(
                "Verrouiller ce niveau ?",
                "Veux-tu bloquer le jeu sur <cy>" + currentName + "</c> ?\n(Annuler = jouer normalement sans bloquer)",
                "Annuler",
                "Oui, verrouiller",
                [this, sender, currentName](FLAlertLayer* layer, bool btn2) {
                    if (btn2) {
                        g_lockedLevelName = currentName;
                        FLAlertLayer::create(
                            "Niveau Verrouille !",
                            "Le jeu est maintenant bloque sur <cy>" + g_lockedLevelName + "</c>.",
                            "OK"
                        )->show();
                        EditLevelLayer::onPlay(sender);
                    } else {
                        EditLevelLayer::onPlay(sender);
                    }
                }
            )->show();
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
