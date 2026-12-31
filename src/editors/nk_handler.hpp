#pragma once
#include "../global/vars.hpp"
#include "../global/data_maps.hpp"
#include "../global/enums.hpp"
#include "raylib-nuklear.h"
#include "../utility/assets.hpp"
#include "../utility/utils.hpp"

// thirdparty lib

class NKHandler {

    public:

        ~NKHandler();

        void draw();
        void update();
    private:

        nk_context *nk = InitNuklear(FONT_SIZE_FOR_NUK);

        void updateElements();
};