#pragma once
#include <stdint.h>
typedef struct {
    const char *id;
    void (*enter)(void);
    void (*draw)(uint16_t *frame, uint32_t elapsed_ms);
    void (*key)(int ch);
    void (*leave)(void);
} CubeApp;
extern const CubeApp universe;
