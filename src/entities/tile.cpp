#include "tile.hpp"

Tile::Tile(Vector2 position, int id): 
    Sprite({
        position.x, position.y, 
        Global::tileMap[id].srcRect.width, 
        Global::tileMap[id].srcRect.height
    }, Global::tileMap[id].imageIndex)
{

    this->id = id;

    srcRect = Global::tileMap[id].srcRect;
    hitBoxOffsets = Global::tileMap[id].hitBoxOffsets;
}

void Tile::update() {

    updateHitBox();
}

void Tile::move(const Vector2 newVelocity) {

    velocity = newVelocity;

    object.x += velocity.x * GetFrameTime();
    object.y += velocity.y * GetFrameTime();

    velocity = {0, 0};

    // Debug stuff (like literally)

#ifdef DEBUG_ENABLED

    srcRect.x = Global::tileMap[id].srcRect.x;
    srcRect.y = Global::tileMap[id].srcRect.y;
    srcRect.width = Global::tileMap[id].srcRect.width;
    srcRect.height = Global::tileMap[id].srcRect.height;

    object.width = Global::tileMap[id].srcRect.width; 
    object.height = Global::tileMap[id].srcRect.height;

    hitBoxOffsets = Global::tileMap[id].hitBoxOffsets;
#endif
}

void Tile::draw() {

    // Don't mind the gap, I got a gap in my mind, hahhhah I'm so funny.

    DrawTextureRec(
        Textures::texture[ImageIndex::TILE].texture,
        srcRect, {std::floorf(object.x), std::floorf(object.y)},
        WHITE
    );

    if(!Global::isDebugRectEnabled)
        return;

    Utils::debugRect(hitBox);
}

void Tile::updateHitBox() {

    hitBox = {
        object.x - hitBoxOffsets.x,
        object.y - hitBoxOffsets.y,
        object.width - hitBoxOffsets.width,
        object.height - hitBoxOffsets.height,
    };
}
