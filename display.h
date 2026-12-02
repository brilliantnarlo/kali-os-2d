#ifndef KALI2D_DISPLAY_H
#define KALI2D_DISPLAY_H

namespace kali2D {

// Display the current framebuffer until the window is closed.
// Returns 0 on success and 1 if the display cannot be initialized.
int showFramebuffer(const char* title = "kali-os-2d");

}

#endif
