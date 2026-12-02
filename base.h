#ifndef BASE_H
#define BASE_H

#include "vector"
namespace kali2D {
    constexpr int WIDTH = 680;
    constexpr int HEIGHT = 420;
    struct Color {
        /* data */
        int red;
        int green;
        int blue;
    };
    inline std::vector<Color> framebuffer(WIDTH * HEIGHT);
    class Base {
        public:
            void setPixel(int x, int y, const Color color);
            void clearBuffer(const Color color);
            void drawHorizontalLine(const int x, const int y, const int length, const Color color, const int width = 2);
            void drawVerticalLine(const int x, const int y, const int length, const Color color, const int width = 2);
            void drawSquare(const int x, const int y, const Color color, const int size = 150);
            void drawFillSquare(const int x, const int y, const Color color, const int size = 150);
            void drawRectangle(const int x, const int y, const Color color, const int width = 400, const int height = 140);
            void drawFillRectangle(const int x, const int y, const Color color, const int width = 400, const int height = 140);
    };
}

#endif