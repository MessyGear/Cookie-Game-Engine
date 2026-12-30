#include "tile_editor.hpp"

TileEditor::TileEditor(std::vector<Tile> &tiles):
    tiles(tiles)
{

}

TileEditor::~TileEditor() {

}

void TileEditor::update(const Vector2 worldPos) {

    if(IsKeyPressed(KEY_T))
        enable = !enable;

    if(!enable)
        return;

    if((!Utils::isSameXorY(GetMouseDelta(), {0, 0})) || !Utils::isSameXorY(worldPos, tempWorldVec)) {

        tempWorldVec = worldPos;

        for(float x = 0; x < tileSize.x * WORLD_SIZE; x += tileSize.x) {
            for(float y = 0; y < tileSize.y * WORLD_SIZE; y += tileSize.y) {

                if(CheckCollisionPointRec(
                    GetMousePosition(), 
                    {x + worldPos.x, y + worldPos.y, tileSize.x, tileSize.y}
                )) {
                    tilePlacerRect = {x + worldPos.x, y + worldPos.y, tileSize.x, tileSize.y};
                    break;
                }
            }
        }
    }

    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {

        for(auto &tile : tiles) {

            if(
                CheckCollisionPointRec(GetMousePosition(), tile.getObject()) 
                && Global::selectedTileID == tile.getID()
            )
                return;
        }

        tiles.push_back(Tile({tilePlacerRect.x, tilePlacerRect.y}, Global::selectedTileID));
    } else if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {

        for(auto it = tiles.begin(); it < tiles.end(); it++) {

            if(CheckCollisionPointRec(GetMousePosition(), it->getObject())) {
                it = tiles.erase(it);
                return;
            }
        }
    } else if(IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE) || IsKeyPressed(KEY_P)) {

        // For those who use a laptop.

        for(auto &tile : tiles) {

            if(CheckCollisionPointRec(GetMousePosition(), tile.getObject())) {

                Global::selectedTileID = tile.getID();
                return;
            }
        }
    }

    // middle of writing code and got a power cut :(
}

void TileEditor::draw() {

    if(!enable)
        return;

    Utils::debugRect(tilePlacerRect);

    DrawTexturePro(
        Textures::texture[Global::tileMap[Global::selectedTileID].imageIndex].texture,
        Global::tileMap[Global::selectedTileID].srcRect,
        {
            tilePlacerRect.x,
            tilePlacerRect.y,
            Global::tileMap[Global::selectedTileID].srcRect.width,
            Global::tileMap[Global::selectedTileID].srcRect.height
        },
        {0.0f, 0.0f}, 0.0f,
        WHITE
    );
}
