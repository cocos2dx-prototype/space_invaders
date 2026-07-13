//
//  Cannon.hpp
//  SpaceInvaders
//
//  Created by hoangbui-fe on 12/7/26.
//
//

#ifndef Cannon_hpp
#define Cannon_hpp

#include "cocos2d.h"
#include <unordered_set>

class Cannon : public cocos2d::Node {
public:
    Cannon();
    ~Cannon();

public:
    enum ChildTag {
        None = 0,
        kChildTagSprite,
    };

public:
    CREATE_FUNC(Cannon);

private:
    virtual bool init();
    virtual void onEnter();
    virtual void onExit();
    
    void enableKeyBoardListener();
    void onKeyPressed(cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event* event);
    void onKeyReleased(cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event* event);

#pragma mark - ### Class Attributes ###
private:
    cocos2d::Sprite* _pSprite = nullptr;
    cocos2d::EventListenerKeyboard* _keyboardListener = nullptr;
    std::unordered_set<cocos2d::EventKeyboard::KeyCode> _pressedKeys;
    
public:

#pragma mark - ### Class Methods ###
private:
    void _initObjects();

public:
    cocos2d::Vec2 getMovementDelta(float delta);
    cocos2d::Rect getBoundingBoxWorld();
};

#endif /* Cannon_hpp */
