#include "boppo.h"

#define NUM_COLOR_LEVELS 6

__attribute__((import_module("wasi_snapshot_preview1"), import_name("random_get")))
extern int32_t random_get(void *buf, size_t len);

__attribute__((import_module("wasi_snapshot_preview1"),
               import_name("clock_time_get")))
extern int32_t clock_time_get(uint32_t clock_id,
                              uint64_t precision,
                              uint64_t *timestamp);

enum {STATE_INTRO, STATE_PLAYING};

static BoppoLights lights;

typedef struct {
    uint8_t red_level;
    uint8_t green_level;
    uint8_t blue_level;
} ColorLevel;

static ColorLevel active_mixer;
static ColorLevel target_mixer;

static uint32_t rng_state = 0x12345678;
static unsigned int state = STATE_INTRO;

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

static int colors_match(void)
{
    return active_mixer.red_level == target_mixer.red_level &&
           active_mixer.green_level == target_mixer.green_level &&
           active_mixer.blue_level == target_mixer.blue_level;
}

static uint64_t millis(void)
{
    uint64_t ns = 0;

    if (clock_time_get(1, 1000000, &ns) != 0)
        return 0;

    return ns / 1000000ULL;
}

static void play_intro_sound(void)
{
    static const char sound[] =
        "{\"i\": \"controller\", \"sound\": \"assets/intro.qoa\"," 
        "\"id\": 0, \"speed\": 1.0, \"volume\": 1.0, \"paused\": false}";
    boppo_play_sound_instruction(sound, sizeof sound - 1);
}

static void stop_intro_sound(void)
{
    boppo_set_sound_controller_parameter(0,0,0);
}

static void play_match_sound(void)
{
    static const char sound[] =
        "{\"i\":\"repeat\",\"times\":2,\"sound\":"
        "{\"i\":\"speed\",\"multiplier\":5.0,\"sound\":\"assets/add.qoa\"}}";
    boppo_play_sound_instruction(sound, sizeof sound - 1);
}

static void increment(uint8_t *level)
{
    if (*level < 5) {
        static const char sound[] = "\"assets/add.qoa\"";
        *level = (*level + 1);
        boppo_play_sound_instruction(sound, sizeof sound - 1);
    }
}

static void decrement(uint8_t *level)
{
    if (*level > 0) {
        static const char sound[] = "\"assets/subtract.qoa\"";
        *level = (*level - 1);
        boppo_play_sound_instruction(sound, sizeof sound - 1);
    }
}

static uint8_t brightness(uint8_t level)
{
    const uint32_t max_squared = (NUM_COLOR_LEVELS - 1) * (NUM_COLOR_LEVELS - 1); 
    return (255 * level * level + max_squared / 2) / max_squared;
}

static BoppoRGB mix_color(const ColorLevel* mixer)
{
    return (BoppoRGB){
        .r = brightness(mixer->red_level),
        .g = brightness(mixer->green_level),
        .b = brightness(mixer->blue_level),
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

static void set_level_lights(uint8_t button, uint8_t level, BoppoRGB color)
{
    uint8_t index = level < 3 ? button + 5 : button;

    BoppoRGB dim = {
        .r = color.r ? 80 : 0,
        .g = color.g ? 80 : 0,
        .b = color.b ? 80 : 0,
    };

    for (int i = 0; i < 4; i++) {
        lights[button][i] = dim;
        lights[button + 5][i] = dim;
    }

    switch (level % 3) {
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
    set_level_lights(0, active_mixer.red_level,   (BoppoRGB){255, 0, 0});
    set_level_lights(1, active_mixer.green_level, (BoppoRGB){0, 255, 0});
    set_level_lights(2, active_mixer.blue_level,  (BoppoRGB){0, 0, 255});
}

static void set_equal_light() {
    BoppoRGB val = (BoppoRGB){.r=255,.g=0,.b=0};
    if(colors_match()) {
        val = (BoppoRGB) {.r=0,.g=255,.b=0};
        play_match_sound();
    }
    for(int i = 0; i < 4; i++)
        lights[9][i] = val;
}

static uint8_t random_channel(void)
{
    return random_u8() % (NUM_COLOR_LEVELS);
}

static void set_lights(void) {
    set_all_button_lights();
    set_active_mixer_light();
    set_target_mixer_light();
    set_equal_light();
    for (int i = 0; i < 4; i++)
        lights[4][i] = (BoppoRGB) {.r=  239, .g=191, .b=4};
    boppo_set_and_flush_lights(lights);  
}

static void init_play(void) {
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
        target_mixer = (ColorLevel){
            .red_level   = random_channel(),
            .green_level = random_channel(),
            .blue_level  = random_channel(),
        };
        active_mixer = (ColorLevel) {
            .red_level   = 0,
            .green_level = 0,
            .blue_level  = 0,
        };
    #endif 
}

void _start(void) { 
    seed_rng();
    state = STATE_INTRO;
    play_intro_sound();
    uint64_t start_intro_time = millis();
    for (;;) {
        if (state == STATE_INTRO) {
            uint64_t current_time = millis();
            uint64_t elapsed = current_time - start_intro_time;
            BoppoEvent event = boppo_wait(1);
            if (event.type == BOPPO_EXIT)
                return;
                    
            if (event.type == BOPPO_BUTTON) {
                if(event.pressed) {
                    stop_intro_sound();
                }
            }
            if (event.type == BOPPO_FINISHED_AUDIO) {
                if(event.audio_id == 0) {
                    state = STATE_PLAYING;
                    init_play();
                    set_lights();   
                }
            } else {
                if(elapsed >= 6000) {
                    uint8_t val = ((elapsed - 6000) / 250) % 2 ? 0 : 255;
                    for(int i = 0; i < 4; i++) {
                        lights[0][i] = (BoppoRGB) {.r=255,.g=0,.b=0};
                        lights[1][i] = (BoppoRGB) {.r=0,.g=255,.b=0};
                        lights[2][i] = (BoppoRGB) {.r=0,.g=0,.b=255};
                        lights[5][i] = (BoppoRGB) {.r=val,.g=0,.b=0};
                        lights[6][i] = (BoppoRGB) {.r=0,.g=val,.b=0};
                        lights[7][i] = (BoppoRGB) {.r=0,.g=0,.b=val};
                    }
                } else if(elapsed >= 4500) {
                    uint8_t val = ((elapsed - 4500) / 250) % 2 ? 0 : 255;
                    for(int i = 0; i < 4; i++) {
                        lights[0][i] = (BoppoRGB) {.r=val,.g=0,.b=0};
                        lights[1][i] = (BoppoRGB) {.r=0,.g=val,.b=0};
                        lights[2][i] = (BoppoRGB) {.r=0,.g=0,.b=val};
                        lights[5][i] = (BoppoRGB) {.r=255,.g=0,.b=0};
                        lights[6][i] = (BoppoRGB) {.r=0,.g=255,.b=0};
                        lights[7][i] = (BoppoRGB) {.r=0,.g=0,.b=255};
                    }
                } else if(elapsed >= 2500) {
                    for(int i = 0; i < 4; i++) {
                        lights[2][i] = (BoppoRGB) {.r=0,.g=0,.b=255};
                        lights[7][i] = (BoppoRGB) {.r=0,.g=0,.b=255};
                    }
                } else if(elapsed >= 2000) {
                    for(int i = 0; i < 4; i++) {
                        lights[1][i] = (BoppoRGB) {.r=0,.g=255,.b=0};
                        lights[6][i] = (BoppoRGB) {.r=0,.g=255,.b=0};
                    }
                } else if(elapsed >= 1500) {
                    for(int i = 0; i < 4; i++) {
                        lights[0][i] = (BoppoRGB) {.r=255,.g=0,.b=0};
                        lights[5][i] = (BoppoRGB) {.r=255,.g=0,.b=0};
                    }
                } 
                boppo_set_and_flush_lights(lights);  
            }
        } 
        if (state == STATE_PLAYING) {
            BoppoEvent event = boppo_wait(-1);
            if (event.type == BOPPO_EXIT)
                return;
            if (event.type == BOPPO_BUTTON) {
                if(event.pressed) {
                    switch(event.button) {
                        case 0:
                            increment(&active_mixer.red_level);
                            break;
                        case 5:
                            decrement(&active_mixer.red_level);
                            break;
                        case 1:
                            increment(&active_mixer.green_level);
                            break;
                        case 6:
                            decrement(&active_mixer.green_level);
                            break;
                        case 2:
                            increment(&active_mixer.blue_level);
                            break;
                        case 7:
                            decrement(&active_mixer.blue_level);
                            break;
                        case 4:
                            active_mixer = target_mixer;
                            break;
                        case 9:
                            init_play();
                            break;
                        default:
                            break;

                    }
                }
            }
            set_lights();   
        }
    }
}
