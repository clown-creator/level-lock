#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

// niveau pour lequel on a choisi "Play without lock"
static int g_freeID = 0;

static int getLockedID() {
    return Mod::get()->getSavedValue<int>("locked-level", 0);
}
static void setLockedID(int id) {
    Mod::get()->setSavedValue<int>("locked-level", id);
}

class $modify(LockLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        g_freeID = 0; // nouvel écran de niveau : on redemande
        return LevelInfoLayer::init(level, challenge);
    }

    void onPlay(CCObject* sender) {
        int id = m_level->m_levelID.value();

        // niveaux locaux : on ne touche à rien
        if (id == 0) return LevelInfoLayer::onPlay(sender);

        int locked = getLockedID();

        // un autre niveau est locké -> on bloque
        if (locked != 0 && locked != id) {
            FLAlertLayer::create(
                "Locked",
                fmt::format("Tu dois d'abord finir le niveau <cy>{}</c> !", locked),
                "OK"
            )->show();
            return;
        }

        // niveau locké, ou "Play without lock" déjà choisi
        if (locked == id || g_freeID == id) {
            return LevelInfoLayer::onPlay(sender);
        }

        Ref<LockLevelInfoLayer> self = this;
        createQuickPopup(
            "Lock mode",
            "Veux-tu <cr>locker</c> ce niveau ?\nTu ne pourras pas jouer a un autre niveau avant de l'avoir fini.",
            "Play without lock", "Lock",
            [self, sender, id](auto, bool lockBtn) {
                if (lockBtn) setLockedID(id);
                else g_freeID = id;
                self->LevelInfoLayer::onPlay(sender);
            }
        );
    }
};

class $modify(LockPlayLayer, PlayLayer) {
    void levelComplete() {
        PlayLayer::levelComplete();

        if (!m_isPracticeMode && !m_isTestMode) {
            if (m_level->m_levelID.value() == getLockedID()) {
                setLockedID(0); // niveau fini -> on déverrouille
            }
        }
    }
};
