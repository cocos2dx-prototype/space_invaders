//
//  StyleGuide.h
//  SpaceInvaders-desktop
//
//  Created by hoangbui-fe on 12/7/26.
//

#ifndef StyleGuide_h
#define StyleGuide_h

#include "cocos2d.h"

namespace ASSETS {
    const cocos2d::Color3B BACKGROUND_COLOR(12, 16, 24);  //#0c1018
    const cocos2d::Color3B TITLE_COLOR(255, 194, 74);     //#ffc24a
    const std::string INVADER_BOTTOM = "invader_bottom.png";
    const std::string INVADER_MID = "invader_mid.png";
    const std::string INVADER_TOP = "invader_top.png";
}

namespace CANNON {
    const float MOVEMENTSPEED = 250.0f;
}

namespace GAME {
    const float SCREEN_WIDTH = 640.0f;
    const float SCREEN_HEIGHT = 760.0f;
    const float SHOT_SPEED = 400.0f;
    const int SCORE_STEP = 10;
    const int INFORMATION_ROW = 5;
    const int INFORMATION_COL = 8;
    const int INFORMATION_GAP_X = 60.0f;
    const int INFORMATION_GAP_Y = 50.0f;

    const std::map<int, std::string> MAP_ALIEN_BY_ROW = {
        {0, ASSETS::INVADER_TOP},
        {1, ASSETS::INVADER_MID},
        {2, ASSETS::INVADER_MID},
        {3, ASSETS::INVADER_BOTTOM},
        {4, ASSETS::INVADER_BOTTOM},
    };

    const float BOMB_INTERVAL = 1.0f;
    const int MAX_LIVES = 3;
    const float BOMB_SPEED = 220.0f;
    const float STEP_INTERVAL = 0.6f;
}

#endif /* StyleGuide_h */
