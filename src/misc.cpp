// C++ implementation file for Misc namespace in Linest-for-Numworks
// Linest-for-Numworks/src/misc.cpp

#include "misc.h"
#include "eadkpp.h"

int Misc::strlen(const char *s){
    int count = 0;
    while (s[count] != '\0') {
        count++;
    }
    return count;
}

void Misc::drawXCenteredString(const char *text, int x_c, int y, bool largeFont, EADK::Color textColor, EADK::Color backgroundColor){
    EADK::Display::drawString(text, EADK::Point(x_c - strlen(text)/2*(largeFont ? EADK::Display::LargeFont_px : EADK::Display::SmallFont_px), y), largeFont, textColor, backgroundColor);
}