#pragma once
#include <raylib.h>
#include "../utility/util_structs.hpp"

namespace Global {

    // int is tile id

    inline std::unordered_map<int, Utils::TileData> tileMap;
}