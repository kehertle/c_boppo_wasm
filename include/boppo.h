#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// Order of buttons as defined in https://docs.rs/boppo_core/latest/boppo_core/struct.Lights.html#ordering
enum { BOPPO_BUTTON_TOP, BOPPO_BUTTON_LEFT, BOPPO_BUTTON_RIGHT, BOPPO_BUTTON_BOTTOM };
typedef struct { uint8_t r, g, b; } BoppoRGB;
typedef BoppoRGB BoppoLights[10][4];
_Static_assert(sizeof(BoppoLights) == 120, "Invalid RGB layout");

enum { BOPPO_EXIT, BOPPO_BUTTON, BOPPO_FINISHED_AUDIO, BOPPO_TIMEOUT };
enum { BOPPO_STOP, BOPPO_PAUSE, BOPPO_VOLUME, BOPPO_SPEED };
enum {
    BOPPO_NOT_FOUND = -1, BOPPO_PERMISSION_DENIED = -2,
    BOPPO_INVALID_PATH = -3, BOPPO_INVALID_PARAMETER = -4, BOPPO_UNKNOWN = -255
};

#define BOPPO_IMPORT(name) __attribute__((import_module("host"), import_name(#name))) name
uint64_t BOPPO_IMPORT(boppo_poll)(int32_t timeout_ms);
void BOPPO_IMPORT(boppo_set_and_flush_lights)(const void *rgb);
int32_t BOPPO_IMPORT(boppo_execute_command)(const char *cmd, size_t length);
int32_t BOPPO_IMPORT(boppo_play_sound_instruction)(const char *json, size_t length);
int32_t BOPPO_IMPORT(boppo_set_sound_controller_parameter)(uint64_t id, int32_t param, float value);
void BOPPO_IMPORT(boppo_stop_all_sounds)(void);
#undef BOPPO_IMPORT

typedef struct {
    uint8_t type, button;
    bool pressed;
    uint16_t held;
    uint64_t audio_id;
} BoppoEvent;

// Wait forever with -1, or poll without blocking with 0.
static inline BoppoEvent boppo_wait(int32_t timeout_ms) {
    uint64_t raw = boppo_poll(timeout_ms);
    uint16_t buttons = raw >> 48;
    return (BoppoEvent){
        .type = raw & 0xff,
        .button = buttons & 15,
        .pressed = (buttons >> 14) & 1,
        .held = (buttons >> 4) & 0x3ff,
        .audio_id = raw >> 8
    };
}
