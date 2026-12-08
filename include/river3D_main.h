#ifndef RV3D_MAIN_H
#define RV3D_MAIN_H

#include "pd_string_view.h"

#include <vulkan/vulkan_core.h>

#define bool  _Bool
#define true  1
#define false 0

#define v_persistent  static
#define s_global      static
#define f_internal    static

#define ENGINE_NAME "river3D"
//maybe get rid of this in the future
#define MAX_FRAMES_IN_FLIGHT 2

#ifdef BUILD_LINUX
    #include <X11/Xlib.h>
    #include <X11/Xutil.h>
    #include <X11/XKBlib.h>
    #include <X11/Xcursor/Xcursor.h>
    #include <X11/extensions/Xrender.h>

    #ifndef  __USE_POSIX199309
        #define __USE_POSIX199309
    #endif
    #include <time.h>

    #include <pthread.h>
    #define  RV_SCANLINE 32
    #define  RV_CONFIG_PATH "./.river3Dconf"

    #define RV_MOUSE1 Button1
    #define RV_MOUSE2 Button3
    #define RV_MOUSE3 Button2
    #define RV_MOUSE4 Button4
    #define RV_MOUSE5 Button5
#endif

#ifdef BUILD_WINDOWS
    #include <Windows.h>
    #define  RV_CONFIG_PATH "./river3D.ini"

    #define RV_MOUSE1 0x01
    #define RV_MOUSE2 0x02
    #define RV_MOUSE3 0x10
#endif

#define RV_OFFSET_VERTEX_POS     0
#define RV_OFFSET_VERTEX_TEXTURE 12
#define RV_OFFSET_VERTEX_COLOUR  20

#define RV_RENDERER_SOFTWARE     0
#define RV_RENDERER_OPENGL       1
#define RV_RENDERER_VULKAN       2
#define RV_RENDERER_DIRECTX      3

#define RV_ASCII_CURSOR             0x01
#define RV_ASCII_UP                 0x02
#define RV_ASCII_DOWN               0x03
#define RV_ASCII_LEFT               0x04
#define RV_ASCII_RIGHT              0x05
#define RV_ASCII_BACKSPACE          0x08
#define RV_ASCII_TAB                0x09
#define RV_ASCII_ENTER              0x0A
#define RV_ASCII_LSHIFT             0x0E
#define RV_ASCII_RSHIFT             0x0F
#define RV_ASCII_LCTRL              0x11
#define RV_ASCII_RCTRL              0x12
#define RV_ASCII_LALT               0x13
#define RV_ASCII_ALTGR              0x14
#define RV_ASCII_ESCAPE             0x1B
#define RV_ASCII_DELETE             0x7F

#define RV_WIN32_UP                 0x26
#define RV_WIN32_DOWN               0x28
#define RV_WIN32_LEFT               0x25
#define RV_WIN32_RIGHT              0x26
#define RV_WIN32_TAB
#define RV_WIN32_ENTER              0x0D
#define RV_WIN32_LSHIFT             0x10
#define RV_WIN32_RSHIFT
#define RV_WIN32_LCTRL
#define RV_WIN32_RCTRL
#define RV_WIN32_LALT
#define RV_WIN32_ALTGR
#define RV_WIN32_DELETE             0x2E
#define RV_WIN32_COLON              0xBA
#define RV_WIN32_COMMA              0xBC
#define RV_WIN32_DOT                0xBE
#define RV_WIN32_SLASH              0xBF
#define RV_WIN32_BACKSLASH          0xDC
#define RV_WIN32_EQUALS             0xBB
#define RV_WIN32_MINUS              0xBD

typedef struct Dimensions
{
    u32 width;
    u32 height;
}
Dimensions;

typedef struct Vertex
{
    i32 x;
    i32 y;
    i32 z;
    i32 textureY;
    i32 textureX;
    u32 colour;
}
Vertex;

typedef struct UniformBufferObject
{
    f32 model[4][4];
    f32 view[4][4];
    f32 projection[4][4];
}
UniformBufferObject;

typedef struct SwapchainSupportDetails
{
    VkSurfaceCapabilitiesKHR capabilities;
    VkSurfaceFormatKHR       *formats;
    VkPresentModeKHR         *presentModes;
}
SwapchainSupportDetails;

typedef struct QueueFamilyIndices
{
    u32 graphicsIndex; // = UINT32_MAX;
    u32 transferIndex; // = UINT32_MAX;
    u32 presentIndex;  // = UINT32_MAX;
}
QueueFamilyIndices;

typedef struct RiverConfig
{
    u08        renderer;
    u08        backgrounds;
    u32        windowHeight;
    u32        windowWidth;
    u32        canvasHidth;
    u32        canvasHeight;
    u32        choices;
    // TODO: init these in the init function
    StringView projectName;        // = "RV_UNINITIALIZED_STRING";
    StringView projectVersion;     // = "RV_UNINITIALIZED_STRING";
    StringView projectLog;         // = "RV_UNINITIALIZED_PATH";
    StringView projectModelPath;   // = "RV_UNINITIALIZED_PATH";
    StringView projectTexturePath; // = "RV_UNINITIALIZED_PATH";
    StringView vertexShader;       // = "RV_UNINITIALIZED_PATH";
    StringView fragmentShader;     // = "RV_UNINITIALIZED_PATH";
}
RiverConfig;

typedef struct AsciiKey
{
    u08 key;
    u08 raw;
}
AsciiKey;

typedef struct RiverTime
{
    i64 s;
    i64 ns;
}
RiverTime;

typedef struct Coordinates
{
    f32 x;
    f32 y;
}
Coordinates;

typedef struct RiverControls
{
    u64         keymap;
    u64         buttonmap;
    Coordinates pointer;
    RiverTime   lastScrollTime;
    u64         rumble;
    u08         keycodes[128];
    u08         buttoncodes[64];
    char        ascii;
}
RiverControls;

typedef struct VulkanData
{
    #ifdef DEBUG
    VkDebugUtilsMessengerEXT         debugMessenger;
    #endif

    // TODO: move currentFrame to engine?
    u08                              currentFrame;
    VkPresentModeKHR                 presentMode;
    VkInstance                       instance;
    VkSurfaceKHR                     surface;
    QueueFamilyIndices               logicalQueueFamilies;
    VkPhysicalDevice                 physicalDevice;
    VkPhysicalDeviceProperties       deviceProperties;
    VkPhysicalDeviceMemoryProperties deviceMemoryProperties;
    VkPhysicalDeviceFeatures         deviceFeatures;
    VkDevice                         logicalDevice;
    VkSwapchainKHR                   swapchain;
    VkFormat                         swapchainImageFormat;
    VkExtent2D                       swapchainExtent;
    u32                              swapchainImageCount;
    VkImage                          *swapchainImages;
    VkImageView                      *swapchainImageViews;
    VkFramebuffer                    *swapchainFramebuffers;
    VkRenderPass                     renderPass;
    VkPipeline                       graphicsPipeline;
    VkPipelineLayout                 graphicsPipelineLayout;
    VkDescriptorSetLayout            descriptorSetLayout;
    VkDescriptorSet                  *descriptorSets;
    VkCommandPool                    graphicsCommandPool;
    VkCommandPool                    transferCommandPool;
    VkDescriptorPool                 descriptorPool;
    VkCommandBuffer                  *commandBuffers;
    VkQueue                          graphicsQueue;
    VkQueue                          presentQueue;
    VkQueue                          transferQueue;
    VkSemaphore                      *iRWSemaphores;
    VkSemaphore                      *iRPSemaphores;
    VkSemaphore                      acquireSemaphore;
    VkFence                          *inFlightFences;
    Vertex                           *vertices;
    u32                              *vertexIndices;
    VkBuffer                         vertexBuffer;
    VkDeviceMemory                   vertexBufferMemory;
    VkDeviceSize                     vertSize;
    VkImage                          depthImage;
    VkDeviceMemory                   depthImageMemory;
    VkImageView                      depthImageView;
    VkBuffer                         *uniformBuffers;
    VkDeviceMemory                   *uniformBuffersMemory;
    void                             *uniformBuffersMapped;
    u32                              mipLevels;
    VkImage                          textureImage;
    VkImageView                      textureImageView;
    VkDeviceMemory                   textureImageMemory;
    VkSampler                        textureSampler;
    VkSampleCountFlagBits            msaaSamples;
    VkFence                          inFlightFence;
    VkSemaphore                      imageAvailableSemaphore;
    VkSemaphore                      renderFinishedSemaphore;
    VkCommandPool                    commandPool;
    VkCommandBuffer                  commandBuffer;
}
VulkanData;

typedef struct RiverImage
{
    StringView path;
    u08        *data;
    u08        channels;
    u32        width;
    u32        height;

    #ifdef BUILD_LINUX
    Pixmap     pixmap;
    Picture    picture;
    #endif

    #ifdef BUILD_WINDOWS
    BITMAPINFO info;
    #endif
}
RiverImage;

typedef struct EngineData
{
    const char    *windowName;
    RiverControls controls;
    RiverConfig   config;
    RiverImage    *currentCursor;
    bool          running;
    bool          pendingResize;
    VulkanData    *vkData;

#ifdef BUILD_WINDOWS
    HINSTANCE          instance;
    HWND               window;
    HDC                context;
    HBITMAP            cursorBitmap;
    HBITMAP            cursorMask;
    HCURSOR            hCursor;
#endif

    void    (*init)           (struct EngineData *engine);
    i32     (*shutdown)       (struct EngineData *engine);
    void    (*bltBuffer)      (struct EngineData *engine);

    void    (*loadText)       (struct EngineData *engine,    RiverImage *image,
                               StringView        *sv,        u08        font,
                               u16          charsize,   u32        spacing,
                               u32               offsetX,    u32        offsetY);

    void    (*compositeImage) (struct EngineData *engine,    RiverImage *src,
                               RiverImage        *dst,       u08        pictop,
                               u32               offsetSrcX, u32        offsetSrcY,
                               u32               offsetDstX, u32        offsetDstY,
                               u32               cropWidth,  u32        cropHeight);

#ifdef BUILD_LINUX
    Display           *display;
    Screen            *screen;
    XRenderPictFormat *format;
    Visual            *visual;
    Window            window;
    GC                context;
    Picture           blitDstPict;

    // X11
    int          (*xPending)           (Display *display);
    int          (*xNextEvent)         (Display *display, XEvent *event);

    Display*     (*xOpenDisplay)       (const char *name);

    int          (*xFree)              (void *data);

    Atom         (*xInternAtom)        (Display *display, const char *name,
                                        Bool    only);

    Status       (*xGetWinAttr)        (Display           *display, Window w,
                                        XWindowAttributes *wAttr);

    Status       (*xSetWMProtocols)    (Display *display, Window  w,
                                        Atom    *proto,   i32 count);

    Colormap     (*xCreateColormap)    (Display *display, Window  w,
                                        Visual  *visual,  i32 alloc);

    XVisualInfo* (*xGetVisualInfo)     (Display     *display, long infoMask,
                                        XVisualInfo *vInfo,   int  *nItems);

    char*        (*xKeySymToString)    (KeySym keysym);

    XImage*      (*xCreateImage)       (Display *display, Visual *visual,
                                        u32     depth,    i32    format,
                                        i32     offset,   char   *data,
                                        u32     width,    u32    height,
                                        i32     bitPad,   i32    bytesPL);

    XImage*      (*xGetImage)          (Display *display, Drawable d,
                                        i32     x,        i32      y,
                                        u32     width,    u32      height,
                                        u64     plane,    i32      format);

    int          (*xPutImage)          (Display *display, Drawable d,
                                        GC      gc,       XImage   *image,
                                        i32     srcX,     i32      srcY,
                                        i32     dstX,     i32      dstY,
                                        u32     width,    u32      height);

    Pixmap       (*xCreatePixmap)      (Display *display, Drawable d,
                                        u32     width,    u32      height,
                                        u32     depth);

    int          (*xFreePixmap)        (Display *display, Pixmap pixmap);

    Window       (*xDefRootWindow)     (Display *display);

    KeySym       (*xkbcodeToKeysym)    (Display *display, KeyCode kc,
                                        i32     group,    i32     level);

    Window       (*xCreateWindow)      (Display  *display, Window               parent,
                                        i32      x,        i32                  y,
                                        u32      width,    u32                  height,
                                        u32      borderW,  i32                  depth,
                                        u32      class,    Visual               *visual,
                                        u64      mask,     XSetWindowAttributes *attr);

    int          (*xStoreName)         (Display    *display, Window w,
                                        const char *name);

    int          (*xSelectInput)       (Display *display, Window w,
                                        i64     eventMask);

    int          (*xMapWindow)         (Display *display, Window w);

    GC           (*xCreateGC)          (Display  *display, Drawable  d,
                                        u64      mask,     XGCValues *values);

    int          (*xFreeGC)            (Display *display, GC gc);

    int          (*xDestroyWindow)     (Display *display, Window w);

    int          (*xCloseDisplay)      (Display *display);

    // Xcursor
    int    (*xDefineCursor)  (Display *display, Window w, Cursor cursor);

    Cursor (*xCursorImgLoad) (Display *display, XcursorImage *img);

    // XRender

    Picture (*xRenderCreatePicture) (Display                        *display,
                                     Drawable                       drawable,
                                     const XRenderPictFormat        *format,
                                     unsigned long                  valuemask,
                                     const XRenderPictureAttributes *attributes);

    XRenderPictFormat* (*xRenderFindStFormat) (Display *display, int format);

    void (*xRenderComp) (Display *display,
                         int     op,      Picture src,
                         Picture mask,    Picture dst,
                         i32     src_x,   i32     src_y,
                         i32     mask_x,  i32     mask_y,
                         i32     dst_x,   i32     dst_y,
                         u32     width,   u32     height);

    void (*xRenderSetPicTrans)  (Display    *display, Picture picture,
                                 XTransform *transform);

    void (*xRenderSetPicFilter) (Display    *display, Picture picture,
                                 const char *filter,  XFixed  *params,
                                 i32        nparams);
#endif
}
EngineData;

extern void rvInit
(
    EngineData *engine
);

extern i32 rvShutdown
(
    EngineData *engine
);

extern void rvResolveFunctions
(
    EngineData *engine,
    StringView libpath,
    u08        renderer
);

#ifdef BUILD_LINUX
extern AsciiKey rvProcessXKey
(
    EngineData *engine,
    XEvent     *event
);
#endif

#ifdef BUILD_WINDOWS
extern AsciiKey rvProcessWin32Key
(
    WPARAM wParam,
    u08    ascii
);
#endif

extern void rvDrawFrame
(
    EngineData *engine
);

extern void rvSetupLog
(
    const StringView path
);

extern void rvCloseLog
(
    void
);

#ifdef DEBUG

#define VALIDATION_LAYER_COUNT 1

s_global const char* validationLayers[VALIDATION_LAYER_COUNT] =
{
    "VK_LAYER_KHRONOS_validation",
    // "VK_LAYER_KHRONOS_synchronization2",
    // "VK_LAYER_LUNARG_crash_diagnostic",
    // "VK_LAYER_LUNARG_monitor",
};
#endif

extern void riverLog
(
    const StringView text,
    const u08        level
);

extern void rvSetupDebugMessenger
(
    EngineData *engine
);

extern void rvCreateInstance
(
    EngineData *engine
);

#endif
