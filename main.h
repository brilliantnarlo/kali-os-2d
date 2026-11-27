#ifndef MAIN_H
#define MAIN_H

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

    struct Point {
        /* data */
        int x;
        int y;
    };


    inline std::vector<Color> framebuffer(WIDTH * HEIGHT);

    class Main { 
            
        public:
            
            int main(int argc, char** argv);
            void setPixel(int x, int y, const Color color);
            void clearBuffer(const Color color);

        
            
            
    };



}

#endif