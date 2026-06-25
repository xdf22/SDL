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
#include "../../SDL_internal.h"

#if defined(SDL_JOYSTICK_NDS)

/* This is the NDS implementation of the SDL joystick API */

#include "../SDL_sysjoystick.h"
#include "../SDL_joystick_c.h"
#include <nds.h>

static bool NDS_JoystickInit(void)
{
    SDL_PrivateJoystickAdded(1);
    return true;
}

static int NDS_JoystickGetCount(void)
{
    return 1;
}

static void NDS_JoystickDetect(void)
{
}

static const char *NDS_JoystickGetDeviceName(int device_index)
{
    return "Nintendo DS";
}

static bool NDS_JoystickIsDevicePresent(Uint16 vendor_id, Uint16 product_id, Uint16 version, const char *name)
{
    return false;
}

static const char *NDS_JoystickGetDevicePath(int device_index)
{
    return NULL;
}

static int NDS_JoystickGetDeviceSteamVirtualGamepadSlot(int device_index)
{
    return -1;
}

static int NDS_JoystickGetDevicePlayerIndex(int device_index)
{
    return -1;
}

static void NDS_JoystickSetDevicePlayerIndex(int device_index, int player_index)
{
}

static SDL_GUID NDS_JoystickGetDeviceGUID(int device_index)
{
    SDL_GUID guid;
    SDL_zero(guid);
    guid = SDL_CreateJoystickGUIDForName("Nintendo DS");
    return guid;
}

static SDL_JoystickID NDS_JoystickGetDeviceInstanceID(int device_index)
{
    return 1;
}

static bool NDS_JoystickOpen(SDL_Joystick *joystick, int device_index)
{
    joystick->nbuttons = 8;
    joystick->naxes = 0;
    joystick->nhats = 1;
    return true;
}

static bool NDS_JoystickRumble(SDL_Joystick *joystick, Uint16 low_frequency_rumble, Uint16 high_frequency_rumble)
{
    return SDL_Unsupported();
}

static bool NDS_JoystickRumbleTriggers(SDL_Joystick *joystick, Uint16 left_rumble, Uint16 right_rumble)
{
    return SDL_Unsupported();
}

static bool NDS_JoystickSetLED(SDL_Joystick *joystick, Uint8 red, Uint8 green, Uint8 blue)
{
    return SDL_Unsupported();
}

static bool NDS_JoystickSendEffect(SDL_Joystick *joystick, const void *data, int size)
{
    return SDL_Unsupported();
}

static bool NDS_JoystickSetSensorsEnabled(SDL_Joystick *joystick, bool enabled)
{
    return SDL_Unsupported();
}

static void NDS_JoystickUpdate(SDL_Joystick *joystick)
{
    Uint64 timestamp = SDL_GetTicksNS();
    int i;
    scanKeys();

    Uint32 down = keysDown();
    Uint32 up   = keysUp();

    // [0]: NDS key, [1]: SDL key
    static const int map[][2] =
    {
        { KEY_A, 0 },
        { KEY_B, 1 },
        { KEY_X, 3 },
        { KEY_Y, 4 },
        { KEY_START, 5 },
        { KEY_SELECT, 6 },
        { KEY_L, 7 },
        { KEY_R, 8 },
    };

    for (i=0; i<SDL_arraysize(map); i++)
    {
        if (down & map[i][0])
            SDL_SendJoystickButton(timestamp, joystick, map[i][1], true);

        if (up & map[i][0])
            SDL_SendJoystickButton(timestamp, joystick, map[i][1], false);
    }

    // hat, aka the dpad
    Uint8 hat = SDL_HAT_CENTERED;

    if (keysHeld() & KEY_UP) { hat |= SDL_HAT_UP; }
    if (keysHeld() & KEY_DOWN) { hat |= SDL_HAT_DOWN; }
    if (keysHeld() & KEY_LEFT) { hat |= SDL_HAT_LEFT; }
    if (keysHeld() & KEY_RIGHT) { hat |= SDL_HAT_RIGHT; }

    SDL_SendJoystickHat(timestamp, joystick, 0, hat);
}

static void NDS_JoystickClose(SDL_Joystick *joystick)
{
}

static void NDS_JoystickQuit(void)
{
}

static bool NDS_JoystickGetGamepadMapping(int device_index, SDL_GamepadMapping *out)
{
    *out = (SDL_GamepadMapping){
        .a = { EMappingKind_Button, 0 },
        .b = { EMappingKind_Button, 1 },
        .x = { EMappingKind_Button, 3 },
        .y = { EMappingKind_Button, 4 },
        .start = { EMappingKind_Button, 5 },
        .back = { EMappingKind_Button, 6 },
        .leftshoulder = { EMappingKind_Button, 7 },
        .rightshoulder = { EMappingKind_Button, 8 },
    };
    return true;
}

SDL_JoystickDriver SDL_NDS_JoystickDriver = {
    NDS_JoystickInit,
    NDS_JoystickGetCount,
    NDS_JoystickDetect,
    NDS_JoystickIsDevicePresent,
    NDS_JoystickGetDeviceName,
    NDS_JoystickGetDevicePath,
    NDS_JoystickGetDeviceSteamVirtualGamepadSlot,
    NDS_JoystickGetDevicePlayerIndex,
    NDS_JoystickSetDevicePlayerIndex,
    NDS_JoystickGetDeviceGUID,
    NDS_JoystickGetDeviceInstanceID,
    NDS_JoystickOpen,
    NDS_JoystickRumble,
    NDS_JoystickRumbleTriggers,
    NDS_JoystickSetLED,
    NDS_JoystickSendEffect,
    NDS_JoystickSetSensorsEnabled,
    NDS_JoystickUpdate,
    NDS_JoystickClose,
    NDS_JoystickQuit,
    NDS_JoystickGetGamepadMapping
};

#endif /* SDL_JOYSTICK_NDS */

/* vi: set ts=4 sw=4 expandtab: */
