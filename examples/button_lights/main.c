#include "boppo.h"

static BoppoLights lights;

typedef struct {
    uint8_t upper;
    uint8_t lower;
} Channel;

typedef struct {
    Channel red;
    Channel green;
    Channel blue;
} ColorMixer;

static ColorMixer mixer;

static uint32_t rng_state = 0x12345678;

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
    *level = (*level + 1) % 5;
}

static uint8_t brightness(Channel channel)
{
    uint32_t level = channel.upper + channel.lower;

    return (255 * level * level + 32) / 64;
}

static BoppoRGB mix_color(void)
{
    return (BoppoRGB){
        .r = brightness(mixer.red),
        .g = brightness(mixer.green),
        .b = brightness(mixer.blue),
    };
}

static void set_button_lights(unsigned int button, unsigned int num_lights_on, BoppoRGB val) {
    for(unsigned int i = 0; i < 4; i++) {
        if(i < num_lights_on)
            lights[button][i] = val;
        else
            lights[button][i] = (BoppoRGB) {.r = 0, .b = 0, .g = 0};
    }
}

static void set_mixer_lights() {
    BoppoRGB mixed = mix_color();
    for(unsigned int i = 0; i < 4; i++) {
        lights[3][i] = mixed;
    }
}

static Channel random_channel(void)
{
    return (Channel){
        .upper = random_u8() % (5),
        .lower = random_u8() % (5),
    };
}

static void init_mixer(void)
{
    mixer = (ColorMixer){
        .red   = random_channel(),
        .green = random_channel(),
        .blue  = random_channel(),
    };
}

void _start(void) { 
    for(int i = 0; i < 10; i++) {
        for(int j = 0; j < 4; j++) {
            lights[i][j] = (BoppoRGB) {0};
        }
    }
    init_mixer();
    set_button_lights(0, mixer.red.upper, (BoppoRGB) {.r=255, .g = 0, .b = 0});
    set_button_lights(5, mixer.red.lower, (BoppoRGB) {.r=255, .g = 0, .b = 0});
    set_button_lights(1, mixer.blue.upper, (BoppoRGB) {.r=0, .g = 0, .b = 255});
    set_button_lights(6, mixer.blue.lower, (BoppoRGB) {.r=0, .g = 0, .b = 255});
    set_button_lights(2, mixer.green.upper, (BoppoRGB) {.r=0, .g = 255, .b = 0});
    set_button_lights(7, mixer.green.lower, (BoppoRGB) {.r=0, .g = 255, .b = 0});
    set_mixer_lights();
    boppo_set_and_flush_lights(lights);     
    for (;;) {
        BoppoEvent event = boppo_wait(-1);
        if (event.type == BOPPO_EXIT)
            return;
        if (event.type == BOPPO_BUTTON) {
            if(event.pressed) {
                switch(event.button) {
                    case 0:
                        increment(&mixer.red.upper);
                        set_button_lights(event.button, mixer.red.upper, (BoppoRGB) {.r=255, .g = 0, .b = 0});
                        break;
                    case 5:
                        increment(&mixer.red.lower);
                        set_button_lights(event.button, mixer.red.lower, (BoppoRGB) {.r=255, .g = 0, .b = 0});
                        break;
                    case 1:
                        increment(&mixer.blue.upper);
                        set_button_lights(event.button, mixer.blue.upper, (BoppoRGB) {.r=0, .g = 0, .b = 255});
                        break;
                    case 6:
                        increment(&mixer.blue.lower);
                        set_button_lights(event.button, mixer.blue.lower, (BoppoRGB) {.r=0, .g = 0, .b = 255});
                        break;
                    case 2:
                        increment(&mixer.green.upper);
                        set_button_lights(event.button, mixer.green.upper, (BoppoRGB) {.r=0, .g = 255, .b = 0});
                        break;
                    case 7:
                        increment(&mixer.green.lower);
                        set_button_lights(event.button, mixer.green.lower, (BoppoRGB) {.r=0, .g = 255, .b = 0});
                        break;
                    default:
                        break;

                }
            }
        }
        set_mixer_lights();
        boppo_set_and_flush_lights(lights);     
    }
}
