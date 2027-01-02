#include "palette.h"
#include "eadkpp.h"
#include "ui.h"

namespace UI::View {
    int cursor_menu = 0;
    int cursor_element = 1;
    int cursor_pos = 1;

    int table_shift = 0;
}
namespace UI::Data {
    double data_points[MAX_ROWS][2];
    int number_of_data_p;
    bool y_intercept = true;

    void set_data(const double data_points_new[MAX_ROWS][2], int number_of_data_points) {
        for (int row=0; row<number_of_data_points; row++){
            for (int element=0; element<2; element++){
                data_points[row][element] = data_points_new[row][element];
            }
        }
        number_of_data_p = number_of_data_points;
    }
    void delete_data() {
        number_of_data_p = 0;
    }
    void delete_dataPoint(int index){
        // In case of 
        while (index < 0) index += MAX_ROWS;
        index %= MAX_ROWS;

        if (index < number_of_data_p) {
            for (int i=index; i < number_of_data_p -1; i++){
                data_points[i][0] = data_points[i+1][0];
                data_points[i][0] = data_points[i+1][0];
            }
        }
        number_of_data_p --;
    }
}

void UI::top_banner() {
    EADK::Display::pushRectUniform(EADK::Rect(0, 0, EADK::Screen::Width, 18), Yellow);
    EADK::Display::drawString("LINEST", EADK::Point(EADK::Screen::Width/2 - 3 * EADK::Display::SmallFont_px, 3), false, White, Yellow);
    EADK::Display::drawString("rad", EADK::Point(5, 3), false, White, Yellow);
}

void UI::menu() {
    // Color indices: 0-> dark_gray (menu not open), 1-> white (menu open), 2-> selected_cell (if selected)
    EADK::Color fill[3] = {Dark_grey, White, Selected_cell};
    EADK::Color text[3] = {White, Dark_grey, Dark_grey};

    int color_index_DATA = (UI::View::cursor_element == 0 && UI::View::cursor_pos == 0 && UI::View::cursor_menu == 0) ? 2 : (UI::View::cursor_menu == 0  ? 1 : 0);
    int color_index_GRAPH = (UI::View::cursor_element == 0 && UI::View::cursor_pos == 0 && UI::View::cursor_menu == 1) ? 2 : (UI::View::cursor_menu == 1  ? 1 : 0);
    int color_index_LINEST = (UI::View::cursor_element == 0 && UI::View::cursor_pos == 0 && UI::View::cursor_menu == 2) ? 2 : (UI::View::cursor_menu == 2  ? 1 : 0);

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
        EADK::Display::drawString("Linest app for Epsilon, GNInk-code", EADK::Point(15, 50), false, White, Black);
    }
    if (keyboardState.keyDown(EADK::Keyboard::Key::Left)){
        if (UI::View::cursor_menu > 0){
            UI::View::cursor_menu --;
            news = true;
        }
    }
    if (keyboardState.keyDown(EADK::Keyboard::Key::Right)){
        if (UI::View::cursor_menu < 2){
            UI::View::cursor_menu ++;
            news = true;
        }
    }
    if (keyboardState.keyDown(EADK::Keyboard::Key::Down)){
        UI::View::cursor_element = 1;
        UI::View::cursor_pos = 0;
        news = true;
    }
    
    if (news){
        UI::menu();
        EADK::Timing::msleep(UI::timing_delay);
    }
        
}
