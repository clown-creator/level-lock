#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

namespace {
    int getLockedLevelID() {
        return Mod::get()->getSavedValue<int>("locked-level-id", 0);
    }

    std::string getLockedLevelName() {
        return Mod::get()->getSavedValue<std::string>("locked-level-name", "Unknown");
    }

    void setLockedLevel(int id, std::string const& name) {
        Mod::get()->setSavedValue("locked-level-id", id);
        Mod::get()->setSavedValue("locked-level-name", name);
    }

    void clearLockedLevel() {
        setLockedLevel(0, "");
    }
}

class $modify(LockLevelInfoLayer, LevelInfoLayer) {
    struct Fields {
        bool m_bypassPrompt = false;
    };

    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) {
            return false;
        }
        m_fields->m_bypassPrompt = false;
        return true;
    }

    void onPlay(CCObject* sender) {
        if (!m_level) {
            LevelInfoLayer::onPlay(sender);
            return;
        }

        int levelID = m_level->m_levelID.value();

        // Ignore local editor levels
        if (levelID <= 0) {
            LevelInfoLayer::onPlay(sender);
            return;
        }

        int lockedID = getLockedLevelID();

        if (lockedID != 0 && lockedID != levelID) {
            FLAlertLayer::create(
                "Level Locked",
                fmt::format(
                    "You must complete <cy>{}</c> (ID: {}) before playing another level!",
                    getLockedLevelName(),
                    lockedID
                ),
                "OK"
            )->show();
            return;
        }

        if (lockedID == levelID || m_fields->m_bypassPrompt) {
            LevelInfoLayer::onPlay(sender);
            return;
        }

        Ref<LockLevelInfoLayer> self = this;
        std::string levelName = m_level->m_levelName;

        createQuickPopup(
            "Level Lock",
            "Do you want to <cr>lock</c> this level?\nYou will not be able to play any other online level until you beat it.",
            "Play Without Lock",
            "Lock Level",
            [self, sender, levelID, levelName](auto, bool lockBtn) {
                if (!self) return;

                if (lockBtn) {
                    setLockedLevel(levelID, levelName);
                } else {
                    self->m_fields->m_bypassPrompt = true;
                }
                self->LevelInfoLayer::onPlay(sender);
            }
        );
    }
};

class $modify(LockPlayLayer, PlayLayer) {
    void levelComplete() {
        PlayLayer::levelComplete();

        if (!m_level || m_isPracticeMode || m_isTestMode) {
            return;
        }

        if (m_level->m_levelID.value() == getLockedLevelID()) {
            clearLockedLevel();
        }
    }
};
