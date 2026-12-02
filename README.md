# kali-os-2d
A 2D graphics engine written in C++.

## Build and run

The display demo requires Make, a C++17 compiler, the X11 development files
(`libx11-dev` on Kali and Debian), and an active X11 or XWayland session.

On Kali, Debian, or Ubuntu, install the build dependencies with:

```sh
sudo apt install build-essential libx11-dev
```

```sh
make
make run
```

The demo shows a white line in a 680 × 420 window. Close the window to exit.
To display your own drawing, use `kali2D::Base` to draw into the framebuffer,
then call `kali2D::showFramebuffer()` from `display.h`. The call shows the
current frame and returns when the window closes.
