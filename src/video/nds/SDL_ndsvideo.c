/*
  Simple DirectMedia Layer
  Copyright (C) 1997-2026 Sam Lantinga <slouken@libsdl.org>

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely, subject to the following restrictions:

  1. The origin of this software must not be misrepresented; you must not
     claim that you wrote the original software. If you use this software
     in a product, an acknowledgment in the product documentation would be
     appreciated but is not required.
  2. Altered source versions must be plainly marked as such, and must not be
     misrepresented as being the original software.
  3. This notice may not be removed or altered from any source distribution.
*/
#include "SDL_internal.h"

#ifdef SDL_VIDEO_DRIVER_NDS

/* Dummy SDL video driver implementation; this is just enough to make an
 *  SDL-based application THINK it's got a working video driver, for
 *  applications that call SDL_Init(SDL_INIT_VIDEO) when they don't need it,
 *  and also for use as a collection of stubs when porting SDL to a new
 *  platform for which you haven't yet written a valid video driver.
 *
 * This is also a great way to determine bottlenecks: if you think that SDL
 *  is a performance problem for a given platform, enable this driver, and
 *  then see if your application runs faster without video overhead.
 *
 * Initial work by Ryan C. Gordon (icculus@icculus.org). A good portion
 *  of this was cut-and-pasted from Stephane Peter's work in the AAlib
 *  SDL video driver.  Renamed to "DUMMY" by Sam Lantinga.
 */

#include "../SDL_sysvideo.h"
#include "../SDL_pixels_c.h"
#include "../../events/SDL_events_c.h"

#include "SDL_ndsvideo.h"
#include "SDL_ndsevents_c.h"
#include "SDL_ndsframebuffer_c.h"

#define NDSVID_DRIVER_NAME       "nds"

#include <nds.h>

// Initialization/Query functions
static bool NDS_VideoInitCommon(SDL_VideoDevice *_this);
static bool NDS_VideoInit(SDL_VideoDevice *_this);
static void NDS_VideoQuit(SDL_VideoDevice *_this);

static bool NDS_SetWindowPosition(SDL_VideoDevice *_this, SDL_Window *window)
{
    SDL_SendWindowEvent(window, SDL_EVENT_WINDOW_MOVED, window->pending.x, window->pending.y);
    return true;
}

static void NDS_SetWindowSize(SDL_VideoDevice *_this, SDL_Window *window)
{
    SDL_SendWindowEvent(window, SDL_EVENT_WINDOW_RESIZED, window->pending.w, window->pending.h);
}

// NDS driver bootstrap functions

static bool NDS_Available(const char *drivername)
{
/*    const char *hint = SDL_GetHint(SDL_HINT_VIDEO_DRIVER);
    if (hint && SDL_strstr(hint, drivername) != NULL) {
        return true;
    }
    return false;*/
    return true;
}

static void NDS_DeleteDevice(SDL_VideoDevice *device)
{
    SDL_free(device);
}

static SDL_VideoDevice *NDS_InternalCreateDevice(const char *enable_hint)
{
    SDL_VideoDevice *device;

    if (!NDS_Available(enable_hint)) {
        return NULL;
    }

    // Initialize all variables that we clean on shutdown
    device = (SDL_VideoDevice *)SDL_calloc(1, sizeof(SDL_VideoDevice));
    if (!device) {
        return NULL;
    }

    // Set the function pointers
    device->VideoInit = NDS_VideoInit;
    device->VideoQuit = NDS_VideoQuit;
    device->PumpEvents = NDS_PumpEvents;
    device->SetWindowSize = NDS_SetWindowSize;
    device->SetWindowPosition = NDS_SetWindowPosition;
    device->CreateWindowFramebuffer = SDL_NDS_CreateWindowFramebuffer;
    device->UpdateWindowFramebuffer = SDL_NDS_UpdateWindowFramebuffer;
    device->DestroyWindowFramebuffer = SDL_NDS_DestroyWindowFramebuffer;
    device->free = NDS_DeleteDevice;

    videoSetMode(MODE_VRAM_A);
    vramSetBankA(VRAM_A_LCD);

    return device;
}

static SDL_VideoDevice *NDS_CreateDevice(void)
{
    return NDS_InternalCreateDevice(NDSVID_DRIVER_NAME);
}

VideoBootStrap NDS_bootstrap = {
    NDSVID_DRIVER_NAME, "SDL NDS video driver",
    NDS_CreateDevice,
    NULL, // no ShowMessageBox implementation
    false
};

static bool NDS_SetRelativeMouseMode(bool enabled)
{
    return true;
}

bool NDS_VideoInitCommon(SDL_VideoDevice *_this)
{
    SDL_DisplayMode mode;

    SDL_zero(mode);
    mode.format = SDL_PIXELFORMAT_XRGB1555; // NDS is RGB15
    mode.w = 256;
    mode.h = 192;
    if (SDL_AddBasicVideoDisplay(&mode) == 0) {
        return false;
    }

    return true;
}

bool NDS_VideoInit(SDL_VideoDevice *_this)
{
    if (!NDS_VideoInitCommon(_this)) {
        return false;
    }

    SDL_GetMouse()->SetRelativeMouseMode = NDS_SetRelativeMouseMode;
    return true;
}

void NDS_VideoQuit(SDL_VideoDevice *_this)
{
}

#endif // SDL_VIDEO_DRIVER_NDS
