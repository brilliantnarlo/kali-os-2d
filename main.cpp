#include "main.h"
#include "display.h"
int kali2D::Main::main(int argc, char** argv) {
    
    kali2D::Projects project;
    project.verticalTVScreen();

    return showFramebuffer();
}

int main(int argc, char** argv) {
    kali2D::Main app;
    return app.main(argc, argv);
}
