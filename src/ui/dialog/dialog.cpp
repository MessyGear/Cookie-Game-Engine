#include "dialog.hpp"

UI::Dialog::Dialog() {

}

UI::Dialog::~Dialog() {

}

void UI::Dialog::update() {

}

void UI::Dialog::draw() {

    std::vector<std::string> words = Utils::strSplit(sample);

    if(GetTime() - timeStamp > 0.2 && wordIt < words.size()) {

        currentSentence += (words[wordIt] + ' ');
        wordIt++;

        timeStamp = GetTime();
    }

    UI::drawBases(
        Utils::uiCoordsStaticForXOnlyMid(DIALOG_UI_OFFSET_BASE),
        {14, 3}
    );

    // draw name

    DrawTextEx(
        Global::font, (name.c_str()), 
        Utils::uiCoordsStaticForXOnlyMid(DIALOG_UI_OFFSET_NAME),
        FONT_SIZE, FONT_SPACING, WHITE 
    );

    // draw main text
    DrawTextEx(
        Global::font, currentSentence.c_str(), 
        Utils::uiCoordsStaticForXOnlyMid(DIALOG_UI_OFFSET_MAIN_TEXT),
        FONT_SIZE, FONT_SPACING, WHITE 
    );
}
