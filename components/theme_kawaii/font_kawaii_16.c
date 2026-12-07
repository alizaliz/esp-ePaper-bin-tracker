/*******************************************************************************
 * Size: 16 px
 * Bpp: 1
 * Opts: --no-compress --format lvgl --bpp 1 --lv-include lvgl.h --font tools/fonts/.cache/PixelifySans.ttf --size 16 --symbols ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 !'.,:-°>_/~ --lv-font-name font_kawaii_16 -o components/theme_kawaii/font_kawaii_16.c
 ******************************************************************************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl.h"
#endif

#ifndef FONT_KAWAII_16
#define FONT_KAWAII_16 1
#endif

#if FONT_KAWAII_16

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */
    0x0,

    /* U+0021 "!" */
    0xff, 0xfc, 0x30,

    /* U+0027 "'" */
    0xcc,

    /* U+002C "," */
    0xcc,

    /* U+002D "-" */
    0xf8,

    /* U+002E "." */
    0xc0,

    /* U+002F "/" */
    0x4, 0x30, 0x86, 0x10, 0xc2, 0x18, 0x43, 0x0,

    /* U+0030 "0" */
    0x7c, 0x44, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,
    0xc3, 0x7c,

    /* U+0031 "1" */
    0x63, 0x36, 0x31, 0x8c, 0x63, 0x18, 0xc0,

    /* U+0032 "2" */
    0x7c, 0xc3, 0x3, 0x3, 0x7c, 0xc0, 0xc0, 0xc3,
    0x44, 0x7c,

    /* U+0033 "3" */
    0x7c, 0xc3, 0x3, 0x3, 0x7c, 0x3, 0x3, 0xc3,
    0x44, 0x7c,

    /* U+0034 "4" */
    0x7, 0xb, 0x1b, 0x63, 0xc3, 0xc3, 0xff, 0x3,
    0x3, 0x3,

    /* U+0035 "5" */
    0x7c, 0xc3, 0xc3, 0xc3, 0x60, 0x20, 0x1c, 0xc3,
    0x44, 0x7c,

    /* U+0036 "6" */
    0x7c, 0x44, 0xc3, 0xc0, 0xfc, 0xc4, 0xc3, 0xc3,
    0xc3, 0x7c,

    /* U+0037 "7" */
    0x7c, 0x44, 0xc3, 0x3, 0x3, 0x3, 0x3, 0x3,
    0x3, 0x3,

    /* U+0038 "8" */
    0x7c, 0xc3, 0xc3, 0xc3, 0x7c, 0x44, 0xc3, 0xc3,
    0xc3, 0x7c,

    /* U+0039 "9" */
    0x7c, 0xc3, 0xc3, 0xc3, 0x7f, 0x3, 0x3, 0xc3,
    0x44, 0x7c,

    /* U+003A ":" */
    0xc3,

    /* U+003E ">" */
    0xc0, 0x60, 0x20, 0x18, 0xc, 0x3, 0x4, 0xc,
    0x18, 0x20, 0x60, 0xc0,

    /* U+0041 "A" */
    0x18, 0x28, 0x6c, 0xc3, 0xc3, 0xc3, 0xff, 0xc3,
    0xc3, 0xc3,

    /* U+0042 "B" */
    0x7c, 0xc3, 0xc3, 0xc3, 0xdc, 0xc4, 0xc3, 0xc3,
    0xc3, 0x7c,

    /* U+0043 "C" */
    0x7c, 0xc3, 0xc3, 0xc3, 0xc0, 0xc0, 0xc3, 0xc3,
    0xc3, 0x7c,

    /* U+0044 "D" */
    0xf0, 0xd0, 0xcc, 0xc3, 0xc3, 0xc3, 0xc3, 0xcc,
    0xd0, 0xf0,

    /* U+0045 "E" */
    0x7c, 0x44, 0xc3, 0xc0, 0xf8, 0xc0, 0xc0, 0xc3,
    0x44, 0x7c,

    /* U+0046 "F" */
    0xfc, 0xc4, 0xc3, 0xc0, 0xf8, 0xc0, 0xc0, 0xc0,
    0xc0, 0xc0,

    /* U+0047 "G" */
    0x7c, 0x44, 0xc3, 0xc3, 0xdb, 0xc8, 0xc7, 0xc3,
    0xc3, 0x7c,

    /* U+0048 "H" */
    0xc3, 0xc3, 0xc3, 0xdb, 0xff, 0xc3, 0xc3, 0xc3,
    0xc3, 0xc3,

    /* U+0049 "I" */
    0xfb, 0x18, 0xc6, 0x31, 0x8c, 0x67, 0xc0,

    /* U+004A "J" */
    0x7c, 0x3, 0x3, 0x3, 0x3, 0x3, 0xc3, 0xc3,
    0xc3, 0x7c,

    /* U+004B "K" */
    0x63, 0x44, 0xcc, 0xd8, 0xe0, 0xe0, 0xd8, 0xcc,
    0xc4, 0xc3,

    /* U+004C "L" */
    0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc3,
    0x44, 0x7c,

    /* U+004D "M" */
    0x61, 0x8c, 0x33, 0x6d, 0xed, 0xbd, 0xf7, 0x98,
    0xf3, 0x1e, 0x63, 0xc0, 0x78, 0xc,

    /* U+004E "N" */
    0xc3, 0xc3, 0xe3, 0xdb, 0xdb, 0xdb, 0xdb, 0xc7,
    0xc3, 0xc3,

    /* U+004F "O" */
    0x7c, 0x44, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,
    0xc3, 0x7c,

    /* U+0050 "P" */
    0x7c, 0x44, 0xc3, 0xc3, 0xc3, 0xc3, 0xfc, 0xc0,
    0xc0, 0xc0,

    /* U+0051 "Q" */
    0x7c, 0x44, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,
    0xc3, 0x7c, 0x18, 0x18, 0xc,

    /* U+0052 "R" */
    0x7c, 0x44, 0xc3, 0xc3, 0xc3, 0xc3, 0xfc, 0xd8,
    0xd8, 0xc6,

    /* U+0053 "S" */
    0x7c, 0xc3, 0xc0, 0xc0, 0x7c, 0x3, 0x3, 0xc3,
    0x44, 0x7c,

    /* U+0054 "T" */
    0x7c, 0x5c, 0xdb, 0x18, 0x18, 0x18, 0x18, 0x18,
    0x18, 0x18,

    /* U+0055 "U" */
    0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,
    0x44, 0x7c,

    /* U+0056 "V" */
    0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0x6c, 0x6c,
    0x6c, 0x18,

    /* U+0057 "W" */
    0xc0, 0x78, 0xf, 0x31, 0xe6, 0x3c, 0xc7, 0xbe,
    0xf6, 0xde, 0xdb, 0x61, 0x8c, 0x30,

    /* U+0058 "X" */
    0xc3, 0x6c, 0x6c, 0x6c, 0x18, 0x28, 0x6c, 0x6c,
    0x6c, 0xc3,

    /* U+0059 "Y" */
    0xc3, 0xc3, 0xc3, 0x6c, 0x18, 0x18, 0x18, 0x18,
    0x18, 0x18,

    /* U+005A "Z" */
    0xfc, 0xc3, 0xc3, 0x3, 0x7c, 0x40, 0xc0, 0xc3,
    0xc3, 0x7f,

    /* U+005F "_" */
    0xf8,

    /* U+0061 "a" */
    0x7c, 0x61, 0xb0, 0xd8, 0x6c, 0x32, 0x29, 0xf6,

    /* U+0062 "b" */
    0xc0, 0xc0, 0xc0, 0xfc, 0xc3, 0xc3, 0xc3, 0xc3,
    0x44, 0x7c,

    /* U+0063 "c" */
    0x7c, 0xc3, 0xc0, 0xc0, 0xc3, 0x44, 0x7c,

    /* U+0064 "d" */
    0x3, 0x3, 0x3, 0x7f, 0xc3, 0xc3, 0xc3, 0xc3,
    0x44, 0x7c,

    /* U+0065 "e" */
    0x7c, 0xc3, 0xc0, 0xf8, 0xc3, 0x44, 0x7c,

    /* U+0066 "f" */
    0x7c, 0x44, 0xc3, 0xc0, 0xf8, 0xc0, 0xc0, 0xc0,
    0xc0, 0xc0,

    /* U+0067 "g" */
    0x7c, 0xc3, 0xc3, 0xc3, 0x7f, 0x3, 0x3, 0xc3,
    0x44, 0x7c,

    /* U+0068 "h" */
    0xc0, 0xc0, 0xc0, 0xdc, 0xe3, 0xc3, 0xc3, 0xc3,
    0xc3, 0xc3,

    /* U+0069 "i" */
    0xc3, 0xff, 0xf0,

    /* U+006A "j" */
    0xc, 0x30, 0xc3, 0xf, 0x33, 0x80,

    /* U+006B "k" */
    0xc0, 0xc0, 0xc0, 0xc3, 0xdc, 0xe0, 0xe0, 0xdc,
    0xc4, 0xc3,

    /* U+006C "l" */
    0xff, 0xff, 0xf0,

    /* U+006D "m" */
    0xf3, 0x99, 0x8f, 0x31, 0xe6, 0x3c, 0xc7, 0x98,
    0xf3, 0x18,

    /* U+006E "n" */
    0xfc, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,

    /* U+006F "o" */
    0x7c, 0xc3, 0xc3, 0xc3, 0xc3, 0x44, 0x7c,

    /* U+0070 "p" */
    0x7c, 0x44, 0xc3, 0xc3, 0xc3, 0xc3, 0xfc, 0xc0,
    0xc0, 0xc0,

    /* U+0071 "q" */
    0x7c, 0x44, 0xc3, 0xc3, 0xc3, 0xc3, 0x7f, 0x3,
    0x3, 0x3,

    /* U+0072 "r" */
    0x7c, 0xc3, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0,

    /* U+0073 "s" */
    0x7f, 0xc0, 0x40, 0x7c, 0x3, 0x4, 0xfc,

    /* U+0074 "t" */
    0x60, 0x30, 0x18, 0x1f, 0xe6, 0x3, 0x1, 0x80,
    0xc3, 0x21, 0xf, 0x80,

    /* U+0075 "u" */
    0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0x7c,

    /* U+0076 "v" */
    0xc3, 0xc3, 0xc3, 0x6c, 0x6c, 0x6c, 0x18,

    /* U+0077 "w" */
    0xcc, 0x79, 0x8f, 0x31, 0xe6, 0x3c, 0xc7, 0x98,
    0xfc, 0xe0,

    /* U+0078 "x" */
    0xc3, 0x6c, 0x28, 0x18, 0x6c, 0x44, 0xc3,

    /* U+0079 "y" */
    0xc3, 0xc3, 0xc3, 0xc3, 0x7f, 0x3, 0x3, 0xc3,
    0x44, 0x7c,

    /* U+007A "z" */
    0xfe, 0x18, 0x30, 0xc6, 0xc, 0x3f, 0x80,

    /* U+007E "~" */
    0xdb,

    /* U+00B0 "°" */
    0x55, 0x0
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 51, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 57, .box_w = 2, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 4, .adv_w = 68, .box_w = 3, .box_h = 2, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 5, .adv_w = 68, .box_w = 3, .box_h = 2, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 6, .adv_w = 85, .box_w = 5, .box_h = 1, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 7, .adv_w = 57, .box_w = 2, .box_h = 1, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 8, .adv_w = 135, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 16, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 26, .adv_w = 103, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 33, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 43, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 53, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 63, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 73, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 83, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 93, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 103, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 113, .adv_w = 57, .box_w = 2, .box_h = 4, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 114, .adv_w = 154, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 126, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 136, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 146, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 156, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 166, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 176, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 186, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 196, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 206, .adv_w = 103, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 213, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 223, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 233, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 243, .adv_w = 196, .box_w = 11, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 257, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 267, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 277, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 287, .adv_w = 150, .box_w = 8, .box_h = 13, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 300, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 310, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 320, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 330, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 340, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 350, .adv_w = 196, .box_w = 11, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 364, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 374, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 384, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 394, .adv_w = 113, .box_w = 5, .box_h = 1, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 395, .adv_w = 173, .box_w = 9, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 403, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 413, .adv_w = 150, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 420, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 430, .adv_w = 150, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 437, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 447, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 457, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 467, .adv_w = 57, .box_w = 2, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 470, .adv_w = 127, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 476, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 486, .adv_w = 57, .box_w = 2, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 489, .adv_w = 196, .box_w = 11, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 499, .adv_w = 150, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 506, .adv_w = 150, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 513, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 523, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 533, .adv_w = 150, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 540, .adv_w = 150, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 547, .adv_w = 173, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 559, .adv_w = 150, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 566, .adv_w = 147, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 573, .adv_w = 196, .box_w = 11, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 583, .adv_w = 150, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 590, .adv_w = 150, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 600, .adv_w = 150, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 607, .adv_w = 154, .box_w = 4, .box_h = 2, .ofs_x = 3, .ofs_y = 3},
    {.bitmap_index = 608, .adv_w = 80, .box_w = 3, .box_h = 3, .ofs_x = 1, .ofs_y = 6}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/

static const uint8_t glyph_id_ofs_list_0[] = {
    0, 1, 0, 0, 0, 0, 0, 2,
    0, 0, 0, 0, 3, 4, 5, 6,
    7, 8, 9, 10, 11, 12, 13, 14,
    15, 16, 17, 0, 0, 0, 18
};

static const uint16_t unicode_list_4[] = {
    0x0, 0x32
};

/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 32, .range_length = 31, .glyph_id_start = 1,
        .unicode_list = NULL, .glyph_id_ofs_list = glyph_id_ofs_list_0, .list_length = 31, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_FULL
    },
    {
        .range_start = 65, .range_length = 26, .glyph_id_start = 20,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    },
    {
        .range_start = 95, .range_length = 1, .glyph_id_start = 46,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    },
    {
        .range_start = 97, .range_length = 26, .glyph_id_start = 47,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    },
    {
        .range_start = 126, .range_length = 51, .glyph_id_start = 73,
        .unicode_list = unicode_list_4, .glyph_id_ofs_list = NULL, .list_length = 2, .type = LV_FONT_FMT_TXT_CMAP_SPARSE_TINY
    }
};

/*-----------------
 *    KERNING
 *----------------*/


/*Map glyph_ids to kern left classes*/
static const uint8_t kern_left_class_mapping[] =
{
    0, 0, 0, 0, 0, 1, 2, 0,
    3, 4, 0, 5, 6, 0, 7, 4,
    5, 3, 0, 0, 8, 5, 9, 10,
    0, 11, 0, 6, 12, 3, 13, 14,
    4, 6, 3, 15, 3, 0, 7, 16,
    17, 18, 19, 20, 21, 22, 2, 23,
    24, 25, 26, 0, 27, 28, 29, 30,
    31, 32, 33, 34, 28, 0, 0, 28,
    35, 36, 37, 38, 39, 40, 41, 42,
    43, 0, 0
};

/*Map glyph_ids to kern right classes*/
static const uint8_t kern_right_class_mapping[] =
{
    0, 0, 0, 0, 1, 2, 1, 0,
    3, 4, 0, 0, 0, 0, 3, 0,
    0, 5, 0, 0, 6, 3, 7, 8,
    3, 9, 3, 10, 11, 12, 13, 14,
    15, 8, 3, 16, 3, 13, 5, 4,
    17, 18, 19, 20, 21, 22, 1, 23,
    24, 25, 26, 23, 27, 28, 29, 30,
    31, 32, 33, 34, 34, 23, 0, 23,
    35, 36, 37, 38, 39, 40, 41, 42,
    43, 0, 0
};

/*Kern values between classes*/
static const int8_t kern_class_values[] =
{
    0, 0, 0, -8, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -13, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -13, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -5, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -8, -5, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -3, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -5, -8, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -5, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -10,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -5, 0, -10,
    -10, 0, -5, 0, -5, 0, 0, -5,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -8, 0, 0, 0, 0, 0,
    0, 0, -8, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -5, 0, -5, 0, -5,
    0, 0, -8, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -5, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -5, 0, -10, -8, 0,
    -8, -5, -5, -5, 0, -5, 0, 0,
    0, 0, 0, 0, 0, 0, -10, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -15, 0, 0, -3, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -5, 0,
    -10, -13, 0, -5, 0, -5, 0, 0,
    0, 0, 0, 0, -5, 0, 0, 0,
    0, -5, -5, -5, -5, -5, -5, -5,
    0, 0, 0, -8, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -5, 0, -8, -8, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -8, 0, 0, 0, 0, 0, -13, 0,
    0, 0, 0, 0, 0, -13, -5, 0,
    0, -5, 0, 0, -5, 0, -13, -15,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -3, -13,
    0, -8, 0, -8, -5, -5, -23, 0,
    -5, 0, -3, -15, -5, -5, -5, -5,
    -8, -23, -10, -5, -8, -8, -5, -5,
    -5, -10, -8, -5, -26, -8, -26, -26,
    -10, -28, -8, 0, -51, -8, -10, -13,
    -26, -26, 0, -15, -18, -20, -23, -23,
    -23, 0, 0, 0, 0, 0, 0, -5,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -13,
    0, -13, 0, 0, 0, 0, 0, 0,
    0, 0, -8, -8, 0, 0, 0, 0,
    -8, 0, 0, 0, 0, 0, -8, -10,
    0, -5, -8, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -5, 0, 0,
    -8, 0, -13, 0, -13, 0, 0, -10,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -8, -10, 0, 0, -8, -8, 0,
    -20, 0, -31, 0, 0, -8, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -13, -31, 0, -8, -5, -5,
    -5, -5, 0, -10, 0, 0, -5, -5,
    0, 0, -5, -26, 0, -26, 0, -10,
    0, 0, -13, 0, 0, -5, 0, -8,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -5, -5, -10, -8, 0,
    -8, -5, -8, -5, -5, 0, -5, 0,
    0, -5, -5, -5, -8, -8, -5, -5,
    -8, -5, 0, -5, -5, -23, -8, -8,
    -15, -5, -10, -8, -8, -8, -8, 0,
    0, -10, 0, -10, -10, -8, -10, 0,
    -15, -10, 0, -26, -5, -26, -26, -8,
    -26, -8, -8, 0, -8, -8, -10, -26,
    -26, 0, -13, 0, -15, 0, -20, -13,
    0, 0, 0, -8, 0, -8, 0, 0,
    0, 0, 0, 0, 0, 0, -5, 0,
    0, 0, 0, 0, -8, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -5, -3,
    -8, 0, 0, 0, 0, 0, 0, 0,
    0, -5, 0, 0, 0, 0, 0, 0,
    0, -10, -5, -8, -8, 0, -8, 0,
    0, 0, -5, 0, -5, -5, -8, 0,
    -5, -3, -5, -5, -5, -5, 0, 0,
    0, -10, 0, -5, 0, 0, 0, 0,
    0, 0, 0, 0, -5, 0, 0, 0,
    0, 0, -5, 0, -8, 0, -5, 0,
    0, -5, 0, 0, 0, 0, 0, 0,
    0, 0, -8, -5, 0, 0, 0, 0,
    -5, 0, 0, -8, -10, -8, -10, -10,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -5, 0, 0, 0, 0, -18,
    0, -15, 0, 0, -8, 0, 0, 0,
    0, 0, -5, -5, -8, 0, 0, 0,
    -5, -5, -5, -5, -13, -13, -5, 0,
    -5, -13, -8, 0, 0, -5, -5, 0,
    -8, -5, -5, -8, -5, -8, -5, -5,
    0, -5, -18, 0, -20, -20, 0, -23,
    0, 0, -41, -10, 0, -13, 0, -26,
    -13, -18, -18, -18, -18, -13, -15, 0,
    0, 0, -5, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -8, 0, 0, 0, 0, -10, 0, -10,
    0, 0, 0, 0, 0, 0, 0, 0,
    -5, -5, -5, -10, -5, -8, -5, -5,
    -5, -5, 0, 0, -18, -33, -8, -10,
    -18, 0, -13, 0, 0, -15, 0, -15,
    -10, -10, -15, -26, -8, -13, -51, 0,
    -13, -13, -13, -13, -13, -13, -8, -8,
    -15, -10, -8, -8, 0, -8, -28, -10,
    -23, -8, -10, -18, -8, 0, 0, 0,
    -31, -5, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -8, 0,
    0, -26, 0, -5, 0, -5, 0, 0,
    -5, 0, 0, 0, 0, -5, -3, -5,
    -5, -13, 0, -10, -8, -8, -5, 0,
    0, 0, -8, -31, -5, 0, -8, 0,
    0, 0, 0, -8, 0, 0, 0, 0,
    0, -8, 0, -15, -26, 0, -8, -5,
    -8, -5, -5, -8, -5, 0, 0, -5,
    -5, 0, 0, -5, -13, -5, -8, 0,
    -8, -8, 0, 0, 0, 0, 0, -5,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -5,
    0, -5, -5, -5, -5, -5, -5, -5,
    0, -5, -5, -5, -5, -5, -5, -10,
    -5, -8, -5, -5, -5, -5, 0, 0,
    -13, 0, -10, 0, -13, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -10,
    0, 0, -18, 0, -26, -8, -26, -26,
    0, -26, -8, 0, -49, -15, -13, -18,
    -28, -26, -23, -13, -18, -13, -20, -20,
    -15, 0, 0, -5, -31, -5, 0, -5,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -8, 0, 0, -26, 0, -8,
    -5, -5, -5, -5, -5, -5, 0, -5,
    -5, -5, 0, 0, -5, -10, -5, -10,
    0, 0, 0, 0, 0, 0, -8, -26,
    -5, 0, -8, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -5, 0, 0,
    -26, 0, -5, 0, -8, -5, 0, -5,
    0, 0, 0, 0, 0, 0, 0, -5,
    -10, -5, -8, -5, -8, -5, 0, 0,
    0, -5, -8, 0, 0, -5, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -5, 0, 0, -8, 0, -5, -3, -5,
    0, 0, -5, 0, 0, -5, 0, 0,
    -5, 0, 0, -8, 0, 0, -5, 0,
    -5, -3, 0, 0, -5, -31, 0, 0,
    -5, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -26, 0,
    0, 0, 0, -5, 0, -5, -8, 0,
    0, 0, 0, 0, -5, 0, -10, 0,
    0, 0, 0, 0, 0, 0, 0, -5,
    0, 0, 0, -5, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -15, -3, -13, -13, -5,
    -3, -5, 0, 0, -5, -5, -5, -5,
    -5, -10, -5, -8, -5, 0, -5, -5,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -5, 0,
    -8, 0, 0, -5, 0, 0, 0, -8,
    0, -5, -3, -5, -8, -5, -8, -5,
    -5, -5, 0, 0, 0, -5, -31, -5,
    0, -5, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -8, 0, 0, -26,
    0, -3, -5, -3, -5, -5, -5, -5,
    0, -5, -5, -5, 0, 0, -5, -10,
    -5, -10, 0, 0, 0, 0, -38, 0,
    -3, -31, -3, 0, -3, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -8,
    0, 0, -26, 0, -8, -5, -5, -8,
    0, -5, 0, 0, 0, -5, -5, -8,
    -8, -5, 0, -5, -5, -5, -5, -5,
    -5, 0, 0, -5, -31, 0, 0, -5,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -5, 0, 0, -23, 0, -5,
    -8, -5, 0, 0, -5, 0, 0, 0,
    0, 0, 0, -5, -5, 0, 0, -5,
    -3, -3, -5, -5, 0, 0, 0, -31,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -5, 0,
    -26, 0, -8, -5, -5, -5, -5, -8,
    -5, 0, -5, -5, -5, -5, 0, -5,
    -18, -5, -18, -8, -8, 0, -5, 0,
    0, -5, -31, 0, 0, -5, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -5, 0, -15, -26, 0, -5, 0, -3,
    -5, 0, -3, -8, 0, 0, 0, 0,
    0, -3, -3, -10, -5, -5, 0, 0,
    0, 0, 0, 0, -5, -18, 0, 0,
    -5, 0, 0, 0, 0, -10, 0, 0,
    0, 0, 0, -5, 0, 0, -26, 0,
    -10, -8, -8, -10, 0, -5, -8, -5,
    -10, -3, -5, -5, 0, -5, -8, -5,
    -5, -5, -5, -5, -5, 0, 0, -5,
    -31, 0, 0, -5, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -5, 0,
    0, -26, 0, -8, -5, -5, -5, -3,
    -3, -5, 0, -5, -3, -3, 0, -5,
    -3, -8, -8, 0, 0, 0, 0, -3,
    0, 0, -5, -31, 0, 0, -5, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -5, 0, 0, -26, 0, -13, -5,
    -13, -5, -5, 0, -8, 0, 0, -5,
    -5, 0, 0, 0, -8, -5, -5, -5,
    0, -5, -5, 0, 0, -5, -31, 0,
    0, -5, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -26,
    0, 0, 0, 0, -5, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -5, -31, 0, 0, -5, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -26, 0, -5, 0, -8, -5,
    0, -8, 0, 0, 0, 0, 0, 0,
    0, -8, 0, -8, -5, -5, 0, 0,
    -3
};


/*Collect the kern class' data in one place*/
static const lv_font_fmt_txt_kern_classes_t kern_classes =
{
    .class_pair_values   = kern_class_values,
    .left_class_mapping  = kern_left_class_mapping,
    .right_class_mapping = kern_right_class_mapping,
    .left_class_cnt      = 43,
    .right_class_cnt     = 43,
};

/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LVGL_VERSION_MAJOR == 8
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
#endif

#if LVGL_VERSION_MAJOR >= 8
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = &kern_classes,
    .kern_scale = 16,
    .cmap_num = 5,
    .bpp = 1,
    .kern_classes = 1,
    .bitmap_format = 0,
#if LVGL_VERSION_MAJOR == 8
    .cache = &cache
#endif
};



/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LVGL_VERSION_MAJOR >= 8
const lv_font_t font_kawaii_16 = {
#else
lv_font_t font_kawaii_16 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 14,          /*The maximum line height required by the font*/
    .base_line = 3,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -1,
    .underline_thickness = 1,
#endif
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if FONT_KAWAII_16*/

