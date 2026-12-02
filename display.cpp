#include "display.h"
#include "base.h"

#include <X11/Xlib.h>
#include <X11/Xutil.h>

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <memory>

namespace {

unsigned long channelPixel(int channel, unsigned long mask) {
    // TrueColor visuals store each channel in a contiguous range of bits.
    const unsigned long lowBit = mask & (0UL - mask);
    const auto maxValue = static_cast<unsigned long long>(mask / lowBit);
    return ((std::clamp(channel, 0, 255) * maxValue + 127) / 255) * lowBit;
}

void destroyImage(XImage* image) {
    XDestroyImage(image);
}

}

int kali2D::showFramebuffer(const char* title) {
    const std::unique_ptr<Display, decltype(&XCloseDisplay)> display(
        XOpenDisplay(nullptr), XCloseDisplay);
    if (!display) {
        std::cerr << "Could not connect to the X11 display.\n";
        return 1;
    }

    Display* connection = display.get();
    const int screen = DefaultScreen(connection);
    Visual* visual = DefaultVisual(connection, screen);
    if (visual->c_class != TrueColor) {
        std::cerr << "The X11 display must support TrueColor.\n";
        return 1;
    }

    const std::unique_ptr<XImage, decltype(&destroyImage)> image(
        XCreateImage(connection, visual, DefaultDepth(connection, screen),
                     ZPixmap, 0, nullptr, WIDTH, HEIGHT, 32, 0),
        destroyImage);
    if (!image) {
        std::cerr << "Could not create the framebuffer image.\n";
        return 1;
    }
    image->data = static_cast<char*>(
        std::calloc(image->bytes_per_line, HEIGHT));
    if (!image->data) {
        std::cerr << "Could not allocate the framebuffer image.\n";
        return 1;
    }

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            const Color& color = framebuffer[y * WIDTH + x];
            XPutPixel(image.get(), x, y,
                      channelPixel(color.red, image->red_mask) |
                      channelPixel(color.green, image->green_mask) |
                      channelPixel(color.blue, image->blue_mask));
        }
    }

    const Window window = XCreateSimpleWindow(
        connection, RootWindow(connection, screen), 0, 0, WIDTH, HEIGHT,
        0, BlackPixel(connection, screen), BlackPixel(connection, screen));
    XStoreName(connection, window, title);

    XSizeHints sizeHints{};
    sizeHints.flags = PMinSize | PMaxSize;
    sizeHints.min_width = sizeHints.max_width = WIDTH;
    sizeHints.min_height = sizeHints.max_height = HEIGHT;
    XSetWMNormalHints(connection, window, &sizeHints);

    Atom closeWindow = XInternAtom(connection, "WM_DELETE_WINDOW", False);
    const Atom wmProtocols = XInternAtom(connection, "WM_PROTOCOLS", False);
    XSetWMProtocols(connection, window, &closeWindow, 1);
    XSelectInput(connection, window, ExposureMask | StructureNotifyMask);
    XMapWindow(connection, window);

    while (true) {
        XEvent event;
        XNextEvent(connection, &event);
        if (event.type == DestroyNotify ||
            (event.type == ClientMessage &&
             event.xclient.message_type == wmProtocols &&
             event.xclient.format == 32 &&
             static_cast<Atom>(event.xclient.data.l[0]) == closeWindow)) {
            return 0;
        }
        if (event.type == Expose && event.xexpose.count == 0) {
            XPutImage(connection, window, DefaultGC(connection, screen),
                      image.get(), 0, 0, 0, 0, WIDTH, HEIGHT);
        }
    }
}
