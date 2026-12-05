/*
 * ST7703 720x1280 DSI panel for ydt1 (MT6761 study tablet)
 *
 * The init table was reverse-engineered from the vendor 4.9.190 kernel vmlinux:
 *   LCM_DRIVER struct @0xC14AB250, init table @0xC14AACE4 (stride 66 = u8 cmd +
 *   u8 count + u8 para[64]). The vendor table has 21 entries (including 2
 *   REGFLAG_DELAY); this file reproduces them in the original order.
 *
 * Timings (porch / PLL_CLOCK) come from the measured output of the same panel
 * driver built into this device's LK (the [DISPCHECK][LCM] section of
 * "fastboot oem dump_pllk_log"):
 *   vsw 4, vbp 14, vfp 16, hsw 10, hbp 40, hfp 40, PLL_CLOCK 190MHz
 *   (data_rate 380Mbps/lane)
 */

#ifndef BUILD_LK
#include <linux/string.h>
#endif

#include "lcm_drv.h"

#define FRAME_WIDTH	(720)
#define FRAME_HEIGHT	(1280)

#define LCM_PHYSICAL_WIDTH	(62000)
#define LCM_PHYSICAL_HEIGHT	(110000)

#define REGFLAG_DELAY		0xFE
#define REGFLAG_END_OF_TABLE	0xFF

static struct LCM_UTIL_FUNCS lcm_util = { 0 };

#define SET_RESET_PIN(v)	(lcm_util.set_reset_pin((v)))
#define UDELAY(n)		(lcm_util.udelay(n))
#define MDELAY(n)		(lcm_util.mdelay(n))

#define dsi_set_cmdq_V22(cmdq, cmd, count, ppara, force_update) \
	lcm_util.dsi_set_cmdq_V22(cmdq, cmd, count, ppara, force_update)
#define dsi_set_cmdq_V2(cmd, count, ppara, force_update) \
	lcm_util.dsi_set_cmdq_V2(cmd, count, ppara, force_update)

struct LCM_setting_table {
	unsigned int cmd;
	unsigned char count;
	unsigned char para_list[64];
};

/* vendor init table reproduced verbatim (@0xC14AACE4, 21 entries) */
static struct LCM_setting_table lcm_initialization_setting[] = {
	{ 0xB9, 3,  {0xF1, 0x12, 0x83} },
	{ 0xBA, 27, {0x33, 0x81, 0x05, 0xF9, 0x0E, 0x0E, 0x20, 0x00, 0x00, 0x00,
		     0x00, 0x00, 0x00, 0x00, 0x44, 0x25, 0x00, 0x90, 0x0A, 0x00,
		     0x00, 0x01, 0x4F, 0xD1, 0x00, 0x00, 0x37} },
	{ 0xB8, 4,  {0x26, 0x22, 0x20, 0x03} },
	{ 0xBF, 3,  {0x02, 0x11, 0x00} },
	{ 0xB3, 10, {0x0C, 0x10, 0x0A, 0x50, 0x03, 0xFF, 0x00, 0x00, 0x00, 0x00} },
	{ 0xC0, 9,  {0x73, 0x73, 0x50, 0x50, 0x00, 0x00, 0x08, 0x70, 0x00} },
	{ 0xBC, 1,  {0x46} },
	{ 0xCC, 1,  {0x0B} },
	{ 0xB4, 1,  {0x80} },
	{ 0xB2, 3,  {0xC8, 0x12, 0xF0} },
	{ 0xE3, 14, {0x07, 0x07, 0x0B, 0x0B, 0x03, 0x0B, 0x00, 0x00, 0x00, 0x00,
		     0xFF, 0x80, 0xC0, 0x10} },
	{ 0xC1, 12, {0x26, 0x00, 0x32, 0x32, 0x77, 0xF1, 0xCC, 0xCC, 0x67, 0x67,
		     0x33, 0x33} },
	{ 0xB5, 2,  {0x0A, 0x0A} },
	{ 0xB6, 2,  {0x50, 0x50} },
	{ 0xE9, 63, {0xC8, 0x10, 0x0F, 0x00, 0x00, 0xB2, 0xB8, 0x12, 0x31, 0x23,
		     0x48, 0x8B, 0xB2, 0xB8, 0x47, 0x20, 0x00, 0x00, 0x30, 0x00,
		     0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x02, 0x46,
		     0x02, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0xF8,
		     0x13, 0x57, 0x13, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0xF8,
		     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		     0x00, 0x00, 0x00} },
	{ 0xEA, 61, {0x00, 0x1A, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
		     0x00, 0x00, 0x75, 0x31, 0x31, 0x88, 0x88, 0x88, 0x88, 0x88,
		     0x88, 0x88, 0x88, 0x8F, 0x64, 0x20, 0x20, 0x88, 0x88, 0x88,
		     0x88, 0x88, 0x88, 0x88, 0x88, 0x8F, 0x23, 0x10, 0x00, 0x00,
		     0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		     0x00} },
	{ 0xE0, 34, {0x00, 0x02, 0x01, 0x36, 0x38, 0x3F, 0x2E, 0x28, 0x07, 0x08,
		     0x0D, 0x10, 0x14, 0x10, 0x16, 0x0E, 0x0E, 0x00, 0x02, 0x01,
		     0x36, 0x38, 0x3F, 0x2E, 0x28, 0x07, 0x08, 0x0D, 0x10, 0x14,
		     0x10, 0x16, 0x0E, 0x0E} },
	{ 0x11, 1,  {0x00} },			/* sleep out */
	{ REGFLAG_DELAY, 250, {} },
	{ 0x29, 1,  {0x00} },			/* display on */
	{ REGFLAG_DELAY, 50, {} },
	{ REGFLAG_END_OF_TABLE, 0x00, {} }
};

static struct LCM_setting_table lcm_deep_sleep_setting[] = {
	{ 0x28, 0, {} },			/* display off */
	{ REGFLAG_DELAY, 50, {} },
	{ 0x10, 0, {} },			/* sleep in */
	{ REGFLAG_DELAY, 120, {} },
	{ REGFLAG_END_OF_TABLE, 0x00, {} }
};

/* Suspend only sends 0x28/0x10 and never cuts the rails, so resume must not
 * replay the 21-entry init table. disp_lcm_resume() runs after
 * dpmgr_path_set_video_mode(), i.e. the DSI is already in VDO mode where
 * DSI_set_cmdq_V2() drops every packet into a single slot with no handshake --
 * a multi-command burst is overwritten 21 times and the panel ends up
 * half-initialised (garbled image). One command per inter-frame gap is fine. */
static struct LCM_setting_table lcm_wakeup_setting[] = {
	{ 0x11, 1,  {0x00} },			/* sleep out */
	{ REGFLAG_DELAY, 120, {} },
	{ 0x29, 1,  {0x00} },			/* display on */
	{ REGFLAG_DELAY, 20, {} },
	{ REGFLAG_END_OF_TABLE, 0x00, {} }
};

static struct LCM_setting_table bl_level[] = {
	{ 0x51, 1, {0xFF} },
	{ REGFLAG_END_OF_TABLE, 0x00, {} }
};

static void push_table_cmdq(void *cmdq, struct LCM_setting_table *table,
			    unsigned int count, unsigned char force_update)
{
	unsigned int i;
	unsigned int cmd;

	for (i = 0; i < count; i++) {
		cmd = table[i].cmd;

		switch (cmd) {
		case REGFLAG_DELAY:
			MDELAY(table[i].count);
			break;
		case REGFLAG_END_OF_TABLE:
			break;
		default:
			dsi_set_cmdq_V22(cmdq, cmd, table[i].count,
					 table[i].para_list, force_update);
		}
	}
}

static void push_table(struct LCM_setting_table *table, unsigned int count,
		       unsigned char force_update)
{
	unsigned int i;
	unsigned int cmd;

	for (i = 0; i < count; i++) {
		cmd = table[i].cmd;

		switch (cmd) {
		case REGFLAG_DELAY:
			MDELAY(table[i].count);
			break;
		case REGFLAG_END_OF_TABLE:
			break;
		default:
			dsi_set_cmdq_V2(cmd, table[i].count,
					table[i].para_list, force_update);
		}
	}
}

static void lcm_set_util_funcs(const struct LCM_UTIL_FUNCS *util)
{
	memcpy(&lcm_util, util, sizeof(struct LCM_UTIL_FUNCS));
}

static void lcm_get_params(struct LCM_PARAMS *params)
{
	memset(params, 0, sizeof(struct LCM_PARAMS));

	params->type = LCM_TYPE_DSI;
	params->width = FRAME_WIDTH;
	params->height = FRAME_HEIGHT;

	params->physical_width = LCM_PHYSICAL_WIDTH / 1000;
	params->physical_height = LCM_PHYSICAL_HEIGHT / 1000;
	params->physical_width_um = LCM_PHYSICAL_WIDTH;
	params->physical_height_um = LCM_PHYSICAL_HEIGHT;

	params->dsi.mode = SYNC_PULSE_VDO_MODE;
	params->dsi.LANE_NUM = LCM_FOUR_LANE;

	params->dsi.data_format.color_order = LCM_COLOR_ORDER_RGB;
	params->dsi.data_format.trans_seq = LCM_DSI_TRANS_SEQ_MSB_FIRST;
	params->dsi.data_format.padding = LCM_DSI_PADDING_ON_LSB;
	params->dsi.data_format.format = LCM_DSI_FORMAT_RGB888;

	params->dsi.packet_size = 256;
	params->dsi.PS = LCM_PACKED_PS_24BIT_RGB888;

	params->dsi.vertical_sync_active = 4;
	params->dsi.vertical_backporch = 14;
	params->dsi.vertical_frontporch = 16;
	params->dsi.vertical_active_line = FRAME_HEIGHT;

	params->dsi.horizontal_sync_active = 10;
	params->dsi.horizontal_backporch = 40;
	params->dsi.horizontal_frontporch = 40;
	params->dsi.horizontal_active_pixel = FRAME_WIDTH;

#ifndef CONFIG_FPGA_EARLY_PORTING
	params->dsi.PLL_CLOCK = 190;
#else
	params->dsi.pll_div1 = 0;
	params->dsi.pll_div2 = 0;
	params->dsi.fbk_div = 0x1;
#endif

	params->dsi.cont_clock = 1;
	params->dsi.clk_lp_per_line_enable = 0;
	params->dsi.esd_check_enable = 0;
}

static void lcm_setbacklight_cmdq(void *handle, unsigned int level)
{
	int count;

	bl_level[0].para_list[0] = level;
	count = sizeof(bl_level) / sizeof(struct LCM_setting_table);
	push_table_cmdq(handle, bl_level, count, 1);
}

static void lcm_init(void)
{
	int a;

	SET_RESET_PIN(1);
	MDELAY(50);
	SET_RESET_PIN(0);
	MDELAY(20);
	SET_RESET_PIN(1);
	MDELAY(5);

	a = sizeof(lcm_initialization_setting) / sizeof(struct LCM_setting_table);
	push_table(lcm_initialization_setting, a, 1);
}

static void lcm_suspend(void)
{
	int a;

	a = sizeof(lcm_deep_sleep_setting) / sizeof(struct LCM_setting_table);
	push_table(lcm_deep_sleep_setting, a, 1);
}

static void lcm_resume(void)
{
	int a;

	a = sizeof(lcm_wakeup_setting) / sizeof(struct LCM_setting_table);
	push_table(lcm_wakeup_setting, a, 1);
}

struct LCM_DRIVER st7703_dsi_hd_lcm_drv = {
	/* must match LK's LCM string byte for byte; disp_lcm_probe() compares
	 * case-sensitively and refuses to init on a mismatch */
	.name = "ST7703_DSI_HD",
	.set_util_funcs = lcm_set_util_funcs,
	.get_params = lcm_get_params,
	.init = lcm_init,
	.suspend = lcm_suspend,
	.resume = lcm_resume,
	.set_backlight_cmdq = lcm_setbacklight_cmdq,
};
