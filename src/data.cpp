#include "data.h"
#include "palette.h"
#include "eadkpp.h"
#include "misc.h"
#include "ui.h"
#include <cstdio>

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
            Misc::resetLightGreyScreen();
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

void data::draw_editor() {

    // Misc::resetLightGreyScreen();
    if (UI::View::table_shift > 0){
        Misc::resetLightGreyScreen();
    }

    EADK::Color fill[2] = {White, Selected_cell};
    EADK::Color fillr[2] = {Light_blue, White};

    // Cells
    //  Header
    EADK::Display::pushRectUniform(EADK::Rect(EADK::Screen::Width/2 - cell_width, 51, cell_width*2, 2), Red);
    EADK::Display::pushRectUniform(EADK::Rect(EADK::Screen::Width/2 - cell_width, 53, cell_width, cell_height), fill[UI::View::cursor_element == 1 && UI::View::cursor_pos == 0]);
    EADK::Display::pushRectUniform(EADK::Rect(EADK::Screen::Width/2, 53, cell_width, cell_height), fill[UI::View::cursor_element == 2 && UI::View::cursor_pos == 0]);
    
    Misc::drawXCenteredString("X", EADK::Screen::Width/2-cell_width/2, 55, false, Red, fill[UI::View::cursor_element == 1 && UI::View::cursor_pos == 0]);
    Misc::drawXCenteredString("Y", EADK::Screen::Width/2+cell_width/2, 55, false, Red, fill[UI::View::cursor_element == 2 && UI::View::cursor_pos == 0]);

    int maximum_bound = UI::Data::number_of_data_p - UI::View::table_shift;
    
    // Data
    for (int index = 0; index<UI::Data::number_of_data_p - UI::View::table_shift; index++){

        if (73 + cell_height*index > EADK::Screen::Height) continue; //The screen was displaying white strips for things that were drawn outside of the screen. It is also more efficient
        char buffer_v1[MAX_DIGITS +3];
        Misc::doubleToCharsBuffer(UI::Data::data_points[index + UI::View::table_shift][0], buffer_v1);
        char buffer_v2[MAX_DIGITS +3];
        Misc::doubleToCharsBuffer(UI::Data::data_points[index + UI::View::table_shift][1], buffer_v2);

        if (UI::View::cursor_element == 1 && UI::View::cursor_pos == index + UI::View::table_shift + 1){
            EADK::Display::pushRectUniform(EADK::Rect(EADK::Screen::Width/2 - cell_width, 73 + cell_height*index, cell_width, cell_height), Selected_cell);
            EADK::Display::drawString(buffer_v1, EADK::Point(EADK::Screen::Width/2 - cell_width +2, 75+cell_height*index), false, Black, Selected_cell);
        }
        else {
            EADK::Display::pushRectUniform(EADK::Rect(EADK::Screen::Width/2 - cell_width, 73 + cell_height*index, cell_width, cell_height), fillr[(index + UI::View::table_shift) %2]);
            EADK::Display::drawString(buffer_v1, EADK::Point(EADK::Screen::Width/2 - cell_width +2, 75+cell_height*index), false, Black, fillr[(index + UI::View::table_shift) %2]);
        }
        if (UI::View::cursor_element == 2 && UI::View::cursor_pos == index + UI::View::table_shift + 1){
            EADK::Display::pushRectUniform(EADK::Rect(EADK::Screen::Width/2, 73 + cell_height*index, cell_width, cell_height), Selected_cell);
            EADK::Display::drawString(buffer_v2, EADK::Point(EADK::Screen::Width/2 +2, 75+cell_height*index), false, Black, Selected_cell);
        }
        else {
            EADK::Display::pushRectUniform(EADK::Rect(EADK::Screen::Width/2, 73 + cell_height*index, cell_width, cell_height), fillr[(index + UI::View::table_shift) %2]);
            EADK::Display::drawString(buffer_v2, EADK::Point(EADK::Screen::Width/2 +2, 75+cell_height*index), false, Black, fillr[(index + UI::View::table_shift) %2]);
        }
    }
    // New entry field
    if (73 + cell_height*maximum_bound < EADK::Screen::Height){ // So it does not draw it if ever the whole box gets drawn outside the screen
        if (UI::View::cursor_element == 1 && UI::View::cursor_pos == UI::Data::number_of_data_p + 1){
            EADK::Display::pushRectUniform(EADK::Rect(EADK::Screen::Width/2 - cell_width, 73 + cell_height*maximum_bound, cell_width, cell_height), Selected_cell);
        }
        else{
            EADK::Display::pushRectUniform(EADK::Rect(EADK::Screen::Width/2 - cell_width, 73 + cell_height*maximum_bound, cell_width, cell_height), fillr[(UI::Data::number_of_data_p) %2]);
        }

        if (UI::View::cursor_element == 2 && UI::View::cursor_pos == UI::Data::number_of_data_p + 1){
            EADK::Display::pushRectUniform(EADK::Rect(EADK::Screen::Width/2, 73 + cell_height*maximum_bound, cell_width, cell_height), Selected_cell);
        }
        else{
            EADK::Display::pushRectUniform(EADK::Rect(EADK::Screen::Width/2, 73 + cell_height*maximum_bound, cell_width, cell_height), fillr[(UI::Data::number_of_data_p) %2]);
        }
    }
}

void data::editor_keys(EADK::Keyboard::State keyboardState) {
    bool news = false;

    if (keyboardState.keyDown(EADK::Keyboard::Key::Left)){
        if (UI::View::cursor_element == 2){
            UI::View::cursor_element --;
            news = true;
        }
    }
    if (keyboardState.keyDown(EADK::Keyboard::Key::Right)) {
        if (UI::View::cursor_element == 1){
            UI::View::cursor_element ++;
            news = true;
        }
    }
    if (keyboardState.keyDown(EADK::Keyboard::Key::Up)) {
        if ((UI::View::cursor_element == 1 || UI::View::cursor_element == 2) && UI::View::cursor_pos == 0){
            UI::View::cursor_element = 0;
            news = true;
        }
        else if (UI::View::cursor_element != 0){
            UI::View::cursor_pos --;
            news = true;
        }
        
        if (UI::View::cursor_pos == UI::View::table_shift && UI::View::cursor_pos != 0){
            UI::View::table_shift --;
            news = true;
        }
    }
    if (keyboardState.keyDown(EADK::Keyboard::Key::Down)) {
        if (UI::View::cursor_element != 0 && UI::View::cursor_pos < UI::Data::number_of_data_p+1) {
            UI::View::cursor_pos ++;
            news = true;
        }

        if (UI::View::cursor_pos > max_cells_display && UI::View::table_shift != UI::View::cursor_pos - max_cells_display){ // second condition to avoid new refresh
            UI::View::table_shift = UI::View::cursor_pos - max_cells_display;
            news = true;
        }
    }
    
    if (keyboardState.keyDown(EADK::Keyboard::Key::OK)) {
        if (UI::View::cursor_element != 0 && UI::View::cursor_pos != 0){
            // field_editor()
            EADK::Timing::msleep(100); // not to record again the OK stroke
            data::draw_editor();
            news = true;
        }
        else {
            // data::options();
            Misc::resetLightGreyScreen();
            news = true;
        }
    }
    if (keyboardState.keyDown(EADK::Keyboard::Key::Backspace)) {
        if (UI::View::cursor_element != 0 && UI::View::cursor_pos == 0) { // header
            char message_X[] = "All data in column X";
            char message_Y[] = "All data in column Y";

            if (data::warning(UI::View::cursor_element == 1 ? message_X : message_Y, "will be deleted", true)) {
                for (int data_point=0; data_point < UI::Data::number_of_data_p; data_point++){ // replace column with zeros
                    UI::Data::data_points[data_point][UI::View::cursor_element -1] = 0.0;
                }

                double zero[2] = {0.0, 0.0};
                if (Misc::countPoint(UI::Data::data_points, UI::Data::number_of_data_p, zero) == UI::Data::number_of_data_p) { // If both columns are only filled with zeros, it will delete the table
                    UI::Data::delete_data();
                }

                news = true;
            }
        }
        else if (UI::View::cursor_pos -1 < UI::Data::number_of_data_p) { // Delete data point
            UI::Data::delete_dataPoint(UI::View::cursor_pos -1);

            Misc::resetLightGreyScreen();           
            news = true;
        }
    }
    if (UI::View::cursor_element == 0){ // So that the upper menu is updated, since it usually only get updated when a key is pressed
        UI::menu();
    }
    
    if (news){
        data::draw_editor();
        EADK::Timing::msleep(UI::timing_delay);
    }
}