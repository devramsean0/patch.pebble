#include "main_window.h"

static Window *s_window;

static void window_load(Window *window) {
    auth_qr_window_push();
}

static void window_unload(Window *window) {
}

void main_window_push(void) {
    if(!s_window) {
        s_window = window_create();
        if (!s_window) {
            APP_LOG(APP_LOG_LEVEL_ERROR, "Failed to create window");
            return;
        }
        window_set_window_handlers(s_window, (WindowHandlers) {
        .load = window_load,
        .unload = window_unload,
        });
    }
    window_stack_push(s_window, true);
    APP_LOG(APP_LOG_LEVEL_DEBUG, "Main window pushed");
}