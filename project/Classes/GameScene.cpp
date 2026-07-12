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
    
    _updateCannonPosition(delta);
    _updateAliens(delta);
    _updateProjectile(delta);
}

void GameScene::onEnter() {
	Scene::onEnter();
    _setupKeyboard();
    scheduleUpdate();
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
}

void GameScene::_createInvaders() {
    const float startX = 50;
    const float startY = 620;

    const float gapX = 60;
    const float gapY = 50;

    for(int row = 0; row < 5; row++) {
        for(int col = 0; col < 8; col++) {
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
//            restart();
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
    return 0;
}

void GameScene::_checkProjectileCollision() {
    
}

void GameScene::_updateScore() {
    _score += GAME::SCORE_STEP;
    _pLblScore->setString("Score: " + std::to_string(_score));
}

#pragma mark - ### Public Methods ###

