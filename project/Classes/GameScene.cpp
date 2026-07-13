//
//  GameScene.cpp
//  SpaceInvaders
//
//  Created by hoangbui-fe on 12/7/26.
//
//

#include "GameScene.hpp"
#include "StyleGuide.h"

USING_NS_CC;

GameScene::GameScene() {

}

GameScene::~GameScene() {

}

Scene* GameScene::createGameScene() {
	auto pRet = new GameScene();
	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	} else {
		delete pRet;
		pRet = nullptr;
		return nullptr;
	}
}

bool GameScene::init() {
	if (!Scene::init()) {
		return false;
	}

	{
		this->initValues();
		this->initObjects();
	}

	return true;
}

void GameScene::update(float delta) {
	Scene::update(delta);
    
    if (_gameState != GameState::Playing) {
        return;
    }
    
    _updateCannonPosition(delta);
    _updateAliens(delta);
    _updateProjectile(delta);
    _updateBomb(delta);
    _checkProjectileCollision();
    _checkBombCollision();
}

void GameScene::onEnter() {
	Scene::onEnter();
    _setupKeyboard();
    scheduleUpdate();
    _gameState = GameState::Playing;
    _updateLives();
    _updateScore();
}

void GameScene::onExit() {
	Scene::onExit();
	
}

#pragma mark - ### Private Methods ###
void GameScene::initValues() {
	_winSize = Director::getInstance()->getWinSize();
	_center = _winSize * 0.5f;
	_safeArea = Director::getInstance()->getSafeAreaRect();
    
    _direction = RIGHT_DIRECTION;
    _lives = GAME::MAX_LIVES;
    _stepInterval = GAME::STEP_INTERVAL;
}

void GameScene::initObjects() {
    _createBG();
    _createHUD();
    _createInvaders();
    _createCannon();
}

void GameScene::_createBG() {
    auto pLayer = LayerColor::create(Color4B(ASSETS::BACKGROUND_COLOR), _winSize.width, _winSize.height);
    this->addChild(pLayer, kChildTagBackground);
}

void GameScene::_createHUD()
{
    auto title = Label::createWithTTF("SPACE INVADERS", "fonts/arial.ttf", 32);

    title->setTextColor(Color4B(ASSETS::TITLE_COLOR));
    title->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
    title->setPosition(20.0f, 740.0f);

    addChild(title, kChildTagHUD);


    auto lives = Label::createWithTTF(
        "Lives: 3",
        "fonts/arial.ttf",
        22
    );

    lives->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
    lives->setPosition(
        20,
        700
    );

    addChild(lives, kChildTagHUD);
    _pLblLives = lives;

    auto score = Label::createWithTTF(
        "Score: 0",
        "fonts/arial.ttf",
        22
    );

    score->setAnchorPoint(Vec2::ANCHOR_TOP_RIGHT);

    score->setPosition(
        620,
        740
    );

    addChild(score, kChildTagHUD);
    _pLblScore = score;


    auto help = Label::createWithTTF(
        "Arrow keys to move, Space to fire, R to restart",
        "fonts/arial.ttf",
        18
    );

    help->setAnchorPoint(Vec2::ANCHOR_MIDDLE_BOTTOM);

    help->setPosition(
        320,
        20
    );

    addChild(help, kChildTagHUD);
    
    auto banner =
        LayerColor::create(
            Color4B(0,0,0,180),
            400,
            300
        );


    banner->setPosition(Vec2(_center.x - 200.0f, _center.y - 150.0f));
    banner->setVisible(false);
    addChild(banner, kChildTagResultBanner);
    _pBanner = banner;

    auto bannerLabel =
        Label::createWithTTF(
            "",
            "fonts/arial.ttf",
            38
        );


    bannerLabel->setAlignment(
        TextHAlignment::CENTER
    );
    bannerLabel->setPosition(_pBanner->getBoundingBox().size * 0.5f);
    _pBanner->addChild(bannerLabel, kChildTagResultText);
    
    _pLblResult = bannerLabel;
}

void GameScene::_createInvaders() {
    const float startX = 50;
    const float startY = 620;

    const float gapX = GAME::INFORMATION_GAP_X;
    const float gapY = GAME::INFORMATION_GAP_Y;

    for(int row = 0; row < GAME::INFORMATION_ROW; row++) {
        for(int col = 0; col < GAME::INFORMATION_COL; col++) {
            auto spriteName = GAME::MAP_ALIEN_BY_ROW.at(row);
            auto pSprite = Sprite::create(spriteName);
            pSprite->setPosition(
                startX + col * gapX,
                startY - row * gapY
            );
            this->addChild(pSprite, kChildTagAlien);

            Alien alien;
            alien.pSprite = pSprite;
            _aliens.push_back(alien);
        }
    }
}

void GameScene::_createCannon() {
    auto pCanon = Cannon::create();
    this->addChild(pCanon, kChildTagCannon);
    pCanon->setPosition(Vec2(_center.x, 30.0f + pCanon->getContentSize().height * 0.5f));
    _pCannon = pCanon;
}

void GameScene::_setupKeyboard() {
    auto listener =
        EventListenerKeyboard::create();


    listener->onKeyPressed =
    [this](EventKeyboard::KeyCode key, Event*)
    {

        if(key == EventKeyboard::KeyCode::KEY_SPACE) {
            _fireBullet();
        }


        if(key == EventKeyboard::KeyCode::KEY_R) {
            _restart();
        }
    };
    
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

void GameScene::_reloadBullet() {
    if (_projectile) {
        _projectile->bullet->removeFromParentAndCleanup(true);
        _projectile.reset();
    }
}

void GameScene::_fireBullet() {
    if (_projectile) {
        return;
    }
    
    auto pSprite = Sprite::create("shot.png");
    this->addChild(pSprite, kChildTagBullet);
    pSprite->setAnchorPoint(Vec2::ANCHOR_MIDDLE_BOTTOM);
    pSprite->setPosition(_pCannon->getBoundingBox().getMidX(), _pCannon->getBoundingBox().getMaxY());
    
    _projectile = std::make_unique<Projectile>();
    _projectile->bullet = pSprite;
    _projectile->velocity = Vec2(0, 1) * GAME::SHOT_SPEED;
}

void GameScene::_createBomb() {
    if(_aliveCount() == 0 || _bomb) {
        return;
    }
    std::vector<Node*> alive;
    for(auto& alien : _aliens) {
        if(alien.alive) {
            alive.push_back(alien.pSprite);
        }
    }
    auto index = RandomHelper::random_int(0, (int)alive.size()-1);
    auto bombPos = alive[index]->getPosition();
    
    auto pSprite = Sprite::create("bomb.png");
    this->addChild(pSprite, kChildTagBomb);
    pSprite->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    pSprite->setPosition(bombPos);
    
    Vec2 direction = _pCannon->getPosition() - bombPos;
    direction.normalize();
    _bomb = std::make_unique<Bomb>();
    _bomb->pSprite = pSprite;
    _bomb->velocity = direction * GAME::BOMB_SPEED;
}

bool GameScene::_isInvadersReachWall() {
    for(auto& alien : _aliens){
        if(!alien.alive) {
            continue;
        }
        auto pos = alien.pSprite->getPosition();

        if(pos.x <= 40) {
            _direction = RIGHT_DIRECTION;
            return true;
        }

        if(pos.x >= 600) {
            _direction = LEFT_DIRECTION;
            return true;
        }
    }

    return false;
}

void GameScene::_updateCannonPosition(float dt) {
    if (_pCannon == nullptr) {
        return;
    }
    
    const Vec2 movement = _pCannon->getMovementDelta(dt);
    Vec2 position = _pCannon->getPosition();
    position.x += movement.x;
    position.x = clampf(position.x, 0.0f, GAME::SCREEN_WIDTH - _pCannon->getContentSize().width);
    
    _pCannon->setPosition(position);
}

void GameScene::_updateProjectile(float dt) {
    if (!_projectile) {
        return;
    }

    auto bullet = _projectile->bullet;

    bullet->setPosition(bullet->getPosition() + _projectile->velocity * dt);
    
    if (bullet->getPositionY() > _winSize.height) {
        _reloadBullet();
    }
}

void GameScene::_updateBomb(float dt) {
    if (!_bomb) {
        return;
    }
    
    auto pSprite = _bomb->pSprite;
    pSprite->setPosition(pSprite->getPosition() + _bomb->velocity * dt);
    
    if (pSprite->getPositionY() < 0) {
        _bomb->pSprite->removeFromParentAndCleanup(true);
        _bomb.reset();
    }
}

void GameScene::_updateAliens(float dt) {
    _stepTimer += dt;
    _bombTimer += dt;
    
    if(_stepTimer >= _stepInterval) {
        _stepTimer = 0;

        if(_isInvadersReachWall()) {
            _dropInvaders();
        } else {
            _stepInvaders();
        }
    }
    
    if(_bombTimer >= GAME::BOMB_INTERVAL) {
        _bombTimer = 0;
        _createBomb();
    }

    _updateStepInterval();
    
    _checkLose();
}

void GameScene::_dropInvaders() {
    for(auto& alien : _aliens) {
        if(!alien.alive) {
            continue;
        }
        
        auto pos =
            alien.pSprite->getPosition();
        pos += _direction * alien.moveDistance;
        pos.y -= alien.dropDistance;
        alien.pSprite->setPosition(pos);
    }
}

void GameScene::_stepInvaders() {
    for(auto& alien : _aliens) {
        if(!alien.alive) {
            continue;
        }
        auto pos = alien.pSprite->getPosition();
        pos += _direction * alien.moveDistance;
        alien.pSprite->setPosition(pos);
    }
}

void GameScene::_updateStepInterval() {
    int count = _aliveCount();
    float t = (40 - count) / 39.0f;
    _stepInterval = 0.6f - t * (0.6f - 0.25f);
}

int GameScene::_aliveCount() {
    int count = 0;
    for (auto& alien : _aliens) {
        if (alien.alive) {
            count++;
        }
    }
    return count;
}

void GameScene::_checkProjectileCollision() {
    if (!_projectile) {
        return;
    }

    const Rect bulletBox = _projectile->bullet->getBoundingBox();
    for (auto& alien : _aliens) {
        if (!alien.alive) {
            continue;
        }
        
        if (alien.pSprite->getBoundingBox().intersectsRect(bulletBox)) {
            alien.pSprite->removeFromParentAndCleanup(true);
            alien.alive = false;
            _score += GAME::SCORE_STEP;
            _updateScore();
            _reloadBullet();
            _checkWin();
        }
    }
}

void GameScene::_checkBombCollision() {
    if (!_bomb) {
        return;
    }
    
    const Vec2 bombPos = _bomb->pSprite->getPosition();
    if (_pCannon->getBoundingBoxWorld().containsPoint(bombPos)) {
        _bomb->pSprite->removeFromParentAndCleanup(true);
        _bomb.reset();
        _lives--;
        _updateLives();
        _checkLose();
    }
}

void GameScene::_updateScore() {
    _pLblScore->setString("Score: " + std::to_string(_score));
}

void GameScene::_updateLives() {
    _pLblLives->setString("Lives: " + std::to_string(_lives));
}

bool GameScene::_isReachedCannonRow() {
    float cannonY = _pCannon->getBoundingBox().getMaxY();
    for (const auto& alien : _aliens) {
        if (!alien.alive) {
            continue;
        }

        const auto bounds = alien.pSprite->getBoundingBox();

        // Compare the bottom edge of the invader with the cannon's row.
        if (bounds.getMinY() <= cannonY) {
            return true;
        }
    }

    return false;
}

void GameScene::_checkWin() {
    if (_aliveCount() == 0) {
        _showResult(true);
    }
}

void GameScene::_checkLose() {
    if (_isReachedCannonRow()) {
        _showResult(false);
        return;
    }
    
    if (_lives == 0) {
        _showResult(false);
        return;
    }
}

void GameScene::_showResult(bool isWin) {
    if (isWin) {
        _gameState = GameState::Win;
    } else {
        _gameState = GameState::GameOver;
    }
    _pBanner->setVisible(true);
    std::string strText = "";
    if (isWin) {
        strText = "YOU WIN\nPress R to restart";
    } else {
        strText = "GAME OVER\nPress R to restart";
    }
    
    _pLblResult->setString(strText);
}

void GameScene::_restart() {
    if (_gameState != GameState::Win && _gameState != GameState::GameOver) {
        return;
    }
    
    _pBanner->setVisible(false);
    
    _score = 0;
    _updateScore();
    
    _lives = GAME::MAX_LIVES;
    _updateLives();
    
    _pCannon->setPosition(Vec2(_center.x, 30.0f + _pCannon->getContentSize().height * 0.5f));
    
    for (auto& alien : _aliens ) {
        if (alien.alive) {
            alien.pSprite->removeFromParentAndCleanup(true);
        }
    }
    
    _aliens.clear();
    _createInvaders();
    
    _stepTimer = 0.0f;
    _bombTimer = 0.0f;
    _stepInterval = GAME::STEP_INTERVAL;
    _direction = RIGHT_DIRECTION;
    
    _gameState = GameState::Playing;
}

#pragma mark - ### Public Methods ###

