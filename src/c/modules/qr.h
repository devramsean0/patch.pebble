#pragma once
#include <pebble.h>
#include "../ThirdParty/qr-code-generator/qrcodegen.h"

GBitmap *qr_bitmap_create(const char *text, uint8_t module_size);