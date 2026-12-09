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
}

class $modify(LockLevelInfoLayer, LevelInfoLayer) {
    struct Fields {
        bool skipPrompt = false;
    };

    void onPlay(CCObject* sender) {
        int levelID = m_level ? m_level->m_levelID.value() : 0;

        // Local/editor levels are never locked
        if (levelID <= 0) {
            LevelInfoLayer::onPlay(sender);
            return;
        }

        int lockedID = getLockedLevelID();

        if (lockedID == levelID || m_fields->skipPrompt) {
            LevelInfoLayer::onPlay(sender);
            return;
        }

        if (lockedID != 0) {
            createQuickPopup(
                "Level Locked",
                fmt::format(
                    "You must complete <cy>{}</c> (ID: {}) first.",
                    getLockedLevelName(), lockedID
                ),
                "OK", "Unlock",
                [](auto, bool unlock) {
                    if (unlock) setLockedLevel(0, "");
                }
            );
            return;
        }

        Ref<LockLevelInfoLayer> self = this;
        std::string levelName = m_level->m_levelName;

        createQuickPopup(
            "Level Lock",
            "Lock this level?\nYou won't be able to play any other online level until you beat it.",
            "Play without lock", "Lock",
            [self, sender, levelID, levelName](auto, bool lock) {
                if (lock) setLockedLevel(levelID, levelName);
                else self->m_fields->skipPrompt = true;
                self->LevelInfoLayer::onPlay(sender);
            }
        );
    }
};

class $modify(LockPlayLayer, PlayLayer) {
    void levelComplete() {
        PlayLayer::levelComplete();

        if (m_isPracticeMode || m_isTestMode || !m_level) return;

        if (m_level->m_levelID.value() == getLockedLevelID()) {
            setLockedLevel(0, "");
        }
    }
};
