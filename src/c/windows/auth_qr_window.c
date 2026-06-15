#include "auth_qr_window.h"

static Window *s_window;
static BitmapLayer *s_bitmap_layer;
static GBitmap *s_qr_bitmap;
static char s_url[256];

static void window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  // Create the bitmap layer to fill the entire screen
  s_bitmap_layer = bitmap_layer_create(bounds);
  if (!s_bitmap_layer) {
      APP_LOG(APP_LOG_LEVEL_ERROR, "Failed to create bitmap layer");
      return;
  }
  layer_add_child(window_layer, bitmap_layer_get_layer(s_bitmap_layer));
  
  // Create the QR code bitmap
  s_qr_bitmap = qr_bitmap_create(
    s_url,
    4
  );

  if (s_qr_bitmap) {
      // Set the bitmap and center it
      bitmap_layer_set_bitmap(s_bitmap_layer, s_qr_bitmap);
      bitmap_layer_set_alignment(s_bitmap_layer, GAlignCenter);
  } else {
      APP_LOG(APP_LOG_LEVEL_ERROR, "QR bitmap is NULL");
  }
}

static void window_unload(Window *window) {
  bitmap_layer_destroy(s_bitmap_layer);
  gbitmap_destroy(s_qr_bitmap);
}

void auth_qr_window_push(const char *url) {
    snprintf(s_url, sizeof(s_url), "%s", url);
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