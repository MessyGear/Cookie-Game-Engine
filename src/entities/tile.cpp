#include "tile.hpp"

Tile::Tile(Vector2 position, TileType type): 
    Sprite({
        position.x, position.y, 
        (float) Textures::texture[ImageIndex::TILE].GetFrameSize().x, 
        (float) Textures::texture[ImageIndex::TILE].GetFrameSize().y
    }, ImageIndex::TILE)
{

    this->type = type;

    srcRect.x = Global::tileMap[type].srcPos.x;
    srcRect.y = Global::tileMap[type].srcPos.y;
    srcRect.width = Global::tileMap[type].srcPos.width;
    srcRect.height = Global::tileMap[type].srcPos.height;
}

void Tile::update() {

    updateHitBox();
}

void Tile::move(const Vector2 newVelocity) {

    velocity = newVelocity;

    object.x += velocity.x * GetFrameTime();
    object.y += velocity.y * GetFrameTime();

    velocity = {0, 0};

    // Debug stuff

    srcRect.x = Global::tileMap[type].srcPos.x;
    srcRect.y = Global::tileMap[type].srcPos.y;
    srcRect.width = Global::tileMap[type].srcPos.width;
    srcRect.height = Global::tileMap[type].srcPos.height;
}

void Tile::draw() {

    DrawTextureRec(
        Textures::texture[ImageIndex::TILE].texture,
        srcRect, {std::floorf(object.x), std::floorf(object.y)},
        WHITE
    );

    Utils::debugRect(hitBox);
}

void Tile::updateHitBox() {

    hitBox = {
        object.x,
        object.y,
        object.width,
        object.height,
    };
}
