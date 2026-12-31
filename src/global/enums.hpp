#pragma once

enum class FPSTYPE {

   THIRTY_FPS = 0, // Can't write nums in enum!
   SIXTY_FPS,
   HUNDRED_AND_TWENTY_FPS,
   MAXFPS
};

enum class DialogName {

    DEBUG_TESTER = 0
};

enum class Dir {

    LEFT = 0,
    RIGHT
};

enum class PlayerAnimState {

    IDLE = 0,
    WALK
};

enum class GraphicElementsType {

    SHADOW_BOXES,
    LIGHT_SOURCES
};

// I can't be bothered writing every single stone variant!

// enum class TileType {

//     STONE_TOP_CORNER_LEFT_BLOCK = 0,
//     STONE_TOP_MIDDLE_BLOCK,
//     STONE_TOP_CORNER_RIGHT_BLOCK,

//     STONE_MIDDLE_LEFT_BLOCK,
//     STONE_MIDDLE_BLOCK,
//     STONE_MIDDLE_RIGHT_BLOCK,

//     STONE_BOTTOM_LEFT_BLOCK,
//     STONE_BOTTOM_MIDDLE_BLOCK,
//     STONE_BOTTOM_RIGHT_BLOCK,

//     // Longerer Blocks

//     STONE_MID_LARGE_TOP_CORNER_LEFT_BLOCK = 0,
//     STONE_TOP_MIDDLE_BLOCK,
//     STONE_TOP_CORNER_RIGHT_BLOCK,

//     STONE_MIDDLE_LEFT_BLOCK,
//     STONE_MIDDLE_BLOCK,
//     STONE_MIDDLE_RIGHT_BLOCK,

//     STONE_BOTTOM_LEFT_BLOCK,
//     STONE_BOTTOM_MIDDLE_BLOCK,
//     STONE_BOTTOM_RIGHT_BLOCK,
// };

enum class ParticleType {

    NORMAL = 0,
    PIECE_OF_LOAF
};