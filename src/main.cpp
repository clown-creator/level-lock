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

class LockPromptDelegate : public FLAlertLayerProtocol {
private:
    Ref<LevelInfoLayer> m_layer;
    CCObject* m_sender;
    int m_levelID;
    std::string m_levelName;

public:
    static LockPromptDelegate* create(LevelInfoLayer* layer, CCObject* sender, int levelID, std::string const& levelName) {
        auto ret = new LockPromptDelegate();
        ret->m_layer = layer;
        ret->m_sender = sender;
        ret->m_levelID = levelID;
        ret->m_levelName = levelName;
        ret->autorelease();
        return ret;
    }

    void FLAlert_Clicked(FLAlertLayer*, bool btn2) override {
        if (!m_layer) return;

        if (btn2) {
            setLockedLevel(m_levelID, m_levelName);
        } else if (auto* lockLayer = typeinfo_cast<LevelInfoLayer*>(m_layer.data())) {
            // Marque le contournement uniquement si le layer est encore actif
            Mod::get()->setSavedValue<int>("temp-bypass-level-id", m_levelID);
        }

        m_layer->onPlay(m_sender);
    }
};

class $modify(LockLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) {
            return false;
        }
        return true;
    }

    void onPlay(CCObject* sender) {
        if (!m_level) {
            LevelInfoLayer::onPlay(sender);
            return;
        }

        int levelID = m_level->m_levelID.value();

        // Ignore les niveaux locaux / editeur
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

        int bypassID = Mod::get()->getSavedValue<int>("temp-bypass-level-id", 0);
        if (lockedID == levelID || bypassID == levelID) {
            Mod::get()->setSavedValue("temp-bypass-level-id", 0);
            LevelInfoLayer::onPlay(sender);
            return;
        }

        auto* delegate = LockPromptDelegate::create(this, sender, levelID, m_level->m_levelName);
        FLAlertLayer::create(
            delegate,
            "Level Lock",
            "Do you want to <cr>lock</c> this level?\nYou will not be able to play any other online level until you beat it.",
            "Play Without Lock",
            "Lock Level"
        )->show();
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
