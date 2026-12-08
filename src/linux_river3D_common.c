#include "river3D_main.h"
#include "rv_print_macros.h"

#include "pd_string_view.h"

#include <sys/stat.h>
#include <dirent.h>
#include <dlfcn.h>

f_internal void resolve
(
    void       **fptr,
    void       *libPtr,
    const char *name,
    char       **error
){
    *fptr = dlsym(libPtr, name);
    if((*error = dlerror()))
    {
        RV_ERROR("could not load symbol: '%s': %s", name, *error);
    }
    else
    {
        RV_DEBUG("Loaded symbol: %s from %p at %p", name, libPtr, *fptr);
    }
}

void rvResolveFunctions
(
    EngineData *engine,
    StringView libpath,
    u08        renderer
){
    char *error = 0;

    if(renderer == RV_RENDERER_SOFTWARE)
    {
        RV_WARN("Software renderer not built yet for river3D.");
    }
    else if(renderer == RV_RENDERER_OPENGL)
    {
        RV_WARN("OpenGL renderer not built yet for river3D.");
    }
    else if(renderer == RV_RENDERER_VULKAN)
    {
        char so[4096] = {0};

        StringView sv_file = pdCstrSV("/libriver3Dvulkan.so");
        pdSVConcat(libpath, sv_file, so);

        void *vulkan = dlopen(so, RTLD_NOW);
        if(!vulkan)
        {
            RV_ERROR("Vulkan renderer could not be loaded from specified folder: '"
                     PRI_SV"'. dlerror: %s", ARG_SV(libpath), dlerror());
            return;
        }

        resolve((void**)&engine->init,     vulkan, "vkInit",     &error);
        // resolve((void**)&engine->shutdown, vulkan, "vkShutdown", &error);
    }
    else if(renderer == RV_RENDERER_DIRECTX)
    {
        RV_ERROR("DirectX renderer not supported on linux.");
    }
    else
    {
        RV_ERROR("unknown renderer specified in rvResolveFunctions.");
    }

    const char *x11Path = "/usr/lib/libX11.so";
    void *x11 = dlopen(x11Path, RTLD_NOW);
    if(!x11)
    {
        RV_ERROR("X11 library could not be loaded from path: '/usr/lib/libX11.so'."
                 "dlerror: %s", dlerror());
        return;
    }

    // resolve((void**)&engine->xPending,        x11, "XPending",              &error);
    // resolve((void**)&engine->xNextEvent,      x11, "XNextEvent",            &error);
    // resolve((void**)&engine->xOpenDisplay,    x11, "XOpenDisplay",          &error);
    // resolve((void**)&engine->xFree,           x11, "XFree",                 &error);
    // resolve((void**)&engine->xInternAtom,     x11, "XInternAtom",           &error);
    // resolve((void**)&engine->xGetWinAttr,     x11, "XGetWindowAttributes",  &error);
    // resolve((void**)&engine->xSetWMProtocols, x11, "XSetWMProtocols",       &error);
    // resolve((void**)&engine->xCreateColormap, x11, "XCreateColormap",       &error);
    // resolve((void**)&engine->xGetVisualInfo,  x11, "XGetVisualInfo",        &error);
    // resolve((void**)&engine->xKeySymToString, x11, "XKeysymToString",       &error);
    // resolve((void**)&engine->xCreateImage,    x11, "XCreateImage",          &error);
    // resolve((void**)&engine->xGetImage,       x11, "XGetImage",             &error);
    // resolve((void**)&engine->xPutImage,       x11, "XPutImage",             &error);
    // resolve((void**)&engine->xCreatePixmap,   x11, "XCreatePixmap",         &error);
    // resolve((void**)&engine->xFreePixmap,     x11, "XFreePixmap",           &error);
    // resolve((void**)&engine->xDefRootWindow,  x11, "XDefaultRootWindow",    &error);
    // resolve((void**)&engine->xkbcodeToKeysym, x11, "XkbKeycodeToKeysym",    &error);
    // resolve((void**)&engine->xCreateWindow,   x11, "XCreateWindow",         &error);
    // resolve((void**)&engine->xStoreName,      x11, "XStoreName",            &error);
    // resolve((void**)&engine->xSelectInput,    x11, "XSelectInput",          &error);
    // resolve((void**)&engine->xMapWindow,      x11, "XMapWindow",            &error);
    // resolve((void**)&engine->xCreateGC,       x11, "XCreateGC",             &error);
    // resolve((void**)&engine->xFreeGC,         x11, "XFreeGC",               &error);
    // resolve((void**)&engine->xDestroyWindow,  x11, "XDestroyWindow",        &error);
    // resolve((void**)&engine->xCloseDisplay,   x11, "XCloseDisplay",         &error);

    // const char *xcursorPath = "/usr/lib/libXcursor.so";
    // void *xcur = dlopen(xcursorPath, RTLD_NOW);
    // if(!xcur)
    // {
    //     RV_ERROR("Xcursor library could not be loaded from path: "
    //              "'/usr/lib/libXcursor.so'. dlerror: %s", dlerror());
    // }
    //
    // resolve((void**)&engine->xDefineCursor,  xcur, "XDefineCursor",          &error);
    // resolve((void**)&engine->xCursorImgLoad, xcur, "XcursorImageLoadCursor", &error);

    // const char *xrenderPath = "/usr/lib/libXrender.so";
    // void *xrender = dlopen(xrenderPath, RTLD_NOW);
    // if(!xrender)
    // {
    //     RV_ERROR("Xrender library could not be loaded from path: "
    //              "'/usr/lib/libXrender.so'. dlerror: %s", dlerror());
    //     return;
    // }
    //
    // resolve((void**)&engine->xRenderCreatePicture, xrender,
    //         "XRenderCreatePicture", &error);
    // resolve((void**)&engine->xRenderFindStFormat, xrender,
    //         "XRenderFindStandardFormat", &error);
    // resolve((void**)&engine->xRenderComp, xrender,
    //         "XRenderComposite", &error);
    // resolve((void**)&engine->xRenderSetPicTrans, xrender,
    //         "XRenderSetPictureTransform", &error);
    // resolve((void**)&engine->xRenderSetPicFilter, xrender,
    //         "XRenderSetPictureFilter", &error);
}

Dimensions rvGetWindowSize
(
    EngineData *engine
){
    XWindowAttributes attr = {0};
    engine->xGetWinAttr(engine->display, engine->window, &attr);

    Dimensions dim =
    {
        (u32)attr.width,
        (u32)attr.height
    };

    return dim;
}

void rvChangeCursor
(
    EngineData *engine,
    RiverImage *image
){
    if(engine->currentCursor == image)
    {
        return;
    }

    XcursorImage ximg = {0};
    ximg.pixels = (u32*)image->data;
    ximg.width  = image->width;
    ximg.height = image->height;

    Cursor cursor = engine->xCursorImgLoad(engine->display, &ximg);

    engine->xDefineCursor(engine->display, engine->window, cursor);
    engine->currentCursor = image;
}

// to simplify access to renderer-agnostic function calls:
void rvInit
(
    EngineData *engine
){
    engine->init(engine);
}

i32 rvShutdown
(
    EngineData *engine
){
    // TODO: actually write a shutdown function that frees resources
    // return engine->shutdown(engine);
    return 0;
}

f_internal u08 xkeyToAscii
(
    EngineData *engine,
    KeySym     sym
){
    char *codeString = engine->xKeySymToString(sym);
    StringView sv = pdCstrSV(codeString);

    RV_TRACE("codeString: '"PRI_SV"'", ARG_SV(sv));

    if(sv.size == 0)
    {
        return 0;
    }

    if(sv.size == 1)
    {
        return (u08)sv.data[0];
    }

    StringView lalt = pdCstrSV("Alt_L");
    if(pdSVSame(lalt, sv))
    {
        return RV_ASCII_LALT;
    }
    StringView ralt = pdCstrSV("ISO_Level3_S");
    if(pdSVFind(ralt, sv) == sv.data)
    {
        return RV_ASCII_ALTGR;
    }

    StringView backspace = pdCstrSV("B");
    if(pdSVFind(backspace, sv) == sv.data)
    {
        return RV_ASCII_BACKSPACE;
    }

    StringView lctrl = pdCstrSV("Control_L");
    if(pdSVSame(lctrl, sv))
    {
        return RV_ASCII_LCTRL;
    }
    StringView rctrl = pdCstrSV("Control_R");
    if(pdSVSame(rctrl, sv))
    {
        return RV_ASCII_RCTRL;
    }

    StringView delete = pdCstrSV("De");
    if(pdSVFind(delete, sv) == sv.data)
    {
        return RV_ASCII_DELETE;
    }

    StringView down = pdCstrSV("Do");
    if(pdSVFind(down, sv) == sv.data)
    {
        return RV_ASCII_DOWN;
    }

    StringView escape = pdCstrSV("E");
    if(pdSVFind(escape, sv) == sv.data)
    {
        return RV_ASCII_ESCAPE;
    }

    StringView left = pdCstrSV("L");
    if(pdSVFind(left, sv) == sv.data)
    {
        return RV_ASCII_LEFT;
    }

    StringView enter = pdCstrSV("Re");
    if(pdSVFind(enter, sv) == sv.data)
    {
        return RV_ASCII_ENTER;
    }

    StringView right = pdCstrSV("Ri");
    if(pdSVFind(right, sv) == sv.data)
    {
        return RV_ASCII_RIGHT;
    }

    StringView lshift = pdCstrSV("Shift_L");
    if(pdSVSame(lshift, sv))
    {
        return RV_ASCII_LSHIFT;
    }
    StringView rshift = pdCstrSV("Shift_R");
    if(pdSVSame(rshift, sv))
    {
        return RV_ASCII_RSHIFT;
    }

    StringView tab = pdCstrSV("T");
    if(pdSVFind(tab, sv) == sv.data)
    {
        return RV_ASCII_TAB;
    }

    StringView up = pdCstrSV("U");
    if(pdSVFind(up, sv) == sv.data)
    {
        return RV_ASCII_UP;
    }

    StringView ampersand = pdCstrSV("am");
    if(pdSVFind(ampersand, sv) == sv.data)
    {
        return '&';
    }

    StringView apostrophe = pdCstrSV("ap");
    if(pdSVFind(apostrophe, sv) == sv.data)
    {
        return '\'';
    }

    StringView circum = pdCstrSV("asciic");
    if(pdSVFind(circum, sv) == sv.data)
    {
        return '^';
    }

    StringView asterisk = pdCstrSV("ast");
    if(pdSVFind(asterisk, sv) == sv.data)
    {
        return '*';
    }

    StringView at = pdCstrSV("at");
    if(pdSVSame(at, sv))
    {
        return '@';
    }

    StringView backslash = pdCstrSV("bac");
    if(pdSVFind(backslash, sv) == sv.data)
    {
        return '\\';
    }

    StringView verticalbar = pdCstrSV("bar");
    if(pdSVSame(verticalbar, sv))
    {
        return '|';
    }

    StringView braceleft = pdCstrSV("bracel");
    if(pdSVFind(braceleft, sv) == sv.data)
    {
        return '{';
    }
    StringView braceright = pdCstrSV("bracer");
    if(pdSVFind(braceright, sv) == sv.data)
    {
        return '}';
    }

    StringView bracketleft = pdCstrSV("bracketl");
    if(pdSVFind(bracketleft, sv) == sv.data)
    {
        return '[';
    }
    StringView bracketright = pdCstrSV("bracketr");
    if(pdSVFind(bracketright, sv) == sv.data)
    {
        return ']';
    }

    StringView colon = pdCstrSV("col");
    if(pdSVFind(colon, sv) == sv.data)
    {
        return ':';
    }

    StringView comma = pdCstrSV("com");
    if(pdSVFind(comma, sv) == sv.data)
    {
        return ',';
    }

    StringView dollar = pdCstrSV("do");
    if(pdSVFind(dollar, sv) == sv.data)
    {
        return '$';
    }

    StringView equal = pdCstrSV("eq");
    if(pdSVFind(equal, sv) == sv.data)
    {
        return '=';
    }

    StringView exclam = pdCstrSV("ex");
    if(pdSVFind(exclam, sv) == sv.data)
    {
        return '!';
    }

    StringView greater = pdCstrSV("gr");
    if(pdSVFind(greater, sv) == sv.data)
    {
        return '>';
    }

    StringView less = pdCstrSV("le");
    if(pdSVFind(less, sv) == sv.data)
    {
        return '<';
    }

    StringView minus = pdCstrSV("mi");
    if(pdSVFind(minus, sv) == sv.data)
    {
        return '-';
    }

    StringView num = pdCstrSV("nu");
    if(pdSVFind(num, sv) == sv.data)
    {
        return '#';
    }

    StringView parenleft = pdCstrSV("parenl");
    if(pdSVFind(parenleft, sv) == sv.data)
    {
        return '(';
    }
    StringView parenright = pdCstrSV("parenr");
    if(pdSVFind(parenright, sv) == sv.data)
    {
        return ')';
    }

    StringView percent = pdCstrSV("perc");
    if(pdSVFind(percent, sv) == sv.data)
    {
        return '.';
    }

    StringView period = pdCstrSV("peri");
    if(pdSVFind(period, sv) == sv.data)
    {
        return '.';
    }

    StringView question = pdCstrSV("que");
    if(pdSVFind(question, sv) == sv.data)
    {
        return '?';
    }

    StringView quote = pdCstrSV("quo");
    if(pdSVFind(quote, sv) == sv.data)
    {
        return '\"';
    }

    StringView semicolon = pdCstrSV("se");
    if(pdSVFind(semicolon, sv) == sv.data)
    {
        return ';';
    }

    StringView slash = pdCstrSV("sl");
    if(pdSVFind(slash, sv) == sv.data)
    {
        return '/';
    }

    StringView space = pdCstrSV("sp");
    if(pdSVFind(space, sv) == sv.data)
    {
        return ' ';
    }

    StringView underscore = pdCstrSV("un");
    if(pdSVFind(underscore, sv) == sv.data)
    {
        return '_';
    }

    RV_DEBUG("Key not evaluated: '"PRI_SV"'", ARG_SV(sv));
    return 0;
}

AsciiKey rvProcessXKey
(
    EngineData *engine,
    XEvent     *event
){
    KeySym symKey = engine->xkbcodeToKeysym(engine->display,
                                            (KeyCode)event->xkey.keycode, 0, 0);

    KeySym symRaw = engine->xkbcodeToKeysym(engine->display,
                                            (KeyCode)event->xkey.keycode, 0,
                                            event->xkey.state & ShiftMask);

    return(AsciiKey)
    {
        .key = xkeyToAscii(engine, symKey),
        .raw = xkeyToAscii(engine, symRaw)
    };
}
