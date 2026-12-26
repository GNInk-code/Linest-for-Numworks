#pragma once
#ifndef MISC_H
#define MISC_H

#include "eadkpp.h"

namespace Misc {
    int strlen(const char *s);

    void drawXCenteredString(const char * text, int x_c, int y, bool largeFont, EADK::Color textColor, EADK::Color backgroundColor);
}

#endif