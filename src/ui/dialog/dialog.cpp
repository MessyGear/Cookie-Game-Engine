#include "dialog.hpp"

UI::Dialog::Dialog() {

    initDialogNameMap();
    
}

UI::Dialog::~Dialog() {


}

void UI::Dialog::update() {

    if(GetTime() - timeStamp > 0.2 && wordIt < words.size()) {

        currentSentence += (words[wordIt] + ' ');
        wordIt++;

        timeStamp = GetTime();
    }

    if(wordIt >= words.size()) {

        moveToNextSpeech();
    }
}

void UI::Dialog::draw() {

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
        dialogData["speeches"][dialogNameMap[currentDialog]]
        ["main"][currentSpeechIndex]["charName"];

    words.clear();
    words = Utils::strSplit(currentWholeSpeech);

    currentSentence.clear();
}

void UI::Dialog::initDialogNameMap() {

    dialogNameMap[DialogName::DEBUG_TESTER] = "debugTester";
}

void UI::Dialog::moveToNextSpeech() {

    if(currentSpeechIndex >= static_cast<int>(dialogData["speeches"][dialogNameMap[currentDialog]]["numOfDailogs"]) - 1)
        finishedDialog = true;

    currentSpeechIndex++;
    wordIt = 0;

    currentWholeSpeech = 
        dialogData["speeches"][dialogNameMap[currentDialog]]
        ["main"][currentSpeechIndex]["eng"];

    currentCharName = 
        dialogData["speeches"][dialogNameMap[currentDialog]]
        ["main"][currentSpeechIndex]["charName"];

    words.clear();
    words = Utils::strSplit(currentWholeSpeech);

    currentSentence.clear();
}
