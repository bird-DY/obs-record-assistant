// SPDX-License-Identifier: GPL-2.0-or-later
#include <obs-module.h>
#include <obs-frontend-api.h>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

static obs_frontend_event_cb callback;
static void *context;
static std::vector<std::string> messages;

static void check(bool ok)
{
    if (!ok)
        std::abort();
}

void obs_frontend_add_event_callback(obs_frontend_event_cb cb, void *data)
{
    check(!callback && cb);
    callback = cb;
    context = data;
}

void obs_frontend_remove_event_callback(obs_frontend_event_cb cb, void *data)
{
    check(callback && callback == cb && context == data);
    callback = nullptr;
}

void blog(int level, const char *msg, ...)
{
    check(level == LOG_INFO);
    messages.emplace_back(msg);
    std::puts(msg);
}

int main()
{
    check(obs_module_load() && callback);
    callback(OBS_FRONTEND_EVENT_RECORDING_STOPPED, context);
    for (int i = 0; i < 2; ++i) {
        callback(OBS_FRONTEND_EVENT_RECORDING_STARTED, context);
        callback(OBS_FRONTEND_EVENT_RECORDING_STARTED, context);
        callback(OBS_FRONTEND_EVENT_RECORDING_PAUSED, context);
        callback(OBS_FRONTEND_EVENT_RECORDING_UNPAUSED, context);
        callback(OBS_FRONTEND_EVENT_RECORDING_STOPPED, context);
        callback(OBS_FRONTEND_EVENT_RECORDING_STOPPED, context);
    }
    callback(OBS_FRONTEND_EVENT_EXIT, context);
    check(!callback);
    obs_module_unload();
    check(!callback);
    check(messages == std::vector<std::string>{
        "[obs-record-assistant] loaded",
        "[obs-record-assistant] recording started",
        "[obs-record-assistant] recording stopped",
        "[obs-record-assistant] recording started",
        "[obs-record-assistant] recording stopped",
        "[obs-record-assistant] unloaded"});
    // Also cover a module unloaded without a frontend exit event.
    check(obs_module_load() && callback);
    obs_module_unload();
    check(!callback);
}
