#include "main.h"




int kali2D::Main::main(int argc, char** argv) {

    Color lineColor {255, 255, 255};
    kali2D::Base base;

    base.drawVerticalLine(100, 100, 200, lineColor);

    return 0;
}


int main(int argc, char** argv) {
    kali2D::Main app;
    return app.main(argc, argv);
}