#ifndef UI_H
#define UI_H

#include "eadkpp.h"
#define MAX_ROWS 50

class UI {
    public:
        //class variables
        int cursor_menu;
        int cursor_element;
        int cursor_pos;

        int table_shift;

        float data_points[MAX_ROWS][2];
        bool y_intercept;

        static const int timing_delay = 100;
        
        UI(const float data_points[MAX_ROWS][2]) {
            this->cursor_menu = 0;
            this->cursor_element = 0;
            this->cursor_pos = 0;

            this->table_shift = 0;

            this->y_intercept = true;

            for (int row=0; row<MAX_ROWS; row++){
                for (int element=0; element<2; element++){
                    this->data_points[row][element] = data_points[row][element];
                };
            };
        };

        void top_banner() const;
        void menu();
        void menu_keys(EADK::Keyboard::State keyboardState);
    
    private:
        
        int color_index_DATA;
        int color_index_GRAPH;
        int color_index_LINEST;

        bool news;
};

#endif