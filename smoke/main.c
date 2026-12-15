// Boots a generated Game Boy program through mGBA's core API, as Provenance's
// bridge does, and checks video, audio, memory and save states.
#include <mgba/core/core.h>
#include <mgba/gb/core.h>
#include <mgba-util/audio-buffer.h>
#include <mgba-util/vfs.h>

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fail(int code, const char *what) {
    fprintf(stderr, "smoke: %s\n", what);
    exit(code);
}

#define ROM_SIZE 0x8000
static uint8_t rom[ROM_SIZE];

// The program starts a 440 Hz square wave on sound channel 2, sets the
// background palette so colour 0 is the darkest shade, then counts at $C000
// forever.
static void build_rom(void) {
    static const uint8_t entry[] = {0x00, 0xC3, 0x50, 0x01};  // nop; jp $0150
    memcpy(&rom[0x100], entry, sizeof entry);
    memcpy(&rom[0x134], "CORESMOKE", 9);
    rom[0x147] = 0x00;  // ROM only
    rom[0x148] = 0x00;  // 32 KiB
    rom[0x149] = 0x00;  // no cartridge RAM
    static const uint8_t program[] = {
        0xF3,                    // di
        0x3E, 0x80, 0xE0, 0x26,  // NR52: sound on
        0x3E, 0x77, 0xE0, 0x24,  // NR50: full volume both sides
        0x3E, 0xFF, 0xE0, 0x25,  // NR51: every channel to both sides
        0x3E, 0x80, 0xE0, 0x16,  // NR21: 50% duty
        0x3E, 0xF0, 0xE0, 0x17,  // NR22: volume 15, no envelope
        0x3E, 0xD6, 0xE0, 0x18,  // NR23: frequency 1750 (440 Hz), low bits
        0x3E, 0x86, 0xE0, 0x19,  // NR24: trigger, high bits
        0x3E, 0x03, 0xE0, 0x47,  // BGP: colour 0 = shade 3
        0x3E, 0x91, 0xE0, 0x40,  // LCDC: display and background on
        0x21, 0x00, 0xC0,        // ld hl,$C000
        0x34,                    // loop: inc (hl)
        0x18, 0xFD,              // jr loop
    };
    memcpy(&rom[0x150], program, sizeof program);
    uint8_t header = 0;
    for (size_t i = 0x134; i <= 0x14C; i++) header = header - rom[i] - 1;
    rom[0x14D] = header;
    uint16_t global = 0;
    for (size_t i = 0; i < ROM_SIZE; i++)
        if (i != 0x14E && i != 0x14F) global += rom[i];
    rom[0x14E] = global >> 8;
    rom[0x14F] = global & 0xFF;
}

#define MAX_WIDTH 256
#define MAX_HEIGHT 224
static mColor video[MAX_WIDTH * MAX_HEIGHT];

static size_t drain_audio(struct mCore *core, int16_t *low, int16_t *high) {
    struct mAudioBuffer *buffer = core->getAudioBuffer(core);
    if (!buffer) fail(10, "no audio buffer");
    int16_t samples[2048 * 2];
    size_t total = 0, frames;
    while ((frames = mAudioBufferRead(buffer, samples, 2048)) > 0) {
        for (size_t i = 0; i < frames * 2; i++) {
            if (samples[i] < *low) *low = samples[i];
            if (samples[i] > *high) *high = samples[i];
        }
        total += frames;
    }
    return total;
}

int main(void) {
    build_rom();

    struct mCore *core = GBCoreCreate();
    if (!core) fail(1, "GBCoreCreate failed");
    if (!core->init(core)) fail(2, "core init failed");
    mCoreInitConfig(core, NULL);

    unsigned width = 0, height = 0;
    core->baseVideoSize(core, &width, &height);
    if (!width || !height || width > MAX_WIDTH || height > MAX_HEIGHT) fail(3, "unexpected video size");
    for (size_t i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) video[i] = (mColor) 0x1234;
    core->setVideoBuffer(core, video, MAX_WIDTH);
    core->setAudioBufferSize(core, 2048);

    struct VFile *vf = VFileFromConstMemory(rom, sizeof rom);
    if (!vf || !core->loadROM(core, vf)) fail(4, "loadROM failed");
    core->reset(core);

    int16_t low = INT16_MAX, high = INT16_MIN;
    size_t samples = 0;
    for (int frame = 0; frame < 60; frame++) {
        core->runFrame(core);
        samples += drain_audio(core, &low, &high);
    }

    // The program counts at $C000, so the CPU ran.
    uint8_t first = (uint8_t) core->busRead8(core, 0xC000);
    core->runFrame(core);
    drain_audio(core, &low, &high);
    uint8_t second = (uint8_t) core->busRead8(core, 0xC000);
    if (first == second) fail(5, "the program did not run");

    // The frame was drawn over the fill value, mostly in colour 0, which the
    // palette makes shade 3. (Skipping the boot ROM leaves its logo tiles in VRAM.)
    core->currentVideoSize(core, &width, &height);
    mColor pixel = video[0];
    if (pixel == (mColor) 0x1234) fail(6, "no video was written");
    size_t background = 0;
    for (unsigned y = 0; y < height; y++)
        for (unsigned x = 0; x < width; x++)
            if (video[y * MAX_WIDTH + x] == pixel) background++;
    if (background * 10 < (size_t) width * height * 9) fail(6, "the frame is not mostly colour 0");

    // The square wave reached the audio buffer.
    if (samples < 30000 || high - low < 1000) fail(7, "no square wave in the audio");

    // A save state restores the counter.
    size_t size = core->stateSize(core);
    void *state = malloc(size);
    if (!size || !state || !core->saveState(core, state)) fail(8, "saveState failed");
    uint8_t saved = (uint8_t) core->busRead8(core, 0xC000);
    for (int frame = 0; frame < 5; frame++) {
        core->runFrame(core);
        drain_audio(core, &low, &high);
    }
    if ((uint8_t) core->busRead8(core, 0xC000) == saved) fail(9, "the counter stopped");
    if (!core->loadState(core, state)) fail(8, "loadState failed");
    if ((uint8_t) core->busRead8(core, 0xC000) != saved) fail(9, "the state did not restore $C000");
    free(state);

    core->unloadROM(core);
    mCoreConfigDeinit(&core->config);
    core->deinit(core);
    printf("smoke: ok (%ux%u, %zu audio frames)\n", width, height, samples);
    return 0;
}
