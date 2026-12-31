#pragma once
#include <raylib.h>
#include <cmath>
#include <math.h>
#include "sprite.hpp"
#include <unordered_map>
#include "../utility/assets.hpp"
#include "../utility/utils.hpp"
#include "../global/data_maps.hpp"
#include "../global/vars.hpp"

class Tile : public Sprite {

    public:

        Tile(Vector2 position, int id);

        void update();
        void draw();
        void move(const Vector2 newVelocity);

        Rectangle getHitBox() const { return hitBox; };

        int getID() const { return id; };

    private:

        void updateHitBox();

        int id;
        Rectangle hitBox;
        Rectangle hitBoxOffsets;
};