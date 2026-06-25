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

#if defined(SDL_TIMER_NDS)

#include <nds.h>

#define timers2ms(tlow,thigh) ((tlow>>5)+(thigh<<11))

static bool ticks_started = false;

void SDL_TicksInit(void)
{
    if (ticks_started) {
        return;
    }

    TIMER0_DATA=0; 
    TIMER1_DATA=0; 
    TIMER0_CR=TIMER_ENABLE|TIMER_DIV_1024; 
    TIMER1_CR=TIMER_ENABLE|TIMER_CASCADE;
    ticks_started = true;
}

void SDL_TicksQuit(void)
{
    ticks_started = false;
}

Uint64 SDL_GetTicks64(void)
{
    if (!ticks_started) {
        SDL_TicksInit();
    }

    return timers2ms(TIMER0_DATA, TIMER1_DATA);
}

Uint64 SDL_GetPerformanceCounter(void)
{
    return SDL_GetTicks64();
}

Uint64 SDL_GetPerformanceFrequency(void)
{
    return 1000;
}

void SDL_SYS_DelayNS(Uint64 ms)
{
   Uint32 now; 
   now=timers2ms(TIMER0_DATA, TIMER1_DATA); 
   while((Uint32)timers2ms(TIMER0_DATA, TIMER1_DATA)<now+ms); 
}

#endif /* SDL_TIMER_DUMMY || SDL_TIMERS_DISABLED */

/* vi: set ts=4 sw=4 expandtab: */
