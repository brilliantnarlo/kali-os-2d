#include "main.h"


void kali2D::Main::clearBuffer(const Color color) {
    for (Color &pixel : framebuffer) {
        pixel = color;
    }
}

void kali2D::Main::setPixel(int x, int y, const Color color) {

    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    
    int index = y * WIDTH + x;
    framebuffer[index] = color;
}


int kali2D::Main::main(int argc, char** argv) {

    return 0;
}


int main(int argc, char** argv) {
    kali2D::Main app;
    return app.main(argc, argv);
}