// C++ implementation file for Misc namespace in Linest-for-Numworks
// Linest-for-Numworks/src/misc.cpp

#include "misc.h"
#include "eadkpp.h"
#include "palette.h"
#include <cmath>
#include <cstdlib>

int Misc::strlen(const char *s){
    int count = 0;
    while (s[count] != '\0') {
        count++;
    }
    return count;
}

double Misc::my_round(double x) {
    return x >= 0.0
        ? static_cast<long long>((x + 0.5))
        : static_cast<long long>(x - 0.5);
}
double Misc::my_round(double x, int precision){
    return Misc::my_round(x * std::pow(10.0, precision)) / std::pow(10.0, precision);
}

int Misc::digitCount(int x) {
    x = abs(x);
    int digits = 1;

    while (x >= 10) {
        x /= 10;
        digits++;
    }

    return digits;
}

void Misc::drawXCenteredString(const char *text, int x_c, int y, bool largeFont, EADK::Color textColor, EADK::Color backgroundColor){
    EADK::Display::drawString(text, EADK::Point(x_c - strlen(text)/2*(largeFont ? EADK::Display::LargeFont_px : EADK::Display::SmallFont_px), y), largeFont, textColor, backgroundColor);
}

void Misc::resetLightGreyScreen() {
    EADK::Display::pushRectUniform(EADK::Rect(0, 41, EADK::Screen::Width, 199), Light_grey);
}

int Misc::countPoint(double (*data_points)[2], int number_of_data_points, double *point) {
    int result = 0;
    for (int data_point=0; data_point<number_of_data_points; data_point++){
        if (data_points[data_point][0] == point[0] && data_points[data_point][1] == point[1]) result++;
    }
    return result;
}

void Misc::doubleToCharsBuffer(double value, char buffer[MAX_DIGITS +3], int precision) {
    
    if (value == 0.0) { // The normal algorithm outputs nothing for 0, so this condition is needed
        buffer[0] = '0';
        buffer[1] = '\0'; //Wouldn't want to forget this one
        return ;
    }

    int i = 0;
    // Sign
    if (value < 0) {
        buffer[i++] = '-';
        value = -value;
    }

    value = Misc::my_round(value, precision);
    
    //Integer part of the number
    int integerPart = (int)value;
    int n_integer_digits = Misc::digitCount(integerPart) -1;

    //Fractional part
    int fractionalPart = my_round(value - integerPart, precision) * std::pow(10.0, precision);
    while (fractionalPart != 0 && fractionalPart % 10 == 0) fractionalPart /= 10; //To leave out all trailing zeros
    int n_frac_digits = Misc::digitCount(fractionalPart) -1;

    int i__ = i; //To take count of where the index was before it started putting in the digits
    while (integerPart != 0) {
        buffer[n_integer_digits + 2*i__ - i++] = (integerPart % 10) + '0';
        integerPart /= 10;
    }
    if (fractionalPart != 0) {
        buffer[i++] = '.';
        i__ = i;
        while (fractionalPart != 0) {
            buffer[n_frac_digits + 2* i__ - i++] = (fractionalPart % 10) + '0';
            fractionalPart /= 10;
        }
    }

    buffer[i] = '\0';
}