#include "boppo.h"

__attribute__((import_module("wasi_snapshot_preview1"), import_name("random_get")))
extern int32_t random_get(void *buf, size_t len);

static BoppoLights lights;

typedef struct {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} ColorMixer;

static ColorMixer active_mixer;
static ColorMixer target_mixer;

static uint32_t rng_state = 0x12345678;

static void seed_rng(void)
{
    uint32_t seed = 0;
    if (random_get(&seed, sizeof seed) == 0 && seed != 0)
        rng_state = seed;
}

static inline uint8_t random_u8(void)
{
    uint32_t x = rng_state;

    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;

    rng_state = x;

    return (uint8_t)(x >> 24);
}

static void increment(uint8_t *level)
{
    if(*level < 5)
        *level = (*level + 1);
}

static void decrement(uint8_t *level)
{
    if(*level > 0)
        *level = (*level - 1);
}

static uint8_t brightness(uint8_t channel)
{
    uint32_t level = channel;
    const uint32_t max_squared = 25; //num levels - 1 * num levels - 1
    return (255 * level * level + max_squared / 2) / max_squared;
}

static BoppoRGB mix_color(const ColorMixer* mixer)
{
    return (BoppoRGB){
        .r = brightness(mixer->red),
        .g = brightness(mixer->green),
        .b = brightness(mixer->blue),
    };
}

static void set_active_mixer_light() {
    BoppoRGB mixed = mix_color(&active_mixer);
    for(int i = 0; i < 4; i++) {
        lights[3][i] = mixed;
    }
}

static void set_target_mixer_light() {
    BoppoRGB mixed = mix_color(&target_mixer);
    for(int i = 0; i < 4; i++) {
        lights[8][i] = mixed;
    }
}

static void set_channel_lights(uint8_t button, uint8_t channel, BoppoRGB color)
{
    uint8_t index = channel < 3 ? button + 5 : button;

    BoppoRGB dim = {
        .r = color.r ? 80 : 0,
        .g = color.g ? 80 : 0,
        .b = color.b ? 80 : 0,
    };

    for (int i = 0; i < 4; i++) {
        lights[button][i] = dim;
        lights[button + 5][i] = dim;
    }

    switch (channel % 3) {
        case 0:
            lights[index][BOPPO_BUTTON_BOTTOM] = color;
            break;
        case 1:
            lights[index][BOPPO_BUTTON_LEFT] = color;
            lights[index][BOPPO_BUTTON_RIGHT] = color;
            break;
        case 2:
            lights[index][BOPPO_BUTTON_TOP] = color;
            break;
    }
}

static void set_all_button_lights(void)
{
    set_channel_lights(0, active_mixer.red,   (BoppoRGB){255, 0, 0});
    set_channel_lights(1, active_mixer.green, (BoppoRGB){0, 255, 0});
    set_channel_lights(2, active_mixer.blue,  (BoppoRGB){0, 0, 255});
}

static void set_equal_light() {
    BoppoRGB val = (BoppoRGB){.r=255,.g=0,.b=0};
    if(active_mixer.red == target_mixer.red &&
        active_mixer.green == target_mixer.green &&
        active_mixer.blue == target_mixer.blue) {
            val = (BoppoRGB) {.r=0,.g=255,.b=0};
        }
        for(int i = 0; i < 4; i++)
            lights[9][i] = val;
}

static uint8_t random_channel(void)
{
    // wrap at six. 0 - 5 inclusive button levels.
    return random_u8() % (6);
}

void init(void) {
    for(int i = 0; i < 10; i++) {
        for(int j = 0; j < 4; j++) {
            lights[i][j] = (BoppoRGB) {0};
        }
    }
    #ifdef TEST
        target_mixer = (ColorMixer){
            .red   = 3,
            .green = 0,
            .blue  = 0,
        };
        active_mixer = (ColorMixer) {
            .red   = 0,
            .green = 0,
            .blue  = 0,
        };
    #else
        target_mixer = (ColorMixer){
            .red   = random_channel(),
            .green = random_channel(),
            .blue  = random_channel(),
        };
        active_mixer = (ColorMixer) {
            .red   = random_channel(),
            .green = random_channel(),
            .blue  = random_channel(),
        };
    #endif
        set_all_button_lights();
        set_active_mixer_light();
        set_target_mixer_light();
        set_equal_light();
        boppo_set_and_flush_lights(lights);   
}

void _start(void) { 
    seed_rng();
    init();
    for (;;) {
        BoppoEvent event = boppo_wait(-1);
        if (event.type == BOPPO_EXIT)
            return;
        if (event.type == BOPPO_BUTTON) {
            if(event.pressed) {
                switch(event.button) {
                    case 0:
                        increment(&active_mixer.red);
                        break;
                    case 5:
                        decrement(&active_mixer.red);
                        break;
                    case 1:
                        increment(&active_mixer.green);
                        break;
                    case 6:
                        decrement(&active_mixer.green);
                        break;
                    case 2:
                        increment(&active_mixer.blue);
                        break;
                    case 7:
                        decrement(&active_mixer.blue);
                        break;
                    case 4:
                        active_mixer = target_mixer;
                        break;
                    case 9:
                        init();
                        set_target_mixer_light();
                        break;
                    default:
                        break;

                }
            }
        }
        set_all_button_lights();
        set_active_mixer_light();
        set_equal_light();
        boppo_set_and_flush_lights(lights);     
    }
}
