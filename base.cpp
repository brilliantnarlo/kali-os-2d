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
void kali2D::Base::drawHorizontalLine(const int x, const int y, const int length, const Color color, const int width) {
    if (length < 0) {
        return;
    }
    for (int i = 0; i < length; ++i) {
        for (int size = 0; size < width; size++) {
            setPixel(x + i, y + width, color);
        }
    }
}
void kali2D::Base::drawVerticalLine(const int x, const int y, const int length, const Color color, const int width) {
    if (length < 0) {
        return;
    }
    for (int i = 0; i < length; ++i) {
        for (int size = 0; size < width; size++) {
            setPixel(x + width, y + i, color);
        }   
    }
}
void kali2D::Base::drawSquare(const int x, const int y, const Color color, const int size) {   
    for (int width = 0; width < size; ++width) {
        setPixel(x + width, y, color);
        setPixel(x + width, y + size, color); 
    }
    for (int height = 0; height < size; ++height) {
            setPixel(x, y + height, color);
            setPixel(x + size, y + height, color);
    }
}
void kali2D::Base::drawFillSquare(const int x, const int y, const Color color, const int size) {
    for (int width = 0; width < size; ++width) {
        for (int height = 0; height < size; ++height) {
            setPixel(x + width, y + height, color);
        }
    }
}
void kali2D::Base::drawRectangle(const int x, const int y, const Color color, const int width, const int height) {
    for (int w = 0; w < width; ++w) {
        setPixel(x + w, y, color);
        setPixel(x + w, y + height - 1, color);
    }
    for (int h = 0; h < height; ++h) {
        setPixel(x, y + h, color);
        setPixel(x + width - 1, y + h, color);
    }
}
void kali2D::Base::drawFillRectangle(const int x, const int y, const Color color, const int width, const int height)  {
    for(int w = 0; w < width; ++w) {
        for(int h = 0; h < height; ++h) {
            setPixel(x + w, y + h, color);
        }
    }
}