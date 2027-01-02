#ifndef UI_H
#define UI_H

#include "eadkpp.h"
#define MAX_ROWS 50

namespace UI {
    //class variables
    namespace View {
        extern int cursor_menu;
        extern int cursor_element;
        extern int cursor_pos;
    
        extern int table_shift;
    }
    namespace Data {
        extern double data_points[MAX_ROWS][2];
        extern int number_of_data_p;
        extern bool y_intercept;

        void set_data(const double data_points_new[MAX_ROWS][2], int number_of_data_points);
        void delete_data();
        void delete_dataPoint(int index);
    }

    static const int timing_delay = 200;

    void top_banner();
    void menu();
    void menu_keys(EADK::Keyboard::State keyboardState);

};

#endif