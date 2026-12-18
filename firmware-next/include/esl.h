#ifndef OPENESL_CORE_H
#define OPENESL_CORE_H
/* Independent application implementation. No legacy firmware bytes. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
enum { ESL_W=212, ESL_H=104, ESL_PLANE=2756, ESL_FRAME=5512,
       ESL_CLOCK=1, ESL_LABEL=2, ESL_IMAGE=3, ESL_CAP_IMAGE=4, ESL_RED=8, ESL_BATTERY=16 };
typedef enum { ESL_OK=0, ESL_BAD=1, ESL_STATE=2, ESL_TIMEOUT=3, ESL_IO=4 } esl_status;
typedef struct { uint8_t bytes[10]; uint8_t len; } esl_reply;
typedef struct { uint16_t before_mv, min_mv, samples; uint8_t bars; bool timeout; } esl_battery;
/* Start must be nonblocking and must not synchronously call esl_complete.
   Frame pointer remains valid until complete. Platform must complete even on
   timeout/failure and must stop reading frame BEFORE reporting completion.
   All calls serialized on one application task, not from an interrupt. */
typedef bool (*esl_display_fn)(void *ctx, const uint8_t *frame, uint16_t length);
typedef bool (*esl_temperature_fn)(void *ctx, int8_t *temperature);
typedef struct {
    void *ctx; esl_display_fn display; esl_temperature_fn temperature;
    uint8_t flags; /* only advertise implemented, verified capabilities */
} esl_hal;
typedef struct {
    esl_hal hal;
    uint8_t frame[ESL_FRAME];
    uint32_t base_epoch, base_uptime, last_shown, refresh_at, upload_at, render_epoch, render_uptime;
    esl_battery battery;
    uint16_t received, expected;
    uint8_t mode, target_mode, pending; /* 0 idle; 1 sync; 2 frame; 3 periodic */
    bool synced, clock_record, upload, battery_valid;
    int8_t render_temp, last_temp;
} esl;
void esl_init(esl *s, esl_hal hal);
esl_reply esl_request(esl *s, const uint8_t *data, size_t length, uint32_t uptime_s);
esl_reply esl_complete(esl *s, esl_status result, const esl_battery *battery, uint32_t uptime_s);
void esl_tick(esl *s, uint32_t uptime_s);
void esl_disconnect(esl *s);
uint32_t esl_crc32(const uint8_t *data, size_t length);
uint32_t esl_next_refresh(uint32_t epoch);
void esl_clock_frame(uint8_t frame[ESL_FRAME], uint32_t epoch, int8_t temperature, bool red);
#endif
