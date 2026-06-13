#include <pebble.h>
#include "qr.h"

GBitmap *qr_bitmap_create(const char *text, uint8_t module_size) {
    APP_LOG(APP_LOG_LEVEL_DEBUG, "Generating QR for: %s", text);
    uint8_t *qrcode = malloc(qrcodegen_BUFFER_LEN_MAX);
    uint8_t *temp = malloc(qrcodegen_BUFFER_LEN_MAX);

    if (!qrcode || !temp) {
        APP_LOG(APP_LOG_LEVEL_ERROR, "Failed to allocate QR buffers");
        free(qrcode);
        free(temp);
        return NULL;
    }

    if (!qrcodegen_encodeText(
            text,
            temp,
            qrcode,
            qrcodegen_Ecc_LOW,
            qrcodegen_VERSION_MIN,
            qrcodegen_VERSION_MAX,
            qrcodegen_Mask_AUTO,
            true)) {
        free(qrcode);
        free(temp);
        return NULL;
    }

    const int qr_size = qrcodegen_getSize(qrcode);
    const int quiet_zone = 4;

    const int width_unaligned =
        (qr_size + quiet_zone * 2) * module_size;
    const int height = width_unaligned;

#if defined(PBL_COLOR)
    const int width = width_unaligned;
    GBitmap *bitmap = gbitmap_create_blank(
        GSize(width, height),
        GBitmapFormat8Bit);

    if (!bitmap) {
        APP_LOG(APP_LOG_LEVEL_ERROR, "Failed to create 8-bit bitmap");
        free(qrcode);
        free(temp);
        return NULL;
    }

    uint8_t *data = gbitmap_get_data(bitmap);
    const int stride = gbitmap_get_bytes_per_row(bitmap);

    memset(data, GColorWhite.argb, stride * height);

    for (int y = 0; y < qr_size; y++) {
        for (int x = 0; x < qr_size; x++) {
            if (!qrcodegen_getModule(qrcode, x, y)) {
                continue;
            }

            int sx = (x + quiet_zone) * module_size;
            int sy = (y + quiet_zone) * module_size;

            for (int py = 0; py < module_size; py++) {
                uint8_t *row = data + (sy + py) * stride + sx;

                for (int px = 0; px < module_size; px++) {
                    row[px] = GColorBlack.argb;
                }
            }
        }
    }

#else

    // Align width to 32 bits to avoid skewing on some platforms
    const int width = ((width_unaligned + 31) / 32) * 32;

    GBitmap *bitmap = gbitmap_create_blank(
        GSize(width, height),
        GBitmapFormat1Bit);

    if (!bitmap) {
        APP_LOG(APP_LOG_LEVEL_ERROR, "Failed to create 1-bit bitmap");
        free(qrcode);
        free(temp);
        return NULL;
    }

    uint8_t *data = gbitmap_get_data(bitmap);
    const int stride = gbitmap_get_bytes_per_row(bitmap);

    memset(data, 0xFF, stride * height);

    for (int y = 0; y < qr_size; y++) {
        for (int x = 0; x < qr_size; x++) {
            if (!qrcodegen_getModule(qrcode, x, y)) {
                continue;
            }

            int sx = (x + quiet_zone) * module_size + (width - width_unaligned) / 2;
            int sy = (y + quiet_zone) * module_size;

            for (int py = 0; py < module_size; py++) {
                for (int px = 0; px < module_size; px++) {
                    int bx = sx + px;
                    int by = sy + py;

                    uint8_t *byte =
                        &data[by * stride + (bx >> 3)];

                    // Pebble 1-bit is LSB-first: bit 0 is the leftmost pixel
                    *byte &= ~(1 << (bx & 7));
                }
            }
        }
    }

#endif

    APP_LOG(APP_LOG_LEVEL_DEBUG, "Bitmap created: %dx%d", width, height);

    free(qrcode);
    free(temp);

    return bitmap;
}