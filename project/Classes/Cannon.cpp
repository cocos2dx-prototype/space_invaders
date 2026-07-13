//
//  Cannon.cpp
//  SpaceInvaders
//
//  Created by hoangbui-fe on 12/7/26.
//
//

#include "Cannon.hpp"
#include "StyleGuide.h"

USING_NS_CC;

Cannon::Cannon() {

}

Cannon::~Cannon() {

}

bool Cannon::init() {
    if (!Node::init()) {
        return false;
    }

    this->_initObjects();
    
    return true;
}

void Cannon::onEnter() {
    Node::onEnter();
    enableKeyBoardListener();
}

void Cannon::onExit() {
    _eventDispatcher->removeEventListener(_keyboardListener);
    Node::onExit();
}

void Cannon::enableKeyBoardListener() {
    auto listener = EventListenerKeyboard::create();
    listener->onKeyPressed = CC_CALLBACK_2(Cannon::onKeyPressed, this);
    listener->onKeyReleased = CC_CALLBACK_2(Cannon::onKeyReleased, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
    _keyboardListener = listener;
}

#pragma mark - ### Private Methods ###

void Cannon::_initObjects() {
    auto pSprite = Sprite::create("cannon.png");
    this->addChild(pSprite, kChildTagSprite);
    pSprite->setPosition(Vec2(pSprite->getBoundingBox().size.width * 0.5f, pSprite->getBoundingBox().size.height * 0.5f));
    _pSprite = pSprite;
    
    this->setContentSize(pSprite->getBoundingBox().size);
}

void Cannon::onKeyPressed(EventKeyboard::KeyCode keyCode,
                             Event* event) {
    _pressedKeys.insert(keyCode);
}

void Cannon::onKeyReleased(EventKeyboard::KeyCode keyCode,
                              Event* event) {
    _pressedKeys.erase(keyCode);
}
#pragma mark - ### Public Methods ###
Vec2 Cannon::getMovementDelta(float delta) {
    Vec2 dir;
    if (_pressedKeys.count(EventKeyboard::KeyCode::KEY_LEFT_ARROW)) {
        dir.x -= 1.f;
    }

    if (_pressedKeys.count(EventKeyboard::KeyCode::KEY_RIGHT_ARROW)) {
        dir.x += 1.f;
    }
    
    if (!dir.isZero()) {
        dir.normalize();
    }

    Vec2 pos = dir * CANNON::MOVEMENTSPEED * delta;
    return pos;
}

Rect Cannon::getBoundingBoxWorld() {
    Size size = _pSprite->getBoundingBox().size;
    Vec2 origin = this->getPosition();
    
    Rect rect(origin.x,
                origin.y,
                size.width,
                size.height);
    return rect;
}


