#include <pebble.h>

#include "windows/main_window.h"

static void init() {
  main_window_push();
}

static void deinit() {
}

int main() {
  APP_LOG(APP_LOG_LEVEL_DEBUG, "App started");
  APP_LOG(APP_LOG_LEVEL_DEBUG, "Heap: %d bytes available", (int)heap_bytes_free());
  init();
  APP_LOG(APP_LOG_LEVEL_DEBUG, "Event loop starting");
  app_event_loop();
  APP_LOG(APP_LOG_LEVEL_DEBUG, "App exiting");
  deinit();
}