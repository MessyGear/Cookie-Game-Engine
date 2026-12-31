#include <iostream>
#include <raylib.h>
#include "../ui.hpp"
#include "../../global/global_all.hpp"

namespace UI {

    class Dialog {

        public:

            Dialog();
            ~Dialog();

            void update();
            void draw();

        private:

            std::string sample = "How Dare you betray your master!!!";
            std::string name = "Hello World:";
            std::string currentSentence;

            int wordIt = 0;
            float timeStamp = GetTime();

    };
}