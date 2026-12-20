#ifndef __VGA_H__
#define __VGA_H__

#include <stdint.h>
#include "vga_palette256.h"

// these colours are the defaults,
// that the VGA is initialised with.
// THESE ARE NOT VALID ONCE THE FULL
// 256-COLOUR PALETTE IS LOADED
enum vga_colour {
	VGA_COLOUR_BLACK = 0,
	VGA_COLOUR_BLUE = 1,
	VGA_COLOUR_GREEN = 2,
	VGA_COLOUR_CYAN = 3,
	VGA_COLOUR_RED = 4,
	VGA_COLOUR_MAGENTA = 5,
	VGA_COLOUR_BROWN = 6,
	VGA_COLOUR_LIGHT_GREY = 7,
	VGA_COLOUR_DARK_GREY = 8,
	VGA_COLOUR_LIGHT_BLUE = 9,
	VGA_COLOUR_LIGHT_GREEN = 10,
	VGA_COLOUR_LIGHT_CYAN = 11,
	VGA_COLOUR_LIGHT_RED = 12,
	VGA_COLOUR_LIGHT_MAGENTA = 13,
	VGA_COLOUR_LIGHT_BROWN = 14,
	VGA_COLOUR_WHITE = 15,
};

// general VGA config struct
#define VGA_DAC_ADDR_WRITE_MODE_ADDR 0x3C8
#define VGA_DAC_ADDR_READ_MODE_ADDR 0x3C7 // write only
#define VGA_DAC_DATA_ADDR 0x3C9
#define VGA_DAC_STATE_ADDR 0x3C7 // read only

struct vga_regs_t
{
	// htl = horizontal
	// vert	= vertical
	// ctl = control
	// misc = miscellaneous
	// sel = select
	// clk = clock
	// char = character
	// mem = memory
	// loc = location

#define VGA_ATTRIB_MODE_CTL_ADDR 0x3C0
#define VGA_ATTRIB_MODE_CTL_IDX 0x10
	uint8_t attrib_mode_ctl;
#define VGA_OVERSCAN_ADDR 0x3C0
#define VGA_OVERSCAN_IDX 0x11
	uint8_t overscan;
#define VGA_COLOUR_PLANE_ENABLE_ADDR 0x3C0
#define VGA_COLOUR_PLANE_ENABLE_IDX 0x12
	uint8_t colour_plane_enable;
#define VGA_HTL_PAN_ADDR 0x3C0
#define VGA_HTL_PAN_IDX 0x13
	uint8_t htl_pan;
#define VGA_COLOUR_SEL_ADDR 0x3C0
#define VGA_COLOUR_SEL_IDX 0x14
	uint8_t colour_sel;
#define VGA_MISC_OUT_WRITE_ADDR 0x3C2
#define VGA_MISC_OUT_READ_ADDR 0x3CC
	uint8_t misc_out;
#define VGA_CLK_MODE_ADDR 0x3C4
#define VGA_CLK_MODE_IDX 0x01
	uint8_t clk_mode;
#define VGA_ENABLE_SR_ADDR 0x3C4
#define VGA_ENABLE_SR_IDX 0x02
	uint8_t enable_sr;
#define VGA_CHAR_SEL_ADDR 0x3C4
#define VGA_CHAR_SEL_IDX 0x03
	uint8_t char_sel;
#define VGA_MEM_MODE_ADDR 0x3C4
#define VGA_MEM_MODE_IDX 0x04
	uint8_t mem_mode;
#define VGA_GFX_MODE_ADDR 0x3CE
#define VGA_GFX_MODE_IDX 0x05
	uint8_t gfx_mode;
#define VGA_MISC_ADDR 0x3CE
#define VGA_MISC_IDX 0x06
	uint8_t misc;
#define VGA_HTL_TOTAL_ADDR 0x3D4
#define VGA_HTL_TOTAL_IDX 0x00
	uint8_t htl_total;
#define VGA_HTL_DISP_ENABLE_END_ADDR 0x3D4
#define VGA_HTL_DISP_ENABLE_END_IDX 0x01
	uint8_t htl_disp_enable_end;
#define VGA_HTL_BLANK_START_ADDR 0x3D4
#define VGA_HTL_BLANK_START_IDX 0x02
	uint8_t htl_blank_start;
#define VGA_HTL_BLANK_END_ADDR 0x3D4
#define VGA_HTL_BLANK_END_IDX 0x03
	uint8_t htl_blank_end;
#define VGA_HTL_RETRACE_START_ADDR 0x3D4
#define VGA_HTL_RETRACE_START_IDX 0x04
	uint8_t htl_retrace_start;
#define VGA_HTL_RETRACE_END_ADDR 0x3D4
#define VGA_HTL_RETRACE_END_IDX 0x05
	uint8_t htl_retrace_end;
#define VGA_VERT_TOTAL_ADDR 0x3D4
#define VGA_VERT_TOTAL_IDX 0x06
	uint8_t vert_total;
#define VGA_OVERFLOW_ADDR 0x3D4
#define VGA_OVERFLOW_IDX 0x07
	uint8_t overflow;
#define VGA_PRESET_ROW_SCAN_ADDR 0x3D4
#define VGA_PRESET_ROW_SCAN_IDX 0x08
	uint8_t preset_row_scan;
#define VGA_MAX_SCAN_LINE_ADDR 0x3D4
#define VGA_MAX_SCAN_LINE_IDX 0x09
	uint8_t max_scan_line;
#define VGA_VERT_RETRACE_START_ADDR 0x3D4
#define VGA_VERT_RETRACE_START_IDX 0x10
	uint8_t vert_retrace_start;
#define VGA_VERT_RETRACE_END_ADDR 0x3D4
#define VGA_VERT_RETRACE_END_IDX 0x11
	uint8_t vert_retrace_end;
#define VGA_VERT_DISPLAY_ENABLE_END_ADDR 0x3D4
#define VGA_VERT_DISPLAY_ENABLE_END_IDX 0x12
	uint8_t vert_display_enable_end;
#define VGA_LOGICAL_WIDTH_ADDR 0x3D4
#define VGA_LOGICAL_WIDTH_IDX 0x13
	uint8_t logical_width;
#define VGA_UNDERLINE_LOC_ADDR 0x3D4
#define VGA_UNDERLINE_LOC_IDX 0x14
	uint8_t underline_loc;
#define VGA_VERT_BLANK_START_ADDR 0x3D4
#define VGA_VERT_BLANK_START_IDX 0x15
	uint8_t vert_blank_start;
#define VGA_VERT_BLANK_END_ADDR 0x3D4
#define VGA_VERT_BLANK_END_IDX 0x16
	uint8_t vert_blank_end;
#define VGA_CRT_MODE_CTL_ADDR 0x3D4
#define VGA_CRT_MODE_CTL_IDX 0x17
	uint8_t crt_mode_ctl;
};

// text mode 0x03 functions

static inline uint8_t vga_entry_colour(enum vga_colour fg, enum vga_colour bg)
{
	return fg | bg << 4;
}

static inline uint16_t vga_entry(unsigned char uc, uint8_t colour)
{
	return (uint16_t) uc | (uint16_t) colour << 8;
}

// general functions

struct vga_regs_t read_vga_registers();
void write_vga_registers(const struct vga_regs_t* data);

// idempotent
void vga_disable_display();

// idempotent
void vga_enable_display();

// protects/unprotects the CRT controller register file
void vga_unlock_crtc(); void vga_lock_crtc();

// these registers (@0x3C0) are accessed in a special way
// http://www.osdever.net/FreeVGA/vga/vgareg.htm#attribute
uint8_t vga_read_attrib_reg(uint8_t idx);
void vga_write_attrib_reg(uint8_t idx, uint8_t data);

// hard-coded register settings from
// https://wiki.osdev.org/index.php?title=VGA_Hardware&oldid=29339
void set_vga_mode_0x13();
void vga_draw_cool_pattern(); // :)

// write/read the DAC palette at specific address
struct vga_colour_t vga_read_palette(uint8_t entry);
void vga_write_palette(uint8_t entry, struct vga_colour_t new_col);

// writes the full 256 0x13 mode palette
void vga_write_palette256();

void vga_draw_image(int sx, int sy, int w, int h, uint8_t *buf);
void vga_draw_pixel(int x, int y, uint8_t color);

#endif // __VGA_H__
 