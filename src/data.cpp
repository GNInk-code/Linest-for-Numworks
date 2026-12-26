#include "data.h"
#include "palette.h"
#include "eadkpp.h"
#include "misc.h"
#include "ui.h"

bool data::warning(const char *message_l1, const char *message_l2, bool cancel_confirm) {
    bool confirm = false; // For cursor on ui

    //box
    EADK::Display::pushRectUniform(EADK::Rect(20, 43, EADK::Screen::Width-20*2, 145), Black);
    
    //text
    Misc::drawXCenteredString("Warning", EADK::Screen::Width/2, 46, false, White, Black);

    Misc::drawXCenteredString(message_l1, EADK::Screen::Width/2, 93, false, White, Black);
    Misc::drawXCenteredString(message_l2, EADK::Screen::Width/2, 113, false, White, Black);

    bool news = true;
    while (true){
        EADK::Keyboard::State keyboardState = EADK::Keyboard::scan();
        
        if (keyboardState.keyDown(EADK::Keyboard::Key::OK) || keyboardState.keyDown(EADK::Keyboard::Key::EXE)) {
            EADK::Display::pushRectUniform(EADK::Rect(0, 41, EADK::Screen::Width, 199), Light_grey);
            return confirm;
        }
        if (keyboardState.keyDown(EADK::Keyboard::Key::Back)) {
            return false;
        }

        if (keyboardState.keyDown(EADK::Keyboard::Key::Left) && confirm) {
            confirm = false;
            news = true;
        }
        if (keyboardState.keyDown(EADK::Keyboard::Key::Right) && !confirm) {
            confirm = true;
            news = true;
        }

        if (cancel_confirm || news){
            //buttons
            EADK::Display::pushRectUniform(EADK::Rect(20+5, 163, 280/2-7.5, 20), confirm ? White : Yellow);
            Misc::drawXCenteredString("Cancel", EADK::Screen::Width/2 - 130/2, 165, false, Black, confirm ? White : Yellow);

            EADK::Display::pushRectUniform(EADK::Rect(EADK::Screen::Width/2 + 2.5, 163, 280/2-7.5, 20), confirm ? Yellow : White);
            Misc::drawXCenteredString("Confirm", EADK::Screen::Width/2 + 130/2, 165, false, Black, confirm ? Yellow : White);

            news = false;

            EADK::Timing::msleep(UI::timing_delay);
        }
    }
}

