#include "vga.h"

#include "mem.h"
#include "x86_64/io.h"

extern void delay();

struct vga_regs_t read_vga_registers()
{
	struct vga_regs_t out;

	out.attrib_mode_ctl			= vga_read_attrib_reg(VGA_ATTRIB_MODE_CTL_IDX);
	out.overscan			    = vga_read_attrib_reg(VGA_OVERSCAN_IDX);
	out.colour_plane_enable	    = vga_read_attrib_reg(VGA_COLOUR_PLANE_ENABLE_IDX);
	out.htl_pan					= vga_read_attrib_reg(VGA_HTL_PAN_IDX);
	out.colour_sel				= vga_read_attrib_reg(VGA_COLOUR_SEL_IDX);

	// -------------------------------------------------

	out.misc_out = inb(VGA_MISC_OUT_READ_ADDR);

	// -------------------------------------------------
	uint8_t save = inb(0x3C4);

	outb(VGA_CLK_MODE_ADDR, VGA_CLK_MODE_IDX);
	out.clk_mode = inb(VGA_CLK_MODE_ADDR + 1);

	outb(VGA_ENABLE_SR_ADDR, VGA_ENABLE_SR_IDX);
	out.enable_sr = inb(VGA_ENABLE_SR_ADDR + 1);

	outb(VGA_CHAR_SEL_ADDR, VGA_CHAR_SEL_IDX);
	out.char_sel = inb(VGA_CHAR_SEL_ADDR + 1);
	
	outb(VGA_MEM_MODE_ADDR, VGA_MEM_MODE_IDX);
	out.mem_mode = inb(VGA_MEM_MODE_ADDR + 1);

	outb(0x3C4, save);

	// --------------------------------------------------

	save = inb(0x3CE);
	outb(VGA_GFX_MODE_ADDR, VGA_GFX_MODE_IDX);
	out.gfx_mode = inb(VGA_GFX_MODE_ADDR + 1);

	outb(VGA_MISC_ADDR, VGA_MISC_IDX);
	out.misc = inb(VGA_MISC_ADDR + 1);
	outb(0x3CE, save);

	// --------------------------------------------------
	save = inb(0x3D4);

	outb(VGA_HTL_TOTAL_ADDR, VGA_HTL_TOTAL_IDX);
	out.htl_total = inb(VGA_HTL_TOTAL_ADDR + 1);

	outb(VGA_HTL_DISP_ENABLE_END_ADDR, VGA_HTL_DISP_ENABLE_END_IDX);
	out.htl_disp_enable_end = inb(VGA_HTL_DISP_ENABLE_END_ADDR + 1);

	outb(VGA_HTL_BLANK_START_ADDR, VGA_HTL_BLANK_START_IDX);
	out.htl_blank_start = inb(VGA_HTL_BLANK_START_ADDR + 1);

	outb(VGA_HTL_BLANK_END_ADDR, VGA_HTL_BLANK_END_IDX);
	out.htl_blank_end = inb(VGA_HTL_BLANK_END_ADDR + 1);

	outb(VGA_HTL_RETRACE_START_ADDR, VGA_HTL_RETRACE_START_IDX);
	out.htl_retrace_start = inb(VGA_HTL_RETRACE_START_ADDR + 1);

	outb(VGA_HTL_RETRACE_END_ADDR, VGA_HTL_RETRACE_END_IDX);
	out.htl_retrace_end = inb(VGA_HTL_RETRACE_END_ADDR + 1);

	outb(VGA_VERT_TOTAL_ADDR, VGA_VERT_TOTAL_IDX);
	out.vert_total = inb(VGA_VERT_TOTAL_ADDR + 1);

	outb(VGA_OVERFLOW_ADDR, VGA_OVERFLOW_IDX);
	out.overflow = inb(VGA_OVERFLOW_ADDR + 1);

	outb(VGA_PRESET_ROW_SCAN_ADDR, VGA_PRESET_ROW_SCAN_IDX);
	out.preset_row_scan = inb(VGA_PRESET_ROW_SCAN_ADDR + 1);

	outb(VGA_MAX_SCAN_LINE_ADDR, VGA_MAX_SCAN_LINE_IDX);
	out.max_scan_line = inb(VGA_MAX_SCAN_LINE_ADDR + 1);

	outb(VGA_VERT_RETRACE_START_ADDR, VGA_VERT_RETRACE_START_IDX);
	out.vert_retrace_start = inb(VGA_VERT_RETRACE_START_ADDR + 1);

	outb(VGA_VERT_RETRACE_END_ADDR, VGA_VERT_RETRACE_END_IDX);
	out.vert_retrace_end = inb(VGA_VERT_RETRACE_END_ADDR + 1);

	outb(VGA_VERT_DISPLAY_ENABLE_END_ADDR, VGA_VERT_DISPLAY_ENABLE_END_IDX);
	out.vert_display_enable_end = inb(VGA_VERT_DISPLAY_ENABLE_END_ADDR + 1);

	outb(VGA_LOGICAL_WIDTH_ADDR, VGA_LOGICAL_WIDTH_IDX);
	out.logical_width = inb(VGA_LOGICAL_WIDTH_ADDR + 1);

	outb(VGA_UNDERLINE_LOC_ADDR, VGA_UNDERLINE_LOC_IDX);
	out.underline_loc = inb(VGA_UNDERLINE_LOC_ADDR + 1);

	outb(VGA_VERT_BLANK_START_ADDR, VGA_VERT_BLANK_START_IDX);
	out.vert_blank_start = inb(VGA_VERT_BLANK_START_ADDR + 1);

	outb(VGA_VERT_BLANK_END_ADDR, VGA_VERT_BLANK_END_IDX);
	out.vert_blank_end = inb(VGA_VERT_BLANK_END_ADDR + 1);

	outb(VGA_CRT_MODE_CTL_ADDR, VGA_CRT_MODE_CTL_IDX);
	out.crt_mode_ctl = inb(VGA_CRT_MODE_CTL_ADDR + 1);
	outb(0x3D4, save);

	return out;
}

void write_vga_registers(const struct vga_regs_t* data)
{
	vga_write_attrib_reg(VGA_ATTRIB_MODE_CTL_IDX,		data->attrib_mode_ctl);
	vga_write_attrib_reg(VGA_OVERSCAN_IDX,				data->overscan);
	vga_write_attrib_reg(VGA_COLOUR_PLANE_ENABLE_IDX,   data->colour_plane_enable);
	vga_write_attrib_reg(VGA_HTL_PAN_IDX,				data->htl_pan);
	vga_write_attrib_reg(VGA_COLOUR_SEL_IDX,			data->colour_sel);

	// -------------------------------------------------

	outb(VGA_MISC_OUT_WRITE_ADDR, data->misc_out);

	// -------------------------------------------------
	uint8_t save = inb(0x3C4);

	outb(VGA_CLK_MODE_ADDR, VGA_CLK_MODE_IDX);
	outb(VGA_CLK_MODE_ADDR + 1, data->clk_mode);

	outb(VGA_ENABLE_SR_ADDR, VGA_ENABLE_SR_IDX);
	outb(VGA_ENABLE_SR_ADDR + 1, data->enable_sr);

	outb(VGA_CHAR_SEL_ADDR, VGA_CHAR_SEL_IDX);
	outb(VGA_CHAR_SEL_ADDR + 1, data->char_sel);
	
	outb(VGA_MEM_MODE_ADDR, VGA_MEM_MODE_IDX);
	outb(VGA_MEM_MODE_ADDR + 1, data->mem_mode);

	outb(0x3C4, save);

	// --------------------------------------------------

	save = inb(0x3CE);
	outb(VGA_GFX_MODE_ADDR, VGA_GFX_MODE_IDX);
	outb(VGA_GFX_MODE_ADDR + 1, data->gfx_mode);

	outb(VGA_MISC_ADDR, VGA_MISC_IDX);
	outb(VGA_MISC_ADDR + 1, data->misc);
	outb(0x3CE, save);

	// --------------------------------------------------
	save = inb(0x3D4);

	outb(VGA_HTL_TOTAL_ADDR, VGA_HTL_TOTAL_IDX);
	outb(VGA_HTL_TOTAL_ADDR + 1, data->htl_total);

	outb(VGA_HTL_DISP_ENABLE_END_ADDR, VGA_HTL_DISP_ENABLE_END_IDX);
	outb(VGA_HTL_DISP_ENABLE_END_ADDR + 1, data->htl_disp_enable_end);

	outb(VGA_HTL_BLANK_START_ADDR, VGA_HTL_BLANK_START_IDX);
	outb(VGA_HTL_BLANK_START_ADDR + 1, data->htl_blank_start);

	outb(VGA_HTL_BLANK_END_ADDR, VGA_HTL_BLANK_END_IDX);
	outb(VGA_HTL_BLANK_END_ADDR + 1, data->htl_blank_end);

	outb(VGA_HTL_RETRACE_START_ADDR, VGA_HTL_RETRACE_START_IDX);
	outb(VGA_HTL_RETRACE_START_ADDR + 1, data->htl_retrace_start);

	outb(VGA_HTL_RETRACE_END_ADDR, VGA_HTL_RETRACE_END_IDX);
	outb(VGA_HTL_RETRACE_END_ADDR + 1, data->htl_retrace_end);

	outb(VGA_VERT_TOTAL_ADDR, VGA_VERT_TOTAL_IDX);
	outb(VGA_VERT_TOTAL_ADDR + 1, data->vert_total);

	outb(VGA_OVERFLOW_ADDR, VGA_OVERFLOW_IDX);
	outb(VGA_OVERFLOW_ADDR + 1, data->overflow);

	outb(VGA_PRESET_ROW_SCAN_ADDR, VGA_PRESET_ROW_SCAN_IDX);
	outb(VGA_PRESET_ROW_SCAN_ADDR + 1, data->preset_row_scan);

	outb(VGA_MAX_SCAN_LINE_ADDR, VGA_MAX_SCAN_LINE_IDX);
	outb(VGA_MAX_SCAN_LINE_ADDR + 1, data->max_scan_line);

	outb(VGA_VERT_RETRACE_START_ADDR, VGA_VERT_RETRACE_START_IDX);
	outb(VGA_VERT_RETRACE_START_ADDR + 1, data->vert_retrace_start);

	outb(VGA_VERT_RETRACE_END_ADDR, VGA_VERT_RETRACE_END_IDX);
	outb(VGA_VERT_RETRACE_END_ADDR + 1, data->vert_retrace_end);

	outb(VGA_VERT_DISPLAY_ENABLE_END_ADDR, VGA_VERT_DISPLAY_ENABLE_END_IDX);
	outb(VGA_VERT_DISPLAY_ENABLE_END_ADDR + 1, data->vert_display_enable_end);

	outb(VGA_LOGICAL_WIDTH_ADDR, VGA_LOGICAL_WIDTH_IDX);
	outb(VGA_LOGICAL_WIDTH_ADDR + 1, data->logical_width);

	outb(VGA_UNDERLINE_LOC_ADDR, VGA_UNDERLINE_LOC_IDX);
	outb(VGA_UNDERLINE_LOC_ADDR + 1, data->underline_loc);

	outb(VGA_VERT_BLANK_START_ADDR, VGA_VERT_BLANK_START_IDX);
	outb(VGA_VERT_BLANK_START_ADDR + 1, data->vert_blank_start);

	outb(VGA_VERT_BLANK_END_ADDR, VGA_VERT_BLANK_END_IDX);
	outb(VGA_VERT_BLANK_END_ADDR + 1, data->vert_blank_end);

	outb(VGA_CRT_MODE_CTL_ADDR, VGA_CRT_MODE_CTL_IDX);
	outb(VGA_CRT_MODE_CTL_ADDR + 1, data->crt_mode_ctl);
	outb(0x3D4, save);
}

// these registers (@0x3C0) are accessed in a special way
// http://www.osdever.net/FreeVGA/vga/vgareg.htm#attribute
uint8_t vga_read_attrib_reg(uint8_t idx)
{
	inb(0x3DA); // set index mode

	uint8_t save = inb(0x3C0);
	outb(0x3C0, idx); // output desired index
	uint8_t out	= inb(0x3C1);

	inb(0x3DA); // set index mode
	outb(0x3C0, save);

	return out;
}

void vga_write_attrib_reg(uint8_t idx, uint8_t data)
{
	inb(0x3DA); // set index mode

	uint8_t save = inb(0x3C0);
	outb(0x3C0, idx); // output desired index
	outb(0x3C0, data); // write into (now in data mode)
	outb(0x3C0, save); // restore old index
}

// idempotent
void vga_disable_display()
{
	uint8_t save = inb(VGA_CLK_MODE_ADDR);
	outb(VGA_CLK_MODE_ADDR, VGA_CLK_MODE_IDX);
	uint8_t state = inb(VGA_CLK_MODE_ADDR + 1);
	state = state | 0x20;
	outb(VGA_CLK_MODE_ADDR + 1, state);
	outb(VGA_CLK_MODE_ADDR, save);
}

// idempotent
void vga_enable_display()
{
	uint8_t save = inb(VGA_CLK_MODE_ADDR);
	outb(VGA_CLK_MODE_ADDR, VGA_CLK_MODE_IDX);
	uint8_t state = inb(VGA_CLK_MODE_ADDR + 1);
	state = state & 0xDF;
	outb(VGA_CLK_MODE_ADDR + 1, state);
	outb(VGA_CLK_MODE_ADDR, save);
}

void vga_unlock_crtc()
{
	uint8_t save = inb(VGA_VERT_RETRACE_END_ADDR);
	outb(VGA_VERT_RETRACE_END_ADDR, VGA_VERT_RETRACE_END_IDX);
	uint8_t state = inb(VGA_VERT_RETRACE_END_ADDR + 1);
	state = state & 0x7F;
	outb(VGA_VERT_RETRACE_END_ADDR + 1, state);
	outb(VGA_VERT_RETRACE_END_ADDR, save);
}

void vga_lock_crtc()
{
	uint8_t save = inb(VGA_VERT_RETRACE_END_ADDR);
	outb(VGA_VERT_RETRACE_END_ADDR, VGA_VERT_RETRACE_END_IDX);
	uint8_t state = inb(VGA_VERT_RETRACE_END_ADDR + 1);
	state = state | 0x80;
	outb(VGA_VERT_RETRACE_END_ADDR + 1, state);
	outb(VGA_VERT_RETRACE_END_ADDR, save);
}

void set_vga_mode_0x13()
{
	vga_disable_display();
	vga_unlock_crtc();

	struct vga_regs_t setting;
	setting.attrib_mode_ctl = 0x41;
	setting.overscan = 0x00;
	setting.colour_plane_enable = 0x0F;
	setting.htl_pan = 0x00;
	setting.colour_sel = 0x00;
	setting.misc_out = 0x63;
	setting.clk_mode = 0x01;
	setting.enable_sr = 0x0F;
	setting.char_sel = 0x00;
	setting.mem_mode = 0x0E;
	setting.gfx_mode = 0x40;
	setting.misc = 0x05;
	setting.htl_total = 0x5F;
	setting.htl_disp_enable_end = 0x4F;
	setting.htl_blank_start = 0x50;
	setting.htl_blank_end = 0x82;
	setting.htl_retrace_start = 0x54;
	setting.htl_retrace_end = 0x80;
	setting.vert_total = 0xBF;
	setting.overflow = 0x1F;
	setting.preset_row_scan = 0x00;
	setting.max_scan_line = 0x41;
	setting.vert_retrace_start = 0x9C;
	setting.vert_retrace_end = 0x8E;
	setting.vert_display_enable_end = 0x8F;
	setting.logical_width = 0x28;
	setting.underline_loc = 0x40;
	setting.vert_blank_start = 0x96;
	setting.vert_blank_end = 0xB9;
	setting.crt_mode_ctl = 0xA3;

	write_vga_registers(&setting);

	// memory map: 0xa0000 - 0xaffff (64K)
	memset((void*)0xa0000, 0x00, 64000);

	vga_lock_crtc();
	vga_enable_display();
}

struct vga_colour_t vga_read_palette(uint8_t entry)
{
	outb(VGA_DAC_ADDR_READ_MODE_ADDR, entry);
	struct vga_colour_t out;
	out.r = inb(VGA_DAC_DATA_ADDR);
	out.g = inb(VGA_DAC_DATA_ADDR);
	out.b = inb(VGA_DAC_DATA_ADDR);

	return out;
}

void vga_write_palette(uint8_t entry, struct vga_colour_t new_col)
{
	outb(VGA_DAC_ADDR_WRITE_MODE_ADDR, entry);
	outb(VGA_DAC_DATA_ADDR, new_col.r);
	outb(VGA_DAC_DATA_ADDR, new_col.g);
	outb(VGA_DAC_DATA_ADDR, new_col.b);
}

void vga_draw_cool_pattern()
{
	uint8_t* framebuffer = (uint8_t*)0xa0000;
	for (int y = 0; y < 200; ++y)
	{
		for (int x = 0; x < 320; ++x)
		{
			framebuffer[y * 320 + x] = x % 256;
		}
	}
}

void vga_draw_image(int sx, int sy, int w, int h, uint8_t *buf) {
	uint8_t* framebuffer = (uint8_t*)0xa0000;
	for (int y = sy; y < sy+h; ++y)
	{
		for (int x = sx; x < sx+w; ++x)
		{
			framebuffer[y * 320 + x] = *buf;
			buf++;
		}
	}
}

void vga_write_palette256()
{
	outb(VGA_DAC_ADDR_WRITE_MODE_ADDR, 0x00);

	for (size_t i = 0; i < 256; ++i)
	{
		outb(VGA_DAC_DATA_ADDR, vga_palette256[i].r);
		outb(VGA_DAC_DATA_ADDR, vga_palette256[i].g);
		outb(VGA_DAC_DATA_ADDR, vga_palette256[i].b);
	}
}

void vga_draw_pixel(int x, int y, uint8_t color) {
	uint8_t* framebuffer = (uint8_t*)0xa0000;
	framebuffer[y * 320 + x] = color;
}
