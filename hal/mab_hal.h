#ifndef MAB_HAL_H
#define MAB_HAL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "mab/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAB_DISP_W 240u
#define MAB_DISP_H 240u
#define MAB_DEFAULT_SAMPLE_RATE 44118u

typedef void (*mab_audio_cb_t)(float *out_lr, uint32_t frames, void *user);

typedef enum {
    MAB_EVT_NONE = 0,
    MAB_EVT_BTN_DOWN,
    MAB_EVT_BTN_UP,
    MAB_EVT_KEY_DOWN,
    MAB_EVT_KEY_UP,
    MAB_EVT_ENC_DELTA
} mab_event_type_t;

typedef struct {
    mab_event_type_t type;
    uint16_t         code;
    int16_t          value;
    uint32_t         time_us;
} mab_input_event_t;

typedef enum {
    MAB_MIDI_USB = 0,
    MAB_MIDI_TRS = 1
} mab_midi_port_t;

/* Audio */
uint32_t mab_hal_audio_sample_rate(void);
bool     mab_hal_audio_start(mab_audio_cb_t cb, uint32_t sample_rate, uint32_t block_frames, void *user);
void     mab_hal_audio_stop(void);

/* Display */
uint16_t *mab_hal_display_framebuffer(void);
void      mab_hal_display_flush_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h);

/* Input & LEDs */
bool mab_hal_input_poll(mab_input_event_t *out_evt);
void mab_hal_led_set_level(uint16_t id, uint8_t level);

/* MIDI */
size_t mab_hal_midi_send(mab_midi_port_t port, const uint8_t *data, size_t len);
size_t mab_hal_midi_recv(mab_midi_port_t port, uint8_t *dst, size_t max_len);

/* Persistent Flash A/B storage */
size_t mab_hal_storage_sector_size(void);
size_t mab_hal_storage_slot_count(void);
bool   mab_hal_storage_read(uint32_t slot, uint32_t offset, void *dst, size_t len);
bool   mab_hal_storage_erase_slot(uint32_t slot);
bool   mab_hal_storage_write(uint32_t slot, uint32_t offset, const void *src, size_t len);

/* Time & Diagnostics */
uint32_t mab_hal_time_us(void);
uint32_t mab_hal_cycles_now(void);
uint8_t  mab_hal_cpu_load_pct(void);

#ifdef __cplusplus
}
#endif

#endif /* MAB_HAL_H */
