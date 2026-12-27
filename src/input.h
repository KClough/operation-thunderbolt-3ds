#ifndef TZ_INPUT_H
#define TZ_INPUT_H
#include "tz.h"
typedef struct {
    float steer;                 /* -1 left .. 1 right */
    float stick_x, stick_y;      /* Night Striker: -1..1, y up = 1 */
    bool gas, brake, low_gear, turbo, start, coin, service, test, fire, fire2;
    /* Operation Thunderbolt: the guns as the ADC reads them (0-255; see tz_gun_adc), trigger and bomb (rocket) buttons */
    u8 gun_x[2], gun_y[2]; bool trig[2], bomb[2], start2;
} tz_controls;
void tz_input_apply(tz_machine *m, const tz_controls *c);
/* Operation Thunderbolt: a point on the picture as shown (mirrored, 0-319 x 0-239) to the gun's ADC values */
void tz_gun_adc(float sx, float sy, u8 *ax, u8 *ay);
void tz_gun_screen(u8 ax, u8 ay, float *sx, float *sy);
#endif
