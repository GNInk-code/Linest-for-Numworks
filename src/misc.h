#pragma once
#ifndef MISC_H
#define MISC_H

#include "eadkpp.h"

#define MAX_ROWS 50
#define MAX_DIGITS 17

namespace Misc {
    int strlen(const char *s);

    double my_round(double x);
    double my_round(double x, int precision);
    int digitCount(int x);

    void drawXCenteredString(const char * text, int x_c, int y, bool largeFont, EADK::Color textColor, EADK::Color backgroundColor);
    void resetLightGreyScreen();
    int countPoint(double data_points[MAX_ROWS][2], int number_of_data_points, double point[2]);
    void doubleToCharsBuffer(double value, char buffer[MAX_DIGITS +3], int precision=6);
}

#endif