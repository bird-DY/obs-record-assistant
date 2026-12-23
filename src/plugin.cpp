// SPDX-License-Identifier: GPL-2.0-or-later
#include <obs-module.h>
#include <obs-frontend-api.h>

OBS_DECLARE_MODULE()

namespace {
bool recording = false;

void on_event(obs_frontend_event event, void *)
{
    if (event == OBS_FRONTEND_EVENT_RECORDING_STARTED && !recording) {
        recording = true;
        blog(LOG_INFO, "[obs-record-assistant] recording started");
    } else if (event == OBS_FRONTEND_EVENT_RECORDING_STOPPED && recording) {
        recording = false;
        blog(LOG_INFO, "[obs-record-assistant] recording stopped");
    }
}
}

bool obs_module_load()
{
    recording = false;
    obs_frontend_add_event_callback(on_event, nullptr);
    blog(LOG_INFO, "[obs-record-assistant] loaded");
    return true;
}

void obs_module_unload()
{
    obs_frontend_remove_event_callback(on_event, nullptr);
    blog(LOG_INFO, "[obs-record-assistant] unloaded");
}
