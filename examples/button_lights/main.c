#include "boppo.h"

static BoppoLights lights;

typedef struct {
    uint8_t state;
} Channel;

typedef struct {
    Channel red;
    Channel green;
    Channel blue;
} ColorMixer;

static ColorMixer active_mixer;
static ColorMixer target_mixer;

static uint32_t rng_state = 0x12345678;

__attribute__((import_module("wasi_snapshot_preview1"), import_name("random_get")))
extern int32_t random_get(void *buf, size_t len);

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

static uint8_t brightness(Channel channel)
{
    uint32_t level = channel.state;
    uint32_t max_squared = 25; //num levels - 1 * num levels - 1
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
    for(unsigned int i = 0; i < 4; i++) {
        lights[3][i] = mixed;
    }
}

static void set_target_mixer_light() {
    BoppoRGB mixed = mix_color(&target_mixer);
    for(unsigned int i = 0; i < 4; i++) {
        lights[8][i] = mixed;
    }
}

static void set_channel_lights(uint8_t button, Channel channel, BoppoRGB color)
{
    uint8_t index = channel.state < 3 ? button + 5 : button;

    BoppoRGB dim = {
        .r = color.r ? 80 : 0,
        .g = color.g ? 80 : 0,
        .b = color.b ? 80 : 0,
    };

    for (int i = 0; i < 4; i++) {
        lights[button][i] = dim;
        lights[button + 5][i] = dim;
    }

    switch (channel.state % 3) {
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
    if(active_mixer.red.state == target_mixer.red.state &&
        active_mixer.green.state == target_mixer.green.state &&
        active_mixer.blue.state == target_mixer.blue.state) {
            val = (BoppoRGB) {.r=0,.g=255,.b=0};
        }
        for(int i = 0; i < 4; i++)
            lights[9][i] = val;
}

static Channel random_channel(void)
{
    return (Channel){
        .state = random_u8() % (6),
    };
}

#ifdef TEST
static Channel fixed_channel(uint8_t chan)
{
    return (Channel){
        .state = chan
    };
}
#endif

void init(void) {
    for(int i = 0; i < 10; i++) {
            for(int j = 0; j < 4; j++) {
                lights[i][j] = (BoppoRGB) {0};
            }
        }
    #ifdef TEST
        target_mixer = (ColorMixer){
            .red   = fixed_channel(3),
            .green = fixed_channel(0),
            .blue  = fixed_channel(0),
        };
        active_mixer = (ColorMixer) {
            .red   = fixed_channel(0),
            .green = fixed_channel(0),
            .blue  = fixed_channel(0),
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
                        increment(&active_mixer.red.state);
                        break;
                    case 5:
                        decrement(&active_mixer.red.state);
                        break;
                    case 1:
                        increment(&active_mixer.green.state);
                        break;
                    case 6:
                        decrement(&active_mixer.green.state);
                        break;
                    case 2:
                        increment(&active_mixer.blue.state);
                        break;
                    case 7:
                        decrement(&active_mixer.blue.state);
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
