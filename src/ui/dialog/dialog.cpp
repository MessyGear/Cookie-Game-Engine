#include "dialog.hpp"

UI::Dialog::Dialog() {

    initDialogNameMap();
    
}

UI::Dialog::~Dialog() {


}

void UI::Dialog::update() {

    if(finishedDialog)
        return;

    doSpeechAnimation();
    checkIfSpeechIsOver();
}

void UI::Dialog::draw() {

    if(finishedDialog)
        return;

    UI::drawBases(
        Utils::uiCoordsStaticForXOnlyMid(DIALOG_UI_OFFSET_BASE),
        {14, 3}
    );

    // draw name

    DrawTextEx(
        Global::font, (currentCharName.c_str()), 
        Utils::uiCoordsStaticForXOnlyMid(DIALOG_UI_OFFSET_NAME),
        FONT_SIZE, FONT_SPACING, WHITE 
    );

    // draw main text
    DrawTextEx(
        Global::font, currentSentence.c_str(), 
        Utils::uiCoordsStaticForXOnlyMid(
            {
                (float) DIALOG_UI_OFFSET_NAME.x - (currentCharName.size() * DIALOG_UI_OFFSET_MAIN_TEXT.x),
                DIALOG_UI_OFFSET_MAIN_TEXT.y
            }
        ),
        FONT_SIZE, FONT_SPACING, WHITE 
    );

    // draw Press Enter.

    if(dialogData["speeches"][dialogNameMap[currentDialog]]["main"][currentSpeechIndex]["waitTime"] != 0)
        return;

    DrawTextEx(
        Global::font, "Press Enter",
        Utils::uiCoordsStaticForXOnlyMid(DIALOG_UI_OFFSET_PRESS_ENTER_TEXT),
        FONT_SIZE, FONT_SPACING, WHITE
    );
}

void UI::Dialog::setCurrentDialog(const DialogName newDialog) {

    finishedDialog = false;

    currentDialog = newDialog;
    currentSpeechIndex = 0;
    wordIt = 0;

    currentWholeSpeech = 
        dialogData["speeches"][dialogNameMap[currentDialog]]
        ["main"][currentSpeechIndex]["eng"];

    currentCharName = 
        static_cast<std::string>(dialogData["speeches"][dialogNameMap[currentDialog]]
        ["main"][currentSpeechIndex]["charName"]) + ':';

    words.clear();
    words = Utils::strSplit(currentWholeSpeech);

    currentSentence.clear();
}

void UI::Dialog::initDialogNameMap() {

    dialogNameMap[DialogName::DEBUG_TESTER] = "debugTester";
}

void UI::Dialog::moveToNextSpeech() {

    if(
        currentSpeechIndex 
        >= static_cast<int>(dialogData["speeches"][dialogNameMap[currentDialog]]["numOfDailogs"]) - 1
    ) {

        finishedDialog = true;
        return;
    }

    currentSpeechIndex++;
    wordIt = 0;

    currentWholeSpeech = 
        dialogData["speeches"][dialogNameMap[currentDialog]]
        ["main"][currentSpeechIndex]["eng"];

    currentCharName = 
        static_cast<std::string>(dialogData["speeches"][dialogNameMap[currentDialog]]
        ["main"][currentSpeechIndex]["charName"]) + ':';

    words.clear();
    words = Utils::strSplit(currentWholeSpeech);

    currentSentence.clear();
}

void UI::Dialog::checkIfSpeechIsOver() {

    if(wordIt >= words.size()) {

        if(
            dialogData["speeches"][dialogNameMap[currentDialog]]["main"][currentSpeechIndex]["waitTime"] == 0
        ) {

            if(getInput().nextDialog)
                moveToNextSpeech();
        } else {

            if(
                GetTime() - timeStamp 
                > dialogData["speeches"][dialogNameMap[currentDialog]]["main"][currentSpeechIndex]["waitTime"]
            ) {

                moveToNextSpeech();
                timeStamp = GetTime();
            }
        }
    }
}

void UI::Dialog::doSpeechAnimation() {

    if(GetTime() - timeStamp > 0.2 && wordIt < words.size()) {

        // skip space, so no indent

        if(words[wordIt].find('\n') != std::string::npos)
            currentSentence += words[wordIt];
        else
            currentSentence += (words[wordIt] + ' ');
        wordIt++;

        timeStamp = GetTime();
    }
}
