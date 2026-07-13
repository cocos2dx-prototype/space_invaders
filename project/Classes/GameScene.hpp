//
//  GameScene.hpp
//  SpaceInvaders
//
//  Created by hoangbui-fe on 12/7/26.
//
//

#ifndef GameScene_hpp
#define GameScene_hpp

#include "cocos2d.h"
#include "Cannon.hpp"

enum class GameState : uint8_t
{
    None,
    Playing,
    Win,
    GameOver
};

struct Projectile {
    cocos2d::Sprite* bullet = nullptr;
    cocos2d::Vec2 velocity;
};

struct Bomb {
    cocos2d::Sprite* pSprite = nullptr;
    cocos2d::Vec2 velocity;
};

struct Alien {
    cocos2d::Sprite* pSprite = nullptr;
    float moveDistance = 20.0f;
    float dropDistance = 24.0f;
    bool alive = true;
};

class GameScene : public cocos2d::Scene {
public:
	GameScene();
	~GameScene();

public:
	enum ChildTag {
        None = 0,
        kChildTagBackground,
        kChildTagHUD,
        
        kChildTagCannon,
        kChildTagBullet,
        kChildTagAlien,
        kChildTagBomb,
        
        kChildTagResultBanner,
        kChildTagResultText,
	};

public:
	static cocos2d::Scene* createGameScene();

private:
	virtual bool init();
	virtual void update(float delta);
	virtual void onEnter();
	virtual void onExit();

#pragma mark - ### Class Attributes ###
private:
	cocos2d::Size _winSize;
	cocos2d::Vec2 _center;
	cocos2d::Rect _safeArea;
	float _scaleRatio;
    
    GameState _gameState = GameState::None;
    
    Cannon* _pCannon = nullptr;
    std::unique_ptr<Projectile> _projectile;
    std::unique_ptr<Bomb> _bomb;
    
    std::vector<Alien> _aliens;
    float _stepTimer = 0.0f;
    float _bombTimer = 0.0f;
    float _stepInterval = 0.6f;
    cocos2d::Vec2 _direction = cocos2d::Vec2::ZERO;
    cocos2d::Vec2 LEFT_DIRECTION = cocos2d::Vec2(-1.0f, 0.0f);
    cocos2d::Vec2 RIGHT_DIRECTION = cocos2d::Vec2(1.0f, 0.0f);
    
    int _score = 0;
    cocos2d::Label* _pLblScore = nullptr;
    
    int _lives = 0;
    cocos2d::Label* _pLblLives = nullptr;
    
    cocos2d::LayerColor* _pBanner = nullptr;
    cocos2d::Label* _pLblResult = nullptr;

public:

#pragma mark - ### Class Methods ###
private:
	void initValues();
	void initObjects();
    
    void _createBG();
    void _createHUD();
    void _createInvaders();
    void _createCannon();
    void _setupKeyboard();
    
    void _reloadBullet();
    void _fireBullet();
    void _createBomb();
    bool _isInvadersReachWall();
    void _dropInvaders();
    void _stepInvaders();
    void _updateStepInterval();
    int  _aliveCount();
    
    void _updateCannonPosition(float dt);
    void _updateProjectile(float dt);
    void _updateBomb(float dt); 
    void _updateAliens(float dt);
    void _checkProjectileCollision();
    void _checkBombCollision();
    void _updateScore();
    void _updateLives();
    
    bool _isReachedCannonRow();
    void _checkWin();
    void _checkLose();
    void _showResult(bool isWin);
    void _restart();

};

#endif /* GameScene_hpp */
