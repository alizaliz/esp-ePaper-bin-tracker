/*******************************************************************************
 * Size: 16 px
 * Bpp: 1
 * Opts: --no-compress --format lvgl --bpp 1 --lv-include lvgl.h --font tools/fonts/.cache/PressStart2P-Regular.ttf --size 16 --symbols 0123456789-° --lv-font-name font_arcade_16 -o components/theme_arcade/font_arcade_16.c
 ******************************************************************************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl.h"
#endif

#ifndef FONT_ARCADE_16
#define FONT_ARCADE_16 1
#endif

#if FONT_ARCADE_16

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+002D "-" */
    0xff, 0xff, 0xff,

    /* U+0030 "0" */
    0xf, 0xc0, 0x3f, 0x3, 0xf, 0xc, 0x3c, 0xf0,
    0x3f, 0xc0, 0xff, 0x3, 0xfc, 0xf, 0xf0, 0x3f,
    0xc0, 0xf3, 0xc3, 0xf, 0xc, 0xf, 0xc0, 0x3f,
    0x0,

    /* U+0031 "1" */
    0xf, 0x0, 0xf0, 0x3f, 0x3, 0xf0, 0xf, 0x0,
    0xf0, 0xf, 0x0, 0xf0, 0xf, 0x0, 0xf0, 0xf,
    0x0, 0xf0, 0xff, 0xff, 0xff,

    /* U+0032 "2" */
    0x3f, 0xf0, 0xff, 0xcf, 0x3, 0xfc, 0xf, 0x0,
    0xfc, 0x3, 0xf0, 0xff, 0x3, 0xfc, 0x3f, 0xc0,
    0xff, 0xf, 0xc0, 0x3f, 0x0, 0xff, 0xff, 0xff,
    0xf0,

    /* U+0033 "3" */
    0x3f, 0xfc, 0xff, 0xf0, 0xf, 0x0, 0x3c, 0x3,
    0xc0, 0xf, 0x0, 0xff, 0x3, 0xfc, 0x0, 0x3c,
    0x0, 0xff, 0x3, 0xfc, 0xf, 0x3f, 0xf0, 0xff,
    0xc0,

    /* U+0034 "4" */
    0x3, 0xf0, 0xf, 0xc0, 0xff, 0x3, 0xfc, 0x3c,
    0xf0, 0xf3, 0xcf, 0xf, 0x3c, 0x3c, 0xff, 0xff,
    0xff, 0xf0, 0xf, 0x0, 0x3c, 0x0, 0xf0, 0x3,
    0xc0,

    /* U+0035 "5" */
    0xff, 0xf3, 0xff, 0xcf, 0x0, 0x3c, 0x0, 0xff,
    0xf3, 0xff, 0xc0, 0x3, 0xc0, 0xf, 0x0, 0x3c,
    0x0, 0xff, 0x3, 0xfc, 0xf, 0x3f, 0xf0, 0xff,
    0xc0,

    /* U+0036 "6" */
    0xf, 0xf0, 0x3f, 0xc3, 0xc0, 0xf, 0x0, 0xf0,
    0x3, 0xc0, 0xf, 0xff, 0x3f, 0xfc, 0xf0, 0x3f,
    0xc0, 0xff, 0x3, 0xfc, 0xf, 0x3f, 0xf0, 0xff,
    0xc0,

    /* U+0037 "7" */
    0xff, 0xff, 0xff, 0xff, 0x3, 0xfc, 0xf, 0x0,
    0xf0, 0x3, 0xc0, 0x3c, 0x0, 0xf0, 0xf, 0x0,
    0x3c, 0x0, 0xf0, 0x3, 0xc0, 0xf, 0x0, 0x3c,
    0x0,

    /* U+0038 "8" */
    0x3f, 0xc0, 0xff, 0xf, 0x3, 0x3c, 0xc, 0xfc,
    0x33, 0xf0, 0xc3, 0xfc, 0xf, 0xf0, 0xc3, 0xff,
    0xf, 0xfc, 0x3, 0xf0, 0xf, 0x3f, 0xf0, 0xff,
    0xc0,

    /* U+0039 "9" */
    0x3f, 0xf0, 0xff, 0xcf, 0x3, 0xfc, 0xf, 0xf0,
    0x3f, 0xc0, 0xf3, 0xff, 0xcf, 0xff, 0x0, 0x3c,
    0x0, 0xf0, 0xf, 0x0, 0x3c, 0x3f, 0xc0, 0xff,
    0x0,

    /* U+00B0 "°" */
    0x30, 0xcc, 0xf3, 0x30, 0xc0
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 256, .box_w = 12, .box_h = 2, .ofs_x = 2, .ofs_y = 8},
    {.bitmap_index = 3, .adv_w = 256, .box_w = 14, .box_h = 14, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 28, .adv_w = 256, .box_w = 12, .box_h = 14, .ofs_x = 2, .ofs_y = 2},
    {.bitmap_index = 49, .adv_w = 256, .box_w = 14, .box_h = 14, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 74, .adv_w = 256, .box_w = 14, .box_h = 14, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 99, .adv_w = 256, .box_w = 14, .box_h = 14, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 124, .adv_w = 256, .box_w = 14, .box_h = 14, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 149, .adv_w = 256, .box_w = 14, .box_h = 14, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 174, .adv_w = 256, .box_w = 14, .box_h = 14, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 199, .adv_w = 256, .box_w = 14, .box_h = 14, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 224, .adv_w = 256, .box_w = 14, .box_h = 14, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 249, .adv_w = 256, .box_w = 6, .box_h = 6, .ofs_x = 4, .ofs_y = 10}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/

static const uint16_t unicode_list_0[] = {
    0x0, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9,
    0xa, 0xb, 0xc, 0x83
};

/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 45, .range_length = 132, .glyph_id_start = 1,
        .unicode_list = unicode_list_0, .glyph_id_ofs_list = NULL, .list_length = 12, .type = LV_FONT_FMT_TXT_CMAP_SPARSE_TINY
    }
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
    .kern_dsc = NULL,
    .kern_scale = 0,
    .cmap_num = 1,
    .bpp = 1,
    .kern_classes = 0,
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
const lv_font_t font_arcade_16 = {
#else
lv_font_t font_arcade_16 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 14,          /*The maximum line height required by the font*/
    .base_line = -2,             /*Baseline measured from the bottom of the line*/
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



#endif /*#if FONT_ARCADE_16*/

