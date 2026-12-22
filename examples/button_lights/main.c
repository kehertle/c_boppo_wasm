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
    *level = (*level + 1) % 5;
}

static uint8_t brightness(Channel channel)
{
    uint32_t level = channel.upper + channel.lower;

    return (255 * level * level + 32) / 64;
}

static BoppoRGB mix_color(const ColorMixer* mixer)
{
    return (BoppoRGB){
        .r = brightness(mixer->red),
        .g = brightness(mixer->green),
        .b = brightness(mixer->blue),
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

static void set_all_button_lights() {
    set_button_lights(0, active_mixer.red.upper, (BoppoRGB) {.r=255, .g = 0, .b = 0});
    set_button_lights(5, active_mixer.red.lower, (BoppoRGB) {.r=255, .g = 0, .b = 0});
    set_button_lights(1, active_mixer.green.upper, (BoppoRGB) {.r=0, .g = 255, .b = 0});
    set_button_lights(6, active_mixer.green.lower, (BoppoRGB) {.r=0, .g = 255, .b = 0});
    set_button_lights(2, active_mixer.blue.upper, (BoppoRGB) {.r=0, .g = 0, .b = 255});
    set_button_lights(7, active_mixer.blue.lower, (BoppoRGB) {.r=0, .g = 0, .b = 255});
}

static void set_equal_light() {
    BoppoRGB val = (BoppoRGB){.r=255,.g=0,.b=0};
    if(active_mixer.red.upper == target_mixer.red.upper &&
        active_mixer.red.lower == target_mixer.red.lower &&
        active_mixer.green.upper == target_mixer.green.upper &&
        active_mixer.green.lower == target_mixer.green.lower &&
        active_mixer.blue.upper == target_mixer.blue.upper &&
        active_mixer.blue.lower == target_mixer.blue.lower) {
            val = (BoppoRGB) {.r=0,.g=255,.b=0};
        }
        for(int i = 0; i < 4; i++)
            lights[9][i] = val;
}

static Channel random_channel(void)
{
    return (Channel){
        .upper = random_u8() % (5),
        .lower = random_u8() % (5),
    };
}

#ifdef TEST
static Channel fixed_channel(void)
{
    return (Channel){
        .upper = 3,
        .lower = 3,
    };
}

static Channel zero_channel(void)
{
    return (Channel){
        .upper = 0,
        .lower = 0,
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
            .red   = fixed_channel(),
            .green = zero_channel(),
            .blue  = zero_channel(),
        };
    #else
        target_mixer = (ColorMixer){
            .red   = random_channel(),
            .green = random_channel(),
            .blue  = random_channel(),
        };
    #endif
        active_mixer = (ColorMixer) {
            .red   = random_channel(),
            .green = random_channel(),
            .blue  = random_channel(),
        };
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
                        increment(&active_mixer.red.upper);
                        break;
                    case 5:
                        increment(&active_mixer.red.lower);
                        break;
                    case 1:
                        increment(&active_mixer.green.upper);
                        break;
                    case 6:
                        increment(&active_mixer.green.lower);
                        break;
                    case 2:
                        increment(&active_mixer.blue.upper);
                        break;
                    case 7:
                        increment(&active_mixer.blue.lower);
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
