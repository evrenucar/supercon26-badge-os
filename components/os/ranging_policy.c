// The preference is independent of installed apps and survives updates/removal.
#include <string.h>
#include "badge/badge.h"
#include "ranging_private.h"

static bool loaded, always_on = true, radar_active;

bool ranging_always_on(void)
{
    if (!loaded) {
        char mode[8];
        always_on = cfg_get("radar_mode", mode, sizeof mode) != 3 || strcmp(mode, "app");
        loaded = true;
    }
    return always_on;
}

void ranging_start(void)
{
    if (ranging_always_on() || radar_active) ranging_radio_start();
}

bool ranging_set_always_on(bool enabled)
{
    if (ranging_always_on() != enabled) {
        if (!cfg_set("radar_mode", enabled ? "always" : "app")) return false;
        always_on = enabled;
    }
    if (always_on || radar_active) ranging_start();
    else ranging_stop();
    return true;
}

void ranging_radar(bool active)
{
    radar_active = active;
    if (active) ranging_start();
    else if (!ranging_always_on()) ranging_stop();
}
