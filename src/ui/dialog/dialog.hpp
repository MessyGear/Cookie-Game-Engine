#include <iostream>
#include <raylib.h>
#include "../ui.hpp"
#include "../../global/global_all.hpp"
#include <nlohmann/json.hpp>

using Json = nlohmann::json;

namespace UI {

    class Dialog {

        public:

            Dialog();
            ~Dialog();

            void update();
            void draw();

            Json &giveDailogData_r() { return dialogData; };

            void setCurrentDialog(const DialogName newDialog);

        private:

            void initDialogNameMap();
            void moveToNextSpeech();

            void checkIfSpeechIsOver();
            void doSpeechAnimation();

            bool finishedDialog;

            std::map<DialogName, std::string> dialogNameMap;
            std::vector<std::string> words;

            DialogName currentDialog;
            int currentSpeechIndex;

            std::string currentWholeSpeech;
            std::string currentCharName;
            std::string currentSentence;

            Json dialogData;
            int wordIt;
            float timeStamp = GetTime();


    };
}