#pragma once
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
        void editor_keys();


    private:
        int keys_map[27];
        char keys_map_indices[27][4];

};

#endif