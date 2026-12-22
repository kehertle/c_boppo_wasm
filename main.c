#include "boppo.h"

static BoppoLights lights;

static void draw(uint16_t held) {
    for (unsigned i = 0; i < 10; ++i) {
        BoppoRGB color = (held & (1u << i))
            ? (BoppoRGB){0, 180, 100}
            : (BoppoRGB){0, 0, 12};
        for (unsigned j = 0; j < 4; ++j)
            lights[i][j] = color;
    }
    boppo_set_and_flush_lights(lights);
}

void _start(void) {
    draw(0);
    for (;;) {
        BoppoEvent event = boppo_wait(-1);
        if (event.type == BOPPO_EXIT)
            return;
        if (event.type == BOPPO_BUTTON)
            draw(event.held);
    }
}
