/* Minimal text-to-speech entry points for the browser on top of SVOX Pico. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <emscripten.h>
#include "picoapi.h"

#define MEM_SIZE 2500000
#define VOICE ((const pico_Char *) "voice")

static pico_System sys;
static pico_Resource ta, sg;
static pico_Engine engine;
static short *pcm;
static size_t used, capacity; /* in bytes */

/* The German language files are linked into the module, so there is no file system (see lang.S). */
extern const unsigned char lang_ta[], lang_sg[];
#define TA_SIZE 440732
#define SG_SIZE 634996

/* Replaces fopen() in Pico (compiled with -Dfopen=pico_fopen). */
FILE *pico_fopen(const char *path, const char *mode) {
    if (!strcmp(path, "ta.bin")) return fmemopen((void *) lang_ta, TA_SIZE, "rb");
    if (!strcmp(path, "sg.bin")) return fmemopen((void *) lang_sg, SG_SIZE, "rb");
    return NULL;
}

/* Returns 0 on success. */
EMSCRIPTEN_KEEPALIVE int voice_init(void) {
    char name[PICO_MAX_RESOURCE_NAME_SIZE];
    int err;
    if ((err = pico_initialize(malloc(MEM_SIZE), MEM_SIZE, &sys))) return err;
    if ((err = pico_loadResource(sys, (const pico_Char *) "ta.bin", &ta))) return err;
    if ((err = pico_loadResource(sys, (const pico_Char *) "sg.bin", &sg))) return err;
    if ((err = pico_createVoiceDefinition(sys, VOICE))) return err;
    if ((err = pico_getResourceName(sys, ta, name))) return err;
    if ((err = pico_addResourceToVoiceDefinition(sys, VOICE, (const pico_Char *) name))) return err;
    if ((err = pico_getResourceName(sys, sg, name))) return err;
    if ((err = pico_addResourceToVoiceDefinition(sys, VOICE, (const pico_Char *) name))) return err;
    return pico_newEngine(sys, VOICE, &engine);
}

/* Speaks UTF-8 text into memory. Returns the number of 16 kHz mono samples, or a negative error. */
EMSCRIPTEN_KEEPALIVE int voice_speak(const char *text) {
    size_t left = strlen(text) + 1; /* the terminating 0 flushes the engine */
    used = 0;
    pico_resetEngine(engine, PICO_RESET_SOFT);
    while (left) {
        pico_Int16 sent = 0, got = 0, type = 0;
        int status = pico_putTextUtf8(engine, (const pico_Char *) text, left > 32000 ? 32000 : (pico_Int16) left, &sent);
        if (status) return status < 0 ? status : -status;
        text += sent; left -= sent;
        do {
            short chunk[64];
            status = pico_getData(engine, chunk, sizeof chunk, &got, &type);
            if (status != PICO_STEP_BUSY && status != PICO_STEP_IDLE) return status < 0 ? status : -status;
            if (used + got > capacity) {
                capacity = (used + got) * 2 + 65536;
                pcm = realloc(pcm, capacity);
            }
            memcpy((char *) pcm + used, chunk, got);
            used += got;
        } while (status == PICO_STEP_BUSY);
    }
    return used / 2;
}

/* Room for the UTF-8 text passed to voice_speak(). */
EMSCRIPTEN_KEEPALIVE char *voice_text(int bytes) {
    static char *buffer;
    return buffer = realloc(buffer, bytes);
}

EMSCRIPTEN_KEEPALIVE short *voice_samples(void) { return pcm; }
