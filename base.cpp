#include "base.h"


void kali2D::Base::clearBuffer(const Color color) {
    for (Color &pixel : framebuffer) {
        pixel = color;
    }
}

void kali2D::Base::setPixel(int x, int y, const Color color) {

    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    
    int index = y * WIDTH + x;
    framebuffer[index] = color;
}


void kali2D::Base::drawHorizontalLine(const int x, const int y, const int length, const Color color) {

    if (length < 0) {
        return;
    }

    for (int i = 0; i < length; ++i) {
        setPixel(x + i, y, color);
    }
    
}

void kali2D::Base::drawVerticalLine(const int x, const int y, const int length, const Color color) {
    if (length < 0) {
        return;
    }

    for (int i = 0; i < length; ++i) {
        setPixel(x, y + i, color);
    }
    
}