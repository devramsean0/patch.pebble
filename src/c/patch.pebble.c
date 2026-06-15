#include <pebble.h>

#include "windows/main_window.h"
#include "windows/auth_qr_window.h"
// ...existing code...
  Tuple *url_tuple = dict_find(iterator, MESSAGE_KEY_AUTH_COMPLETE_URL);
  if (url_tuple) {
    auth_qr_window_push(url_tuple->value->cstring);
  }
}

static void init() {
  main_window_push();

  // Register AppMessage handlers
  app_message_register_inbox_received(inbox_received_handler);
  
  // Open AppMessage with sensible buffer sizes
  const int inbox_size = 512;
  const int outbox_size = 64;
  app_message_open(inbox_size, outbox_size);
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