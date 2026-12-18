import ctypes as c


def bind(library, name, result, *arguments):
    function = getattr(library, name)
    function.restype = result
    function.argtypes = arguments
    return function


class X11:
    def __enter__(self):
        library = c.CDLL("libX11.so.6")
        display = c.c_void_p
        window = c.c_ulong
        get_root = bind(library, "XDefaultRootWindow", window, display)
        self.close = bind(library, "XCloseDisplay", c.c_int, display)
        self.query = bind(library, "XQueryTree", c.c_int, display, window,
                          c.POINTER(window), c.POINTER(window),
                          c.POINTER(c.POINTER(window)), c.POINTER(c.c_uint))
        self.caption = bind(library, "XFetchName", c.c_int, display, window,
                            c.POINTER(c.c_char_p))
        self.free = bind(library, "XFree", c.c_int, c.c_void_p)
        self.resize_window = bind(library, "XResizeWindow", c.c_int, display,
                                  window, c.c_uint, c.c_uint)
        self.sync = bind(library, "XSync", c.c_int, display, c.c_int)
        self.image = bind(library, "XGetImage", c.c_void_p, display, window,
                          c.c_int, c.c_int, c.c_uint, c.c_uint, c.c_ulong, c.c_int)
        self.get_pixel = bind(library, "XGetPixel", c.c_ulong, c.c_void_p,
                              c.c_int, c.c_int)
        self.destroy_image = bind(library, "XDestroyImage", c.c_int, c.c_void_p)

        open_display = bind(library, "XOpenDisplay", display, c.c_char_p)
        self.display = open_display(None)
        if not self.display:
            raise RuntimeError("Could not open the X11 display")
        self.root = get_root(self.display)
        return self

    def __exit__(self, *exception):
        self.close(self.display)

    def window(self):
        root, parent, count = c.c_ulong(), c.c_ulong(), c.c_uint()
        children = c.POINTER(c.c_ulong)()
        if not self.query(self.display, self.root, c.byref(root), c.byref(parent),
                          c.byref(children), c.byref(count)):
            raise RuntimeError("Could not query the X11 root window")
        try:
            for child in children[:count.value]:
                name = c.c_char_p()
                if self.caption(self.display, child, c.byref(name)):
                    try:
                        if name.value == b"GRASS GKS X11":
                            return child
                    finally:
                        self.free(name)
        finally:
            if children:
                self.free(children)
        return None

    def resize(self, window, width, height):
        self.resize_window(self.display, window, width, height)
        self.sync(self.display, 0)

    def white_at(self, window, x, y):
        # One column of pixels accommodates the device's line rounding.
        image = self.image(self.display, window, x, y - 2, 1, 5, c.c_ulong(-1), 2)
        if not image:
            return False
        try:
            return any(self.get_pixel(image, 0, row) == 0xffffff for row in range(5))
        finally:
            self.destroy_image(image)
