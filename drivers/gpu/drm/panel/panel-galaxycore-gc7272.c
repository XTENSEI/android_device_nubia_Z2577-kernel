// SPDX-License-Identifier: GPL-2.0-only
// Based on command information from the vendor device tree

#include <linux/delay.h>
#include <linux/gpio/consumer.h>
#include <linux/mod_devicetable.h>
#include <linux/module.h>

#include <drm/drm_mipi_dsi.h>
#include <drm/drm_modes.h>
#include <drm/drm_panel.h>
#include <drm/drm_probe_helper.h>

struct gc7272_panel {
	struct drm_panel panel;
	struct mipi_dsi_device *dsi;
	struct gpio_desc *reset_gpio;
};

static inline struct gc7272_panel *to_gc7272_panel(struct drm_panel *panel)
{
	return container_of(panel, struct gc7272_panel, panel);
}

static void gc7272_panel_reset(struct gc7272_panel *ctx)
{
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	msleep(5);
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(5);
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	msleep(5);
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(5);
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	msleep(5);
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(5);
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	msleep(10);
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(10);
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	msleep(25);
}

static int gc7272_panel_on(struct gc7272_panel *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xff, 0x55, 0xaa, 0x66);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x20);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x21);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x23);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x24);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x27);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x26);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x28);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0xa3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0xb3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x20);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2d, 0x55);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xab, 0x16);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xaf, 0x16);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0xb3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4e, 0x46);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3f, 0x77);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x50, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x47, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x20);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x29, 0xe0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x20, 0x84);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x21, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x22, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2e, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0xa3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x58, 0xaa);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x26);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x43, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0e, 0x33);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0c, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0b, 0x56);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0d, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0xb3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x42, 0x05);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x44, 0x52);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x28);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7d, 0x1f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7b, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xe4, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x01, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x02, 0x68);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x03, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x20);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc7, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc8, 0x78);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc9, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xca, 0x78);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb7, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb8, 0x1e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb9, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xba, 0x2c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd4, 0x19);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x83, 0x07);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x84, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8b, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8c, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x93, 0x09);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x94, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x9b, 0xd5);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x9c, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x28);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x01, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x02, 0x1a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x03, 0x1e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x04, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x05, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x06, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x07, 0x0a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x08, 0x0c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x09, 0x0e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0a, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0b, 0x12);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0c, 0x14);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0d, 0x16);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0e, 0x1f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0f, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x10, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x11, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x12, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x13, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x14, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x15, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x16, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x17, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x18, 0x1a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x19, 0x1e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1a, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1b, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1c, 0x09);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1d, 0x0b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1e, 0x0d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1f, 0x0f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x20, 0x11);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x21, 0x13);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x22, 0x15);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x23, 0x17);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x24, 0x1f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x25, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x26, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x27, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x28, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x29, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2a, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2b, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2d, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x30, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x31, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x34, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x35, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x36, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x37, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x38, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x39, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2f, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x21);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7e, 0x0f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7f, 0x26);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8b, 0x26);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x97, 0x26);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa3, 0x26);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x80, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8c, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x98, 0x0e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa4, 0x0a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xaf, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb0, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb1, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb2, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x83, 0x07);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8f, 0x07);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x9b, 0x07);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa7, 0x07);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd2, 0x64);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd4, 0x64);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd6, 0x64);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd8, 0x64);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd3, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd5, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd7, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd9, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x87, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x93, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x9f, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xab, 0x0a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x82, 0xa0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8e, 0xa0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x9a, 0xa0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa6, 0xa0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2b, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2e, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x88, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x89, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8a, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x94, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x95, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x96, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa0, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa1, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa2, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xac, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xad, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xae, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x45, 0x0f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x46, 0xa8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4c, 0xa8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x52, 0xa8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x58, 0xa8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x47, 0x14);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4d, 0x13);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x53, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x59, 0x0f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x76, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x77, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x78, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x79, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xe7, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xe8, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xe9, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xea, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xeb, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xec, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xed, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xee, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb3, 0xe1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb4, 0x14);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb7, 0xe1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb8, 0x14);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbc, 0x54);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbd, 0x4c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbb, 0xaa);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc2, 0x8a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc6, 0x42);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x29, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x18, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x05, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x08, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x28);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3d, 0x46);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3e, 0x46);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3f, 0x55);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x40, 0x55);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x45, 0x46);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x46, 0x46);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x47, 0x5a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x48, 0x5a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4d, 0xa2);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x50, 0x2a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x75, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x52, 0x72);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x77, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x79, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x57, 0x20);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5a, 0x9b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5b, 0xa7);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x20);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7e, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x70, 0x32);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x71, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x72, 0x64);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x73, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x74, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x75, 0x64);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x76, 0x64);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x77, 0x30);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x78, 0xcf);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x79, 0x30);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7a, 0xcf);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7c, 0x31);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7d, 0x31);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x25);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x75, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x85, 0x36);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x86, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x87, 0x64);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x88, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x89, 0x64);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8a, 0x64);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8b, 0x64);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8c, 0x17);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8d, 0xc1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8e, 0x17);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8f, 0xc1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x91, 0x18);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x92, 0x18);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x23);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x29, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xef, 0x02);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x01, 0x00, 0x26, 0x00, 0x29, 0x00, 0x4a, 0x00, 0x64, 0x00, 0x77, 0x00, 0x8d, 0x00, 0x9a, 0x00, 0xab);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x02, 0x00, 0xb6, 0x00, 0xe3, 0x01, 0x05, 0x01, 0x3a, 0x01, 0x63, 0x01, 0xa3, 0x01, 0xdd, 0x01, 0xdf);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x03, 0x02, 0x1e, 0x02, 0x6a, 0x02, 0x9a, 0x02, 0xdc, 0x03, 0x07, 0x03, 0x42, 0x03, 0x54, 0x03, 0x62);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x04, 0x03, 0x76, 0x03, 0x90, 0x03, 0xa4, 0x03, 0xca, 0x03, 0xe7, 0x03, 0xff);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x0d, 0x00, 0x26, 0x00, 0x29, 0x00, 0x4a, 0x00, 0x64, 0x00, 0x77, 0x00, 0x8d, 0x00, 0x9a, 0x00, 0xab);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x0e, 0x00, 0xb6, 0x00, 0xe3, 0x01, 0x05, 0x01, 0x3a, 0x01, 0x63, 0x01, 0xa3, 0x01, 0xdd, 0x01, 0xdf);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x0f, 0x02, 0x1e, 0x02, 0x6a, 0x02, 0x9a, 0x02, 0xdc, 0x03, 0x07, 0x03, 0x42, 0x03, 0x54, 0x03, 0x62);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x10, 0x03, 0x76, 0x03, 0x90, 0x03, 0xa4, 0x03, 0xca, 0x03, 0xe7, 0x03, 0xff);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xf0, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2b, 0x42);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2d, 0x65);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2e, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x32, 0x04);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x33, 0x21);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x20);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x15, 0x13);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x16, 0x88);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x17, 0x0f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x18, 0xa0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x19, 0x0a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1a, 0x28);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1b, 0x07);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1c, 0xd0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x10);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x51, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x53, 0x2c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x55, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x36, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x69, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x35, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xba, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x11, 0x00);
	mipi_dsi_msleep(&dsi_ctx, 100);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x29, 0x00);
	mipi_dsi_msleep(&dsi_ctx, 10);

	return dsi_ctx.accum_err;
}

static int gc7272_panel_off(struct gc7272_panel *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xff, 0x55, 0xaa, 0x66);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x28, 0x00);
	mipi_dsi_msleep(&dsi_ctx, 50);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x10, 0x00);
	mipi_dsi_msleep(&dsi_ctx, 120);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4f, 0x01);
	mipi_dsi_msleep(&dsi_ctx, 20);

	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xff, 0x55, 0xaa, 0x66);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xeb, 0x04);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x28, 0x00);
	mipi_dsi_msleep(&dsi_ctx, 50);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x10, 0x00);
	mipi_dsi_msleep(&dsi_ctx, 120);

	msleep(20);

	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x11);
	mipi_dsi_msleep(&dsi_ctx, 120);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x29);
	mipi_dsi_msleep(&dsi_ctx, 100);

	return dsi_ctx.accum_err;
}

static int gc7272_panel_prepare(struct drm_panel *panel)
{
	struct gc7272_panel *ctx = to_gc7272_panel(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	gc7272_panel_reset(ctx);

	ret = gc7272_panel_on(ctx);
	if (ret < 0) {
		dev_err(dev, "Failed to initialize panel: %d\n", ret);
		gpiod_set_value_cansleep(ctx->reset_gpio, 0);
		return ret;
	}

	return 0;
}

static int gc7272_panel_unprepare(struct drm_panel *panel)
{
	struct gc7272_panel *ctx = to_gc7272_panel(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	ret = gc7272_panel_off(ctx);
	if (ret < 0)
		dev_err(dev, "Failed to un-initialize panel: %d\n", ret);

	gpiod_set_value_cansleep(ctx->reset_gpio, 0);

	return 0;
}

static const struct drm_display_mode gc7272_panel_mode = {
	.clock = 192000,
	.hdisplay = 720,
	.hsync_start = 720 + 98,
	.hsync_end = 720 + 98 + 4,
	.htotal = 720 + 98 + 4 + 30,
	.vdisplay = 1640,
	.vsync_start = 1640 + 2045,
	.vsync_end = 1640 + 2045 + 2,
	.vtotal = 1640 + 2045 + 2 + 50,
	.width_mm = 70,
	.height_mm = 160,
	.type = DRM_MODE_TYPE_DRIVER,
};

static int gc7272_panel_get_modes(struct drm_panel *panel,
				  struct drm_connector *connector)
{
	return drm_connector_helper_get_modes_fixed(connector, &gc7272_panel_mode);
}

static const struct drm_panel_funcs gc7272_panel_panel_funcs = {
	.prepare = gc7272_panel_prepare,
	.unprepare = gc7272_panel_unprepare,
	.get_modes = gc7272_panel_get_modes,
};

static int gc7272_panel_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	struct gc7272_panel *ctx;
	int ret;

	ctx = devm_kzalloc(dev, sizeof(*ctx), GFP_KERNEL);
	if (!ctx)
		return -ENOMEM;

	ctx->reset_gpio = devm_gpiod_get(dev, "reset", GPIOD_OUT_LOW);
	if (IS_ERR(ctx->reset_gpio))
		return dev_err_probe(dev, PTR_ERR(ctx->reset_gpio),
				     "Failed to get reset GPIO\n");

	ctx->dsi = dsi;
	mipi_dsi_set_drvdata(dsi, ctx);

	dsi->lanes = 4;
	dsi->format = MIPI_DSI_FMT_RGB888;
	dsi->mode_flags = MIPI_DSI_MODE_VIDEO | MIPI_DSI_MODE_VIDEO_BURST;
	dsi->hs_rate = 1382000000;
	dsi->lp_rate = 20000000;

	drm_panel_init(&ctx->panel, dev, &gc7272_panel_panel_funcs,
		       DRM_MODE_CONNECTOR_DSI);
	ctx->panel.prepare_prev_first = true;

	ret = drm_panel_of_backlight(&ctx->panel);
	if (ret)
		return dev_err_probe(dev, ret, "Failed to get backlight\n");

	drm_panel_add(&ctx->panel);

	ret = mipi_dsi_attach(dsi);
	if (ret < 0) {
		drm_panel_remove(&ctx->panel);
		return dev_err_probe(dev, ret, "Failed to attach to DSI host\n");
	}

	return 0;
}

static void gc7272_panel_remove(struct mipi_dsi_device *dsi)
{
	struct gc7272_panel *ctx = mipi_dsi_get_drvdata(dsi);
	int ret;

	ret = mipi_dsi_detach(dsi);
	if (ret < 0)
		dev_err(&dsi->dev, "Failed to detach from DSI host: %d\n", ret);

	drm_panel_remove(&ctx->panel);
}

static const struct of_device_id gc7272_panel_of_match[] = {
	{ .compatible = "galaxycore,gc7272-boe-dzx-mipi-hdp-panel" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, gc7272_panel_of_match);

static struct mipi_dsi_driver gc7272_panel_driver = {
	.probe = gc7272_panel_probe,
	.remove = gc7272_panel_remove,
	.driver = {
		.name = "panel-galaxycore-gc7272",
		.of_match_table = gc7272_panel_of_match,
	},
};
module_mipi_dsi_driver(gc7272_panel_driver);

MODULE_DESCRIPTION("DRM driver for GalaxyCore GC7272 BOE DZX 720x1640 video mode DSI panel");
MODULE_LICENSE("GPL");
