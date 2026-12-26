#include "palette.h"
#include "eadkpp.h"
#include "ui.h"

void UI::top_banner() const {
    EADK::Display::pushRectUniform(EADK::Rect(0, 0, EADK::Screen::Width, 18), Yellow);
    EADK::Display::drawString("LINEST", EADK::Point(EADK::Screen::Width/2 - 3 * EADK::Display::SmallFont_px, 3), false, White, Yellow);
    EADK::Display::drawString("rad", EADK::Point(5, 3), false, White, Yellow);
}

void UI::menu() {
    // Color indices: 0-> dark_gray (menu not open), 1-> white (menu open), 2-> selected_cell (if selected)
    EADK::Color fill[3] = {Dark_grey, White, Selected_cell};
    EADK::Color text[3] = {White, Dark_grey, Dark_grey};

    int color_index_DATA = (this->cursor_element == 0 && this->cursor_pos == 0 && this->cursor_menu == 0) ? 2 : (this->cursor_menu == 0  ? 1 : 0);
    int color_index_GRAPH = (this->cursor_element == 0 && this->cursor_pos == 0 && this->cursor_menu == 1) ? 2 : (this->cursor_menu == 1  ? 1 : 0);
    int color_index_LINEST = (this->cursor_element == 0 && this->cursor_pos == 0 && this->cursor_menu == 2) ? 2 : (this->cursor_menu == 2  ? 1 : 0);

    //Data
    EADK::Display::pushRectUniform(EADK::Rect(0, 18, EADK::Screen::Width/3, 23), fill[color_index_DATA]);
    EADK::Display::drawString("Data", EADK::Point(EADK::Screen::Width/6 - 2*EADK::Display::SmallFont_px, 23), false, text[color_index_DATA], fill[color_index_DATA]);
    
    //Graph
    EADK::Display::pushRectUniform(EADK::Rect(EADK::Screen::Width/3, 18, EADK::Screen::Width/3, 23), fill[color_index_GRAPH]);
    EADK::Display::drawString("Graph", EADK::Point(EADK::Screen::Width/2 - 2.5*EADK::Display::SmallFont_px, 23), false, text[color_index_GRAPH], fill[color_index_GRAPH]);

    //Linest
    EADK::Display::pushRectUniform(EADK::Rect(2*EADK::Screen::Width/3-1, 18, EADK::Screen::Width/3+3, 23), fill[color_index_LINEST]); //-1 and +3 for little screen corrections, I do not know why however
    EADK::Display::drawString("Linest", EADK::Point(5*EADK::Screen::Width/6 - 3*EADK::Display::SmallFont_px, 23), false, text[color_index_LINEST], fill[color_index_LINEST]);
}


void UI::menu_keys(EADK::Keyboard::State keyboardState) {
    bool news = false;

    // EADK::Keyboard::State keyboardState = EADK::Keyboard::scan();
    if (keyboardState.keyDown(EADK::Keyboard::Key::Ln)) {
        if (EADK::Screen::Width == 320){

            EADK::Display::drawString("320", EADK::Point(15, 50), false, White, Black);
        }
    }
    if (keyboardState.keyDown(EADK::Keyboard::Key::Left)){
        if (this->cursor_menu > 0){
            this->cursor_menu --;
            news = true;
        }
    }
    if (keyboardState.keyDown(EADK::Keyboard::Key::Right)){
        if (this->cursor_menu < 2){
            this->cursor_menu ++;
            news = true;
        }
    }
    if (keyboardState.keyDown(EADK::Keyboard::Key::Down)){
        this->cursor_element = 1;
        this->cursor_pos = 0;
        news = true;
    }
    if (news){
        this->menu();
        EADK::Timing::msleep(this->timing_delay);
    }
        
}
