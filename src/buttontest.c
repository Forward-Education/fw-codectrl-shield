// CodeCTRL V2 bench test: reads the seven button pads directly and shows them on the
// screen, with no micro:bit needed. Built only for the codectrl-v2-buttons target.

#include "jdsimple.h"

#ifdef SHOW_BUTTON_TEST

// same order and pins as jdcontrols.c for CODECTRL_V2
static const uint8_t testPins[] = {
    PF_1,  // LEFT (U9)
    PF_0,  // UP (U11)
    PC_15, // RIGHT (U12)
    PC_14, // DOWN (U10)
    PF_6,  // A (U7)
    PF_7,  // B (U8)
    PB_15, // MENU (U13, Start)
};
#define NUM_TEST_PINS sizeof(testPins)

// colour index used for each button when it is pressed
static const uint8_t pressedColour[NUM_TEST_PINS] = {2, 4, 5, 7, 8, 10, 1};

static const uint32_t testPalette[16] = {
    0x000000, // 0 black
    0xffffff, // 1 white (Menu)
    0xff2121, // 2 red (Left)
    0x404040, // 3 dark grey (not pressed)
    0xff8135, // 4 orange (Up)
    0xfff609, // 5 yellow (Right)
    0x202020, // 6 very dark grey (not yet seen)
    0x78dc52, // 7 green (Down)
    0x003fad, // 8 blue (A)
    0, 0x8e2ec4, // 10 purple (B)
    0, 0, 0, 0, 0,
};

// one screen column of up to 120 pixels, 4 bits each
static uint32_t column[120 / 8];

// fill a rectangle in 160x120 screen coordinates; h must be a multiple of 8
static void fill_rect(int x, int y, int w, int h, uint8_t colour) {
    memset(column, colour * 0x11, h / 2);
    screen_start_pixels(x, y, w, h);
    for (int i = 0; i < w; ++i)
        screen_send_indexed(column, h / 8);
}

#define BOX_W 18
#define BOX_GAP 4
#define BOX_X0 ((160 - NUM_TEST_PINS * BOX_W - (NUM_TEST_PINS - 1) * BOX_GAP) / 2)
#define BOX_Y 32
#define BOX_H 40
#define SEEN_Y 80
#define SEEN_H 8

void button_test(void) {
    bool last[NUM_TEST_PINS], seen[NUM_TEST_PINS];

    for (int i = 0; i < NUM_TEST_PINS; ++i) {
        pin_setup_input(testPins[i], 1);
        last[i] = false;
        seen[i] = false;
    }

    screen_send_palette(testPalette);
    screen_set_backlight(255);
    fill_rect(0, 0, 160, 120, 0);
    for (int i = 0; i < NUM_TEST_PINS; ++i) {
        int x = BOX_X0 + i * (BOX_W + BOX_GAP);
        fill_rect(x, BOX_Y, BOX_W, BOX_H, 3);
        fill_rect(x, SEEN_Y, BOX_W, SEEN_H, 6);
    }

    while (1) {
        for (int i = 0; i < NUM_TEST_PINS; ++i) {
            bool down = pin_get(testPins[i]) == 0;
            if (down == last[i])
                continue;
            last[i] = down;
            int x = BOX_X0 + i * (BOX_W + BOX_GAP);
            fill_rect(x, BOX_Y, BOX_W, BOX_H, down ? pressedColour[i] : 3);
            if (down && !seen[i]) {
                seen[i] = true;
                fill_rect(x, SEEN_Y, BOX_W, SEEN_H, pressedColour[i]);
            }
        }
        led_set(last[5]); // LOG2 / PB14 follows the B button, for a scope or meter
    }
}

#endif
