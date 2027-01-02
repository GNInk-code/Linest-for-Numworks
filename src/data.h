#pragma once
#include "eadkpp.h"
#ifndef DATA_H
#define DATA_H

// #include "eadkpp.h"
#include "ui.h"

class data {
    public:
        bool warning(const char * message_l1, const char * message_l2, bool cancel_confirm);
        void draw_editor();
        void draw_field_editor();
        void field_editor();
        void options();
        void editor_keys(EADK::Keyboard::State keyboardState);


    private:
        int keys_map[27];
        char keys_map_indices[27][4];

        int cell_width = 120;
        int cell_height = 20;
        int max_cells_display = 8;

};

#endif