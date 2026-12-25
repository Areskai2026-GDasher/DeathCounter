#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode;

class $modify(DeathCounter, PlayLayer) {
struct Fields {
int deaths = 0;
cocos2d::CCLabelBMFont* counter = nullptr;
};

bool init(GJGameLevel* level, bool dontCreateObjects) {
  if (!PlayLayer::init(level, dontCreateObjects))
    return false;

    m_fields->counter = cocos2d::CCLabelBMFont::create("Deaths: 0", "bigFont.fnt");
    
    m_fields->counter->setPosition({ 100.f, cocos2d::CCDirector::sharedDirector()->getWinSize().height - 30.f });
    m_fields->counter->setScale(0.4f);
    this->addChild(m_fields->counter, 1000);
  
    return true;
  }

void destroyPlayer(PlayerObject* player, GameObject* object) {
  bool wasDead = m_playerDied;

  PlayLayer::destroyPlayer(player, object);

  if (!wasDead && m_playerDied && !m_isPracticeMode) {
    m_fields->deaths++;
    m_fields->counter->setString(
      ("Deaths: " + std::to_string(m_fields->deaths)).c_str()
      );
    }
  }
};
