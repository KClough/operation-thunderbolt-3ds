/* Controls to the games' input ports (MAME's taito_z.cpp input definitions). BSD-3-Clause. */
#include "input.h"

void tz_input_apply(tz_machine *m, const tz_controls *c)
{
    int st = (int)(0x80 + c->steer * 0x60);
    if (st < 0x20) st = 0x20; if (st > 0xe0) st = 0xe0;
    switch (m->game) {
    case TZ_CHASEHQ: case TZ_SCI: {
        bool coin_high = m->game == TZ_CHASEHQ;            /* Chase H.Q.'s coin inputs are active high */
        u8 in0 = 0xff, in1 = 0xff;
        if (coin_high) { in0 &= ~0x0c; if (c->coin) in0 |= 0x04; } else if (c->coin) in0 &= ~0x04;
        if (c->service) in0 &= ~0x10;
        if (c->brake) in0 &= ~0x20;
        if (m->game == TZ_SCI && c->fire) in0 &= ~0x02;
        if (c->turbo) in1 &= ~0x01;
        if (c->start) in1 &= ~0x08;
        if (!c->low_gear) in1 &= ~0x10;                 /* the shifter: a cleared bit is high gear */
        if (c->gas) in1 &= ~0x20;
        m->in0 = in0; m->in1 = in1; m->steer = (u8)st;
        break;
    }
    case TZ_OTHUNDER: {
        u8 in0 = 0xff, in2 = 0xff;
        if (c->coin) in0 &= ~0x08;
        if (c->service) in0 &= ~0x10;
        if (c->start) in0 &= ~0x40;
        if (c->start2) in0 &= ~0x80;
        if (c->trig[0]) in2 &= ~0x01;
        if (c->trig[1]) in2 &= ~0x02;
        if (c->bomb[0]) in2 &= ~0x04;
        if (c->bomb[1]) in2 &= ~0x08;
        m->in0 = in0; m->in2 = in2;
        for (int i = 0; i < 2; i++) { m->gun_x[i] = c->gun_x[i]; m->gun_y[i] = c->gun_y[i]; }
        break;
    }
    case TZ_NIGHTSTR: {
        u8 in0 = 0xff, in2 = 0xff;
        if (c->coin) in0 &= ~0x20;
        if (c->service) in0 &= ~0x40;
        if (c->start) in2 &= ~0x01;
        if (c->fire) in2 &= ~0x40;
        if (c->fire2) in2 &= ~0x80;
        m->in0 = in0; m->in2 = in2;
        int x = (int)(0x80 + c->stick_x * 0x7f), y = (int)(0x80 - c->stick_y * 0x7f);   /* the Y axis is reversed */
        if (x < 0) x = 0; if (x > 255) x = 255; if (y < 0) y = 0; if (y > 255) y = 255;
        m->stick_x = (u8)x; m->stick_y = (u8)y;
        break;
    }
    }
    if (c->test) m->dswa &= ~0x04; else m->dswa |= 0x04;
}

/* adc = a0 + a1 * screen (the 320x240 picture as shown, mirror included): fitted from where bullet sparks land, x 0x20/0x80/0xe0 -> 280/160/40, y 0x20/0x40/0x80 -> 17/47/107 */
float tz_gun_ax0 = 256, tz_gun_ax1 = -0.8f, tz_gun_ay0 = 13.87f, tz_gun_ay1 = 1.0667f;
void tz_gun_adc(float sx, float sy, u8 *ax, u8 *ay)
{
    float x = tz_gun_ax0 + tz_gun_ax1 * sx, y = tz_gun_ay0 + tz_gun_ay1 * sy;
    if (x < 0) x = 0; if (x > 255) x = 255; if (y < 0) y = 0; if (y > 255) y = 255;
    *ax = (u8)(x + 0.5f); *ay = (u8)(y + 0.5f);
}
void tz_gun_screen(u8 ax, u8 ay, float *sx, float *sy) { *sx = (ax - tz_gun_ax0) / tz_gun_ax1; *sy = (ay - tz_gun_ay0) / tz_gun_ay1; }
