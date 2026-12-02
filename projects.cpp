#include "projects.h"
void kali2D::Projects::horizontalTVScreen() {
    Color lineColor {255, 255, 255};
    Color secondColor {255, 0, 0};
    Color thirdColor {0, 255, 0};
    kali2D::Base base;
    base.drawFillRectangle(0, 0, lineColor, 680);
    base.drawFillRectangle(0, 140, secondColor, 680);
    base.drawFillRectangle(0, 280, thirdColor, 680);
}
void kali2D::Projects::verticalTVScreen() {
    Color lineColor {255, 255, 255};
    Color secondColor {255, 0, 0};
    Color thirdColor {0, 255, 0};
    kali2D::Base base;
    base.drawFillRectangle(0, 0, lineColor, 680, 420);
    base.drawFillRectangle(226, 0, secondColor, 680, 420);
    base.drawFillRectangle(452, 0, thirdColor, 680, 420);
}