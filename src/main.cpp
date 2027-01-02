#include "display.h"
#include "eadkpp.h"
#include "misc.h"
#include "palette.h"
#include "ui.h"
#include "data.h"

extern const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = "Linest";
extern const uint32_t eadk_api_level __attribute__((section(".rodata.eadk_api_level"))) = 0;

double data_points[MAX_ROWS][2] = {{1.1, 11}, {2.1, 12}, {3.3, 13}, {4.1, 14}, {5.6, 15}, {6.3, 16}, {7.6, 17}, {8.9, 18}, {9.4, 19}};

void exit() {
    EADK::Timing::msleep(UI::timing_delay);
}

int main(int argc, char * argv[]) {
    EADK::Display::pushRectUniform(EADK::Screen::Rect, Black);

    UI::Data::set_data(data_points, 9);
    UI::top_banner();
    UI::menu();

    // Init editor
    Misc::resetLightGreyScreen();
    data DATA_OBJECT;
    DATA_OBJECT.draw_editor();
    
    while (1) {
        EADK::Keyboard::State keyboardState = EADK::Keyboard::scan();
        if (keyboardState.keyDown(EADK::Keyboard::Key::Home)) {
            exit();
            return 0;
        }

        if (UI::View::cursor_element == 0){
            UI::menu_keys(keyboardState);
            if (UI::View::cursor_element != 0 && UI::View::cursor_menu == 0){
                DATA_OBJECT.draw_editor();
            }
        }
        else if (UI::View::cursor_element != 0 && UI::View::cursor_menu == 0){
            DATA_OBJECT.editor_keys(keyboardState);
        }
        else {
            DATA_OBJECT.warning("You've entered into the UI!", "Press `confirm` to quit", true);
            exit();
            return 0;
        }
    }

    return 0;

}
