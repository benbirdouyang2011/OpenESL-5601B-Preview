#ifndef OPENESL_PANEL_MAP_H
#define OPENESL_PANEL_MAP_H
#include "esl.h"
/* Explicit controller memory mapping. Never guess hardware configuration.
   Output is a single packed byte, MSB first (or LSB first if selected).
   The caller streams bytes to the validated panel driver. No second frame. */
typedef struct {
    bool transpose, mirror_x, mirror_y, lsb_first, invert_black, invert_red;
} esl_panel_map;
bool esl_panel_byte(const uint8_t *frame,uint16_t length,esl_panel_map map,
                    unsigned plane,unsigned index,uint8_t *value);
#endif
