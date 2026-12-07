/*******************************************************************************
 * Size: 14 px
 * Bpp: 2
 * Opts: --no-compress --format lvgl --bpp 2 --lv-include lvgl.h --font tools/fonts/.cache/IBMPlexSans-SemiBold.ttf --size 14 --symbols ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 !'.,:-°>_/ --lv-font-name font_formal_14 -o components/theme_formal/font_formal_14.c
 ******************************************************************************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl.h"
#endif

#ifndef FONT_FORMAL_14
#define FONT_FORMAL_14 1
#endif

#if FONT_FORMAL_14

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */

    /* U+0021 "!" */
    0xf3, 0xcf, 0x2c, 0xb1, 0xc6, 0x18, 0xf6, 0xc0,

    /* U+0027 "'" */
    0xee, 0xee, 0x90,

    /* U+002C "," */
    0x14, 0x3c, 0x3c, 0x1c, 0x30,

    /* U+002D "-" */
    0x3f, 0x8f, 0xf0,

    /* U+002E "." */
    0x14, 0x3c, 0x3c,

    /* U+002F "/" */
    0x0, 0xd0, 0x1c, 0x2, 0xc0, 0x38, 0x7, 0x0,
    0xb0, 0xe, 0x0, 0xd0, 0x1c, 0x2, 0xc0, 0x34,
    0x7, 0x0, 0xb0, 0x5, 0x0,

    /* U+0030 "0" */
    0xb, 0xf0, 0x2f, 0xbc, 0x3c, 0x1d, 0x78, 0xe,
    0x78, 0xf, 0x78, 0xf, 0x78, 0xe, 0x3c, 0x1d,
    0x2f, 0xbc, 0xb, 0xf0,

    /* U+0031 "1" */
    0x7, 0xf0, 0x7, 0xfc, 0x3, 0xcf, 0x0, 0x83,
    0xc0, 0x0, 0xf0, 0x0, 0x3c, 0x0, 0xf, 0x0,
    0x3, 0xc0, 0x1a, 0xfa, 0xb, 0xff, 0xc0,

    /* U+0032 "2" */
    0xb, 0xe0, 0x3f, 0xfc, 0x38, 0x2d, 0x0, 0x2d,
    0x0, 0x3c, 0x0, 0xf0, 0x3, 0xc0, 0x1f, 0x0,
    0x3e, 0xa9, 0x3f, 0xfe,

    /* U+0033 "3" */
    0xb, 0xe0, 0x3e, 0xbc, 0x0, 0x3c, 0x2, 0xb8,
    0x7, 0xf4, 0x0, 0x3c, 0x0, 0x2d, 0x30, 0x2d,
    0x7e, 0xfc, 0x1f, 0xe0,

    /* U+0034 "4" */
    0x0, 0xf8, 0x2, 0xf8, 0x3, 0x78, 0xe, 0x38,
    0x1c, 0x38, 0x38, 0x38, 0xba, 0xbd, 0xbf, 0xff,
    0x0, 0x38, 0x0, 0x38,

    /* U+0035 "5" */
    0x2f, 0xfc, 0x2e, 0xa8, 0x2c, 0x0, 0x3a, 0xf4,
    0x3f, 0xbc, 0x4, 0x1e, 0x0, 0xe, 0x24, 0x1e,
    0x3f, 0xbc, 0xb, 0xf0,

    /* U+0036 "6" */
    0x1, 0xf0, 0x7, 0x80, 0xe, 0x0, 0x2e, 0xf4,
    0x3e, 0xbd, 0x7c, 0x1e, 0x78, 0xe, 0x3c, 0x1e,
    0x2f, 0xbc, 0xb, 0xf0,

    /* U+0037 "7" */
    0x3f, 0xfe, 0x3e, 0xae, 0x34, 0x2d, 0x10, 0x3c,
    0x0, 0x74, 0x0, 0xf0, 0x0, 0xe0, 0x2, 0xd0,
    0x3, 0xc0, 0x7, 0x40,

    /* U+0038 "8" */
    0xb, 0xf4, 0x3e, 0xbc, 0x38, 0x1d, 0x2d, 0x2c,
    0xf, 0xf4, 0x3d, 0x7d, 0x78, 0xe, 0x78, 0x1e,
    0x3e, 0xbd, 0xb, 0xf4,

    /* U+0039 "9" */
    0xb, 0xe0, 0x3e, 0xbc, 0x78, 0x1d, 0x78, 0x1e,
    0x3e, 0xbe, 0x1f, 0xad, 0x0, 0x3c, 0x0, 0xb8,
    0x2, 0xf0, 0xb, 0x80,

    /* U+003A ":" */
    0xb3, 0xd1, 0x0, 0x0, 0x4f, 0x6c,

    /* U+003E ">" */
    0x40, 0x2, 0xd0, 0x3, 0xf0, 0x1, 0xf4, 0x0,
    0xf0, 0x1f, 0x82, 0xf4, 0x2e, 0x0, 0x90, 0x0,
    0x0, 0x0,

    /* U+0041 "A" */
    0x2, 0xf0, 0x0, 0x3b, 0x40, 0x7, 0x38, 0x0,
    0xb2, 0xc0, 0xe, 0x1d, 0x0, 0xfa, 0xe0, 0x2f,
    0xff, 0x3, 0xc0, 0x74, 0x38, 0x3, 0x8b, 0x40,
    0x3c,

    /* U+0042 "B" */
    0xff, 0xf4, 0xfa, 0xfc, 0xf0, 0x2c, 0xf0, 0x3c,
    0xff, 0xf4, 0xfa, 0xbc, 0xf0, 0x1e, 0xf0, 0x1e,
    0xfa, 0xbd, 0xff, 0xf4,

    /* U+0043 "C" */
    0x7, 0xf8, 0x7, 0xff, 0xc3, 0xd0, 0x70, 0xf0,
    0x0, 0x38, 0x0, 0xe, 0x0, 0x3, 0xc0, 0x0,
    0xf4, 0x1d, 0x1f, 0xff, 0x1, 0xfe, 0x0,

    /* U+0044 "D" */
    0xff, 0xe0, 0xff, 0xfc, 0xf0, 0x2d, 0xf0, 0xf,
    0xf0, 0xf, 0xf0, 0xf, 0xf0, 0xf, 0xf0, 0x2d,
    0xff, 0xfc, 0xff, 0xe0,

    /* U+0045 "E" */
    0xff, 0xfb, 0xff, 0xdf, 0x0, 0x3c, 0x0, 0xff,
    0xf3, 0xff, 0xcf, 0x0, 0x3c, 0x0, 0xff, 0xf7,
    0xff, 0xe0,

    /* U+0046 "F" */
    0xff, 0xf7, 0xff, 0xdf, 0x0, 0x3c, 0x0, 0xff,
    0xf3, 0xff, 0x8f, 0x0, 0x3c, 0x0, 0xf0, 0x3,
    0xc0, 0x0,

    /* U+0047 "G" */
    0x2, 0xfd, 0x3, 0xff, 0xd3, 0xd0, 0x24, 0xf0,
    0x0, 0x38, 0x2f, 0xce, 0x6, 0xf3, 0xc0, 0x3c,
    0xf4, 0x1f, 0x1f, 0xff, 0xc1, 0xfd, 0xb0,

    /* U+0048 "H" */
    0xf0, 0xf, 0xf0, 0xf, 0xf0, 0xf, 0xf0, 0xf,
    0xff, 0xff, 0xff, 0xff, 0xf0, 0xf, 0xf0, 0xf,
    0xf0, 0xf, 0xf0, 0xf,

    /* U+0049 "I" */
    0x7f, 0xc2, 0xf8, 0xf, 0x0, 0xf0, 0xf, 0x0,
    0xf0, 0xf, 0x0, 0xf0, 0x2f, 0x87, 0xfc,

    /* U+004A "J" */
    0x1f, 0xf8, 0x2a, 0xe0, 0x7, 0x80, 0x1e, 0x0,
    0x78, 0x1, 0xe0, 0x7, 0x9d, 0x1d, 0x3f, 0xf0,
    0x7f, 0x40,

    /* U+004B "K" */
    0xf0, 0x2e, 0x3c, 0x1f, 0xf, 0xf, 0x3, 0xcf,
    0x0, 0xfb, 0xc0, 0x3f, 0xf4, 0xf, 0x4f, 0x3,
    0xc1, 0xe0, 0xf0, 0x3d, 0x3c, 0x3, 0xc0,

    /* U+004C "L" */
    0xf0, 0xf, 0x0, 0xf0, 0xf, 0x0, 0xf0, 0xf,
    0x0, 0xf0, 0xf, 0x0, 0xff, 0xef, 0xff,

    /* U+004D "M" */
    0xf4, 0x3, 0xdf, 0xc0, 0x7d, 0xfe, 0xf, 0xdf,
    0xb2, 0xed, 0xf3, 0xb9, 0xdf, 0x2f, 0x1d, 0xf0,
    0xe1, 0xdf, 0x8, 0x1d, 0xf0, 0x1, 0xdf, 0x0,
    0x1d,

    /* U+004E "N" */
    0xf4, 0xf, 0xfc, 0xf, 0xfe, 0xf, 0xfb, 0xf,
    0xf3, 0xcf, 0xf2, 0xdf, 0xf0, 0xff, 0xf0, 0xbf,
    0xf0, 0x3f, 0xf0, 0x1f,

    /* U+004F "O" */
    0x2, 0xf8, 0x1, 0xff, 0xf0, 0x3d, 0x7, 0xc3,
    0xc0, 0x3c, 0x38, 0x2, 0xc3, 0x80, 0x2c, 0x3c,
    0x3, 0xc3, 0xd0, 0x7c, 0x1f, 0xff, 0x0, 0x2f,
    0x80,

    /* U+0050 "P" */
    0xff, 0xf4, 0xfa, 0xfc, 0xf0, 0x2d, 0xf0, 0x2d,
    0xfa, 0xfc, 0xff, 0xf4, 0xf0, 0x0, 0xf0, 0x0,
    0xf0, 0x0, 0xf0, 0x0,

    /* U+0051 "Q" */
    0x2, 0xf8, 0x0, 0xff, 0xf0, 0x3d, 0x7, 0x83,
    0xc0, 0x3c, 0x38, 0x2, 0xc3, 0x80, 0x2c, 0x38,
    0x3, 0xc3, 0xc0, 0x3c, 0x2e, 0x5f, 0x40, 0xbf,
    0xe0, 0x1, 0xf0, 0x0, 0xb, 0x90, 0x0, 0x7d,
    0x0,

    /* U+0052 "R" */
    0xff, 0xf4, 0xfa, 0xfc, 0xf0, 0x2d, 0xf0, 0x2d,
    0xfa, 0xbc, 0xff, 0xf4, 0xf0, 0xf0, 0xf0, 0xb4,
    0xf0, 0x3c, 0xf0, 0x2d,

    /* U+0053 "S" */
    0xb, 0xf4, 0x3f, 0xfd, 0x3c, 0x4, 0x3c, 0x0,
    0x1f, 0xe4, 0x1, 0xbd, 0x0, 0xf, 0x24, 0xe,
    0x3f, 0xfd, 0xb, 0xf4,

    /* U+0054 "T" */
    0xbf, 0xff, 0x7f, 0xfe, 0x3, 0xc0, 0x3, 0xc0,
    0x3, 0xc0, 0x3, 0xc0, 0x3, 0xc0, 0x3, 0xc0,
    0x3, 0xc0, 0x3, 0xc0,

    /* U+0055 "U" */
    0xf0, 0xe, 0xf0, 0xe, 0xf0, 0xe, 0xf0, 0xe,
    0xf0, 0xe, 0xf0, 0xe, 0xf0, 0x1e, 0xb4, 0x2d,
    0x7f, 0xfc, 0x1f, 0xe0,

    /* U+0056 "V" */
    0xb4, 0x7, 0x9e, 0x2, 0xc3, 0xc0, 0xf0, 0xb0,
    0x38, 0x1d, 0x2d, 0x3, 0xcf, 0x0, 0xb3, 0x80,
    0x1e, 0xd0, 0x3, 0xf0, 0x0, 0xb8, 0x0,

    /* U+0057 "W" */
    0xb4, 0x1f, 0x3, 0xde, 0xb, 0xc0, 0xe3, 0x83,
    0xf4, 0x74, 0xf0, 0xde, 0x2c, 0x2c, 0x73, 0x8f,
    0x7, 0x6c, 0xb3, 0x80, 0xee, 0x1d, 0xd0, 0x3f,
    0x43, 0xf0, 0xb, 0xc0, 0xfc, 0x1, 0xf0, 0x2e,
    0x0,

    /* U+0058 "X" */
    0x7c, 0xb, 0x4b, 0x43, 0xc0, 0xf2, 0xc0, 0x1f,
    0xe0, 0x3, 0xf0, 0x0, 0xfc, 0x0, 0xbb, 0x80,
    0x38, 0xb4, 0x3c, 0xf, 0x1e, 0x2, 0xe0,

    /* U+0059 "Y" */
    0xb4, 0xb, 0x4f, 0x3, 0xc1, 0xe2, 0xd0, 0x3d,
    0xf0, 0x7, 0xf0, 0x0, 0xf8, 0x0, 0x2d, 0x0,
    0xb, 0x40, 0x2, 0xd0, 0x0, 0xb4, 0x0,

    /* U+005A "Z" */
    0x3f, 0xfe, 0x3f, 0xfe, 0x0, 0x3c, 0x0, 0xf4,
    0x2, 0xe0, 0x7, 0xc0, 0xf, 0x0, 0x3c, 0x0,
    0x7f, 0xfe, 0x7f, 0xff,

    /* U+005F "_" */
    0x6a, 0xa9, 0xbf, 0xfd,

    /* U+0061 "a" */
    0x1f, 0xe0, 0x3e, 0xf4, 0x0, 0x38, 0x1f, 0xf8,
    0x38, 0x78, 0x74, 0x38, 0x79, 0xbc, 0x2f, 0x5d,

    /* U+0062 "b" */
    0xf0, 0x3, 0xc0, 0xf, 0x0, 0x3d, 0xf4, 0xfe,
    0xf3, 0xc1, 0xef, 0x3, 0xbc, 0xe, 0xf0, 0x7b,
    0xfb, 0xcf, 0x7d, 0x0,

    /* U+0063 "c" */
    0xb, 0xe0, 0xfa, 0xe3, 0x81, 0x1d, 0x0, 0x74,
    0x0, 0xe0, 0x43, 0xeb, 0x82, 0xf8,

    /* U+0064 "d" */
    0x0, 0x1d, 0x0, 0x1d, 0x0, 0x1d, 0xf, 0x9d,
    0x3e, 0xbd, 0x38, 0x2d, 0x78, 0x1d, 0x78, 0x1d,
    0x38, 0x2d, 0x3e, 0xbd, 0xf, 0x9d,

    /* U+0065 "e" */
    0xb, 0xe0, 0x3e, 0xb8, 0x38, 0x2c, 0x7f, 0xfc,
    0x78, 0x0, 0x38, 0x0, 0x3e, 0xbc, 0xb, 0xe0,

    /* U+0066 "f" */
    0xf, 0x8b, 0x92, 0xc2, 0xfe, 0x7e, 0x4b, 0x2,
    0xc0, 0xb0, 0x2c, 0xb, 0x2, 0xc0,

    /* U+0067 "g" */
    0x0, 0x0, 0x0, 0x3c, 0xf, 0xf4, 0x3d, 0xb8,
    0x38, 0x3c, 0x38, 0x38, 0x1f, 0xf0, 0x34, 0x0,
    0x3e, 0xa4, 0x2f, 0xfd, 0x70, 0xe, 0xb5, 0x6d,
    0x2f, 0xf4,

    /* U+0068 "h" */
    0xf0, 0x3, 0xc0, 0xf, 0x0, 0x3d, 0xf4, 0xfe,
    0xf3, 0xc2, 0xcf, 0xb, 0x7c, 0x2d, 0xf0, 0xb7,
    0xc2, 0xdf, 0xb, 0x40,

    /* U+0069 "i" */
    0x3c, 0xf0, 0xf, 0x3c, 0xf3, 0xcf, 0x3c, 0xf3,
    0xc0,

    /* U+006A "j" */
    0xf, 0xf, 0x0, 0xf, 0xf, 0xf, 0xf, 0xf,
    0xf, 0xf, 0xf, 0xf, 0x2e, 0x3d,

    /* U+006B "k" */
    0xf0, 0x3, 0xc0, 0xf, 0x0, 0x3c, 0x3c, 0xf2,
    0xd3, 0xdd, 0xf, 0xf4, 0x3f, 0xf0, 0xf2, 0xd3,
    0xc3, 0xcf, 0xb, 0x80,

    /* U+006C "l" */
    0xf3, 0xcf, 0x3c, 0xf3, 0xcf, 0x3c, 0xf3, 0xd7,
    0xc0,

    /* U+006D "m" */
    0xf7, 0xd7, 0xe3, 0xe7, 0xf7, 0xcf, 0xb, 0x7,
    0x7c, 0x2c, 0x1d, 0xf0, 0xb0, 0x77, 0xc2, 0xc1,
    0xdf, 0xb, 0x7, 0x7c, 0x2c, 0x1d,

    /* U+006E "n" */
    0xf7, 0xd3, 0xe7, 0xcf, 0xb, 0x3c, 0x2d, 0xf0,
    0xb7, 0xc2, 0xdf, 0xb, 0x7c, 0x2d,

    /* U+006F "o" */
    0xb, 0xe0, 0x3e, 0xb8, 0x38, 0x2c, 0x74, 0x2d,
    0x74, 0x2d, 0x38, 0x2c, 0x3e, 0xb8, 0xb, 0xe0,

    /* U+0070 "p" */
    0xf7, 0xd3, 0xe7, 0xcf, 0x7, 0xbc, 0xe, 0xf0,
    0x3b, 0xc1, 0xef, 0xef, 0x3d, 0xf4, 0xf0, 0x3,
    0xc0, 0xf, 0x0, 0x0,

    /* U+0071 "q" */
    0xf, 0x9d, 0x3e, 0xbd, 0x38, 0x2d, 0x78, 0x1d,
    0x78, 0x1d, 0x38, 0x2d, 0x3e, 0xbd, 0xf, 0x9d,
    0x0, 0x1d, 0x0, 0x1d, 0x0, 0x1d,

    /* U+0072 "r" */
    0xf7, 0x3f, 0xcf, 0x3, 0xc0, 0xf0, 0x3c, 0xf,
    0x3, 0xc0,

    /* U+0073 "s" */
    0x1f, 0xd0, 0xfb, 0xc7, 0x40, 0xf, 0xe0, 0xa,
    0xf0, 0x41, 0xd7, 0xef, 0x7, 0xf4,

    /* U+0074 "t" */
    0x1c, 0x7, 0xb, 0xf9, 0xf9, 0x2c, 0xb, 0x2,
    0xc0, 0xb0, 0x1e, 0x43, 0xe0,

    /* U+0075 "u" */
    0x3c, 0x2c, 0x3c, 0x2c, 0x3c, 0x2c, 0x3c, 0x2c,
    0x3c, 0x2c, 0x3c, 0x2c, 0x3e, 0xbc, 0xf, 0xac,

    /* U+0076 "v" */
    0xb0, 0x2c, 0x74, 0x38, 0x38, 0x34, 0x3c, 0xb0,
    0x1c, 0xf0, 0xe, 0xd0, 0xf, 0xc0, 0xb, 0xc0,

    /* U+0077 "w" */
    0xb0, 0x38, 0x2c, 0x74, 0x7c, 0x3c, 0x38, 0xbc,
    0x38, 0x3c, 0xde, 0x74, 0x2d, 0xcb, 0x70, 0x1e,
    0xc7, 0xb0, 0xf, 0x83, 0xe0, 0xf, 0x43, 0xd0,

    /* U+0078 "x" */
    0x78, 0x3c, 0x2c, 0x74, 0xf, 0xf0, 0xb, 0xc0,
    0xb, 0xc0, 0xe, 0xf0, 0x3c, 0xb4, 0x74, 0x3c,

    /* U+0079 "y" */
    0xb0, 0x2c, 0x74, 0x38, 0x38, 0x34, 0x3c, 0xb0,
    0x1c, 0xf0, 0xe, 0xd0, 0xf, 0xc0, 0xb, 0xc0,
    0x7, 0x80, 0x1f, 0x0, 0x3e, 0x0,

    /* U+007A "z" */
    0x7f, 0xf4, 0xab, 0xd0, 0x1e, 0x0, 0xf0, 0xf,
    0x0, 0xb4, 0x7, 0xea, 0x5f, 0xfe,

    /* U+00B0 "°" */
    0x0, 0x1, 0xf8, 0x39, 0xe3, 0xb, 0x34, 0xe1,
    0xfc, 0x0, 0x0
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 53, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 0, .adv_w = 69, .box_w = 3, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 8, .adv_w = 58, .box_w = 2, .box_h = 5, .ofs_x = 1, .ofs_y = 6},
    {.bitmap_index = 11, .adv_w = 67, .box_w = 4, .box_h = 5, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 16, .adv_w = 90, .box_w = 5, .box_h = 2, .ofs_x = 0, .ofs_y = 4},
    {.bitmap_index = 19, .adv_w = 67, .box_w = 4, .box_h = 3, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 22, .adv_w = 98, .box_w = 6, .box_h = 14, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 43, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 63, .adv_w = 134, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 86, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 106, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 126, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 146, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 166, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 186, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 206, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 226, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 246, .adv_w = 71, .box_w = 3, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 252, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 270, .adv_w = 151, .box_w = 10, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 295, .adv_w = 149, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 315, .adv_w = 144, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 338, .adv_w = 154, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 358, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 376, .adv_w = 129, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 394, .adv_w = 159, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 417, .adv_w = 161, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 437, .adv_w = 95, .box_w = 6, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 452, .adv_w = 122, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 470, .adv_w = 152, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 493, .adv_w = 117, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 508, .adv_w = 183, .box_w = 10, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 533, .adv_w = 161, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 553, .adv_w = 159, .box_w = 10, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 578, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 598, .adv_w = 159, .box_w = 10, .box_h = 13, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 631, .adv_w = 149, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 651, .adv_w = 137, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 671, .adv_w = 130, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 691, .adv_w = 155, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 711, .adv_w = 143, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 734, .adv_w = 213, .box_w = 13, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 767, .adv_w = 147, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 790, .adv_w = 142, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 813, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 833, .adv_w = 125, .box_w = 8, .box_h = 2, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 837, .adv_w = 125, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 853, .adv_w = 134, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 873, .adv_w = 115, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 887, .adv_w = 134, .box_w = 8, .box_h = 11, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 909, .adv_w = 125, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 925, .adv_w = 78, .box_w = 5, .box_h = 11, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 939, .adv_w = 122, .box_w = 8, .box_h = 13, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 965, .adv_w = 132, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 985, .adv_w = 62, .box_w = 3, .box_h = 11, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 994, .adv_w = 62, .box_w = 4, .box_h = 14, .ofs_x = -1, .ofs_y = -3},
    {.bitmap_index = 1008, .adv_w = 126, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1028, .adv_w = 66, .box_w = 3, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1037, .adv_w = 199, .box_w = 11, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1059, .adv_w = 132, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1073, .adv_w = 126, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1089, .adv_w = 134, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1109, .adv_w = 134, .box_w = 8, .box_h = 11, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1131, .adv_w = 88, .box_w = 5, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1141, .adv_w = 112, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1155, .adv_w = 84, .box_w = 5, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1168, .adv_w = 132, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1184, .adv_w = 117, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1200, .adv_w = 183, .box_w = 12, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1224, .adv_w = 122, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1240, .adv_w = 117, .box_w = 8, .box_h = 11, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1262, .adv_w = 112, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1276, .adv_w = 105, .box_w = 6, .box_h = 7, .ofs_x = 0, .ofs_y = 4}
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
        .range_start = 176, .range_length = 1, .glyph_id_start = 73,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    }
};

/*-----------------
 *    KERNING
 *----------------*/


/*Map glyph_ids to kern left classes*/
static const uint8_t kern_left_class_mapping[] =
{
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 1, 2, 3, 4,
    5, 6, 7, 0, 8, 9, 10, 11,
    0, 0, 0, 12, 0, 13, 14, 15,
    16, 17, 18, 19, 20, 21, 0, 22,
    23, 24, 0, 25, 26, 27, 28, 29,
    30, 31, 32, 28, 28, 33, 23, 34,
    35, 36, 37, 38, 39, 40, 41, 42,
    43, 0
};

/*Map glyph_ids to kern right classes*/
static const uint8_t kern_right_class_mapping[] =
{
    0, 0, 1, 2, 3, 4, 3, 5,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 6, 0, 7, 0, 8, 0,
    0, 0, 8, 0, 9, 10, 0, 0,
    0, 0, 8, 0, 8, 0, 11, 12,
    13, 14, 15, 16, 17, 18, 19, 20,
    0, 21, 22, 21, 23, 24, 0, 25,
    26, 0, 27, 28, 28, 21, 29, 22,
    28, 30, 31, 32, 33, 34, 35, 36,
    37, 0
};

/*Kern values between classes*/
static const int8_t kern_class_values[] =
{
    0, -11, 4, -4, 0, 0, 2, -6,
    0, -2, 0, -15, -5, -11, -4, 1,
    -15, 0, 3, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -3, 0,
    -6, -4, 0, -3, 2, 0, 0, -3,
    0, -5, 0, -3, 0, 0, -2, 0,
    -6, 0, -6, -2, -5, -9, 0, -14,
    0, 0, 0, -1, -1, 0, 0, 0,
    0, 0, 0, -1, 0, -2, -1, -2,
    -2, 0, 0, 1, 0, -3, -3, 0,
    -1, -3, 0, 0, 0, 0, 0, 0,
    0, -3, -2, 0, -8, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -2, -8, 3, -8, 0, -7, 0, 0,
    -6, 0, -6, 0, -6, -4, -6, -9,
    -5, -5, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -4, 0, 0,
    0, -1, 0, 0, -1, 0, 0, 0,
    -2, -2, 0, -1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 1, -21, 0, -16, 0, -17,
    -6, 0, -15, 0, 0, 0, 0, 0,
    0, 0, 0, -31, -9, -7, -7, -1,
    -10, 0, -2, 0, -6, -6, -8, -3,
    -6, -4, -3, -9, -4, -5, 0, -2,
    0, 2, 0, 0, 0, 0, 0, -2,
    0, -9, 0, -6, -2, -2, -9, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -7, 0,
    0, 0, 0, 0, 0, 0, -1, 0,
    0, 0, 0, 0, 0, 1, 0, -1,
    -1, 0, 0, 0, 0, 0, 0, 0,
    -1, 0, 0, -1, 0, 0, -1, 0,
    0, 0, -5, 0, -6, 0, -4, 0,
    0, -2, 0, 0, 0, 0, 0, -3,
    0, 0, -17, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, -2, 2,
    -11, 0, 0, 0, -8, 0, -4, -2,
    -5, 0, -5, -2, 0, -4, 0, 0,
    -2, -6, -6, -4, -2, 0, 0, -2,
    -2, -2, 0, -6, -4, -4, -4, -1,
    -4, 2, 0, -19, 5, -8, 3, 0,
    4, -8, 0, 0, 0, -16, -7, -15,
    -8, 0, -19, 0, 5, 1, -2, -2,
    0, 0, 0, 0, 0, 0, 0, 0,
    -4, -1, -11, -7, 2, -8, 3, 0,
    1, -22, 0, -17, 0, -15, 0, 0,
    -14, -2, 0, 0, -1, -1, -6, -4,
    -6, -32, -3, -4, -4, 0, -7, 0,
    0, 0, -2, -3, -3, 0, 0, 0,
    1, -3, 0, 0, 0, 0, 0, -3,
    -4, 0, 0, -2, 0, -7, 0, -5,
    -3, -6, -3, 0, -9, 0, 0, -2,
    -3, -3, 0, -6, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -1,
    0, 0, 0, 0, 3, -6, 0, 0,
    0, 0, 0, -3, -4, 0, -3, -3,
    0, -7, 0, -12, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -1,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, -9, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -7, 0, -8,
    0, -5, 0, 0, -3, 0, 0, 0,
    0, 0, 0, 0, 0, -14, 0, 0,
    0, 0, -2, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -6, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 3, -8,
    -2, -9, 0, -5, -4, 0, -9, 0,
    2, 0, 1, 1, 0, 0, -1, -11,
    -5, -5, -5, 0, -4, 0, -1, 0,
    -2, -1, -2, 0, -1, 0, -2, -2,
    0, -2, 0, 0, 0, 0, 0, -3,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -11, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 7, -9,
    0, 0, 0, -4, 0, -1, 0, 0,
    0, -1, -1, 0, -2, 0, 3, 0,
    -1, -1, 0, 0, 0, 0, 0, 0,
    0, 0, -2, -1, 0, 0, 0, -1,
    0, 0, -3, 2, -1, 4, 0, 2,
    0, 0, 0, 0, -16, 0, -7, -2,
    0, -10, 1, 2, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -1,
    0, -2, -1, 0, -2, 0, 0, -4,
    -4, 2, 0, 0, 0, 0, -1, 0,
    0, -15, 0, -8, -5, -4, -12, -1,
    -12, 0, 0, 0, -1, 0, 0, 0,
    0, 0, 0, 0, -1, 0, -2, -2,
    -3, -2, -2, 0, 0, 0, 0, 0,
    0, 2, 0, 0, 1, 0, -10, 0,
    -6, -2, 0, -10, 1, -7, 0, -1,
    -1, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -4, -4, 2, 0, 0, 0, 0,
    -1, 0, -2, -15, 0, -8, -4, -4,
    -12, -1, -13, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -2, -1, -3, -1, -1, 4, 7, -7,
    0, -4, 0, -1, 3, 0, -5, 0,
    6, 0, 6, 5, 3, 6, 0, -14,
    0, -1, -1, 1, -1, 2, 0, 0,
    0, 0, 0, 0, 0, 2, 0, 0,
    2, 0, 0, 1, 2, 0, 5, 0,
    5, 0, 0, -2, 0, -2, 0, -2,
    0, 2, -2, 2, 12, 0, -1, -1,
    0, 1, 0, 5, 0, 0, 0, 0,
    0, -1, 0, 0, 0, 1, 0, 0,
    -3, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -12, 0, -8, -5, 0, -12,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, -2,
    -1, 0, -2, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, -2, 0, 0,
    0, 0, 0, 0, -3, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -9, 0, -6, -2,
    0, -1, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, -9, 0, 0, 3, -3, 0, -1,
    -1, -7, 0, -4, -2, 0, -11, 3,
    4, 0, -5, -4, 0, -1, 0, 0,
    0, 0, 0, -2, -2, -2, -3, -1,
    0, -1, 0, 0, 0, 2, -2, 0,
    0, 4, 0, 0, 2, 0, -3, 0,
    -1, 0, 3, -4, 3, 5, 0, 0,
    0, 0, 0, 0, 0, -2, 0, 0,
    0, -1, 0, -2, -1, 0, -2, 1,
    0, -4, -4, 2, 0, 0, 0, 0,
    -1, 0, 0, -15, 0, -8, -5, -4,
    -13, -1, -13, 0, 0, 0, -1, 0,
    0, 0, 0, 0, 0, 0, -1, 0,
    -2, -2, -3, -2, -2, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    -9, 0, -6, -2, 0, -9, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 7, -18, -1, -4, 0,
    -8, 2, 0, -5, 2, -2, 0, 0,
    1, -4, -4, -2, -18, -2, -1, -1,
    2, -4, 0, 0, 0, 0, 0, 0,
    1, 0, 2, 1, 0, 2, 0, 0,
    -2, -2, -1, 0, 0, 0, 0, 0,
    -1, 0, -15, 0, -7, 0, -5, -11,
    0, -9, 0, 0, 0, -1, -1, 0,
    0, 0, 0, 0, -2, -2, 0, -3,
    -2, -4, -3, -2, 0, 0, 0, -3,
    0, 0, 1, 0, 0, 0, 0, -5,
    0, 0, 0, 0, -4, 0, 4, 0,
    -1, -1, -1, -1, 0, 0, 0, 0,
    0, 0, -1, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -10, 0, -5, -2,
    0, -11, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 5,
    -11, -1, -3, 0, -6, 0, -1, -5,
    0, -6, 0, -2, 0, 0, -7, 0,
    -16, -2, -2, -2, 1, -3, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, -1, 0, 4, -8, -1, 0,
    0, -4, 0, 0, -5, 0, -8, 0,
    -2, -2, 0, -8, 0, -11, -3, -2,
    -2, 0, -4, 0, 0, 0, 0, 0,
    -1, 0, 0, 0, 0, 0, 0, 0,
    0, 1, 0, -8, 0, 0, 0, 0,
    0, -2, 0, -9, 0, -2, -2, 0,
    -8, 0, 4, 0, -3, -3, 0, 0,
    0, 0, 0, 0, 0, -1, 0, 0,
    0, 0, 0, 0, 0, 0, 4, -11,
    -1, -1, 0, -3, 0, -1, -6, 0,
    -7, 0, -2, 0, 0, -7, 0, -18,
    -3, -2, -2, 1, -5, 0, 0, 0,
    0, 0, -2, 0, 0, 0, 0, 0,
    0, -1, 0, 1, 2, -4, 0, 0,
    2, 0, 0, 0, 0, -8, 0, -2,
    -1, 2, -6, 0, 1, 0, -2, -2,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0
};


/*Collect the kern class' data in one place*/
static const lv_font_fmt_txt_kern_classes_t kern_classes =
{
    .class_pair_values   = kern_class_values,
    .left_class_mapping  = kern_left_class_mapping,
    .right_class_mapping = kern_right_class_mapping,
    .left_class_cnt      = 43,
    .right_class_cnt     = 37,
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
    .bpp = 2,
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
const lv_font_t font_formal_14 = {
#else
lv_font_t font_formal_14 = {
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



#endif /*#if FONT_FORMAL_14*/

