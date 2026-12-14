// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 mohamed4k-1
// Generated with linux-mdss-dsi-panel-driver-generator from vendor device tree:
//   Copyright (c) 2013, The Linux Foundation. All rights reserved.

#include <linux/delay.h>
#include <linux/gpio/consumer.h>
#include <linux/mod_devicetable.h>
#include <linux/module.h>

#include <drm/drm_mipi_dsi.h>
#include <drm/drm_modes.h>
#include <drm/drm_panel.h>
#include <drm/drm_probe_helper.h>

struct ili7807d_djn {
	struct drm_panel panel;
	struct mipi_dsi_device *dsi;
	struct gpio_desc *reset_gpio;
};

static inline struct ili7807d_djn *to_ili7807d_djn(struct drm_panel *panel)
{
	return container_of_const(panel, struct ili7807d_djn, panel);
}

static void ili7807d_djn_reset(struct ili7807d_djn *ctx)
{
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	usleep_range(10000, 11000);
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	usleep_range(10000, 11000);
}

static int ili7807d_djn_on(struct ili7807d_djn *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	ctx->dsi->mode_flags |= MIPI_DSI_MODE_LPM;

	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x78, 0x07, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x42, 0x11);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x43, 0x99);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x44, 0xa3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x45, 0x19);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x46, 0x2d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4a, 0x12);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4b, 0x12);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x50, 0x3c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x51, 0x3c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa2, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa3, 0x19);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa4, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa5, 0x19);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x78, 0x07, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x22, 0x09);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x36, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x64, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6c, 0x45);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6d, 0x0b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x78, 0x07, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x41);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x01, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x02, 0x44);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x03, 0x44);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x04, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x05, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x06, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x07, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x08, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x09, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0a, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0b, 0x30);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0c, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0d, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0e, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0f, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x10, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x11, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x12, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x13, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x14, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x15, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x31, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x32, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x33, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x34, 0x11);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x35, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x36, 0x26);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x37, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x38, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x39, 0x0c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3a, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3b, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3c, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3d, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3e, 0x28);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3f, 0x29);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x40, 0x2a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x41, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x42, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x43, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x44, 0x11);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x45, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x46, 0x26);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x47, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x48, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x49, 0x0c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4a, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4b, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4c, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4d, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4e, 0x28);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4f, 0x29);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x50, 0x2a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x61, 0x0c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x62, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x63, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x64, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x65, 0x11);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x66, 0x26);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x67, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x68, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x69, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6a, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6b, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6c, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6d, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6e, 0x28);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6f, 0x29);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x70, 0x2a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x71, 0x0c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x72, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x73, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x74, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x75, 0x11);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x76, 0x26);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x77, 0x22);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x78, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x79, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7a, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7b, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7c, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7d, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7e, 0x28);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7f, 0x29);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x80, 0x2a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd0, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd1, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd2, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd3, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd4, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd5, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd6, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd7, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd8, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd9, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xda, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xdb, 0x47);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xdc, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xdd, 0x55);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x96, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x97, 0x12);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa0, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa1, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa2, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa3, 0x1e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa7, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xe5, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb2, 0x04);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb3, 0x04);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x78, 0x07, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x01, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x02, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x03, 0x23);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x04, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x05, 0x52);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x06, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x07, 0x73);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x08, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x09, 0x8d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0a, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0b, 0xa3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0c, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0d, 0xb7);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0e, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0f, 0xc9);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x10, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x11, 0xd9);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x12, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x13, 0x0d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x14, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x15, 0x36);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x16, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x17, 0x76);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x18, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x19, 0xa7);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1a, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1b, 0xf1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1c, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1d, 0x2b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1e, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1f, 0x2d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x20, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x21, 0x5f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x22, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x23, 0x95);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x24, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x25, 0xb8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x26, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x27, 0xe9);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x28, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x29, 0x0b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2a, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2b, 0x36);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2c, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2d, 0x43);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2e, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2f, 0x52);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x30, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x31, 0x61);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x32, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x33, 0x72);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x34, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x35, 0x86);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x36, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x37, 0xa5);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x38, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x39, 0xd0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3a, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3b, 0xe6);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3c, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3d, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3e, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3f, 0x23);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x40, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x41, 0x52);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x42, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x43, 0x73);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x44, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x45, 0x8d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x46, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x47, 0xa3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x48, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x49, 0xb7);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4a, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4b, 0xc9);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4c, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4d, 0xd9);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4e, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4f, 0x0d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x50, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x51, 0x36);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x52, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x53, 0x76);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x54, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x55, 0xa7);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x56, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x57, 0xf1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x58, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x59, 0x2b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5a, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5b, 0x2d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5c, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5d, 0x5f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5e, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5f, 0x95);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x60, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x61, 0xb8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x62, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x63, 0xe9);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x64, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x65, 0x0b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x66, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x67, 0x36);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x68, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x69, 0x43);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6a, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6b, 0x52);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6c, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6d, 0x61);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6e, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6f, 0x72);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x70, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x71, 0x86);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x72, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x73, 0xa5);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x74, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x75, 0xd0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x76, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x77, 0xe6);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x78, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x79, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x78, 0x07, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x01, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x02, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x03, 0x23);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x04, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x05, 0x52);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x06, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x07, 0x73);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x08, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x09, 0x8d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0a, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0b, 0xa3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0c, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0d, 0xb6);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0e, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0f, 0xc8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x10, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x11, 0xd8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x12, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x13, 0x0c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x14, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x15, 0x35);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x16, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x17, 0x75);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x18, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x19, 0xa6);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1a, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1b, 0xf1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1c, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1d, 0x2b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1e, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1f, 0x2c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x20, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x21, 0x5f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x22, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x23, 0x95);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x24, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x25, 0xb8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x26, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x27, 0xe9);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x28, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x29, 0x09);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2a, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2b, 0x33);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2c, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2d, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2e, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2f, 0x4e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x30, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x31, 0x5e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x32, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x33, 0x6f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x34, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x35, 0x82);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x36, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x37, 0xa3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x38, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x39, 0xd0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3a, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3b, 0xe6);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3c, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3d, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3e, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3f, 0x23);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x40, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x41, 0x52);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x42, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x43, 0x73);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x44, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x45, 0x8d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x46, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x47, 0xa3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x48, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x49, 0xb6);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4a, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4b, 0xc8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4c, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4d, 0xd8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4e, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4f, 0x0c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x50, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x51, 0x35);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x52, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x53, 0x75);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x54, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x55, 0xa6);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x56, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x57, 0xf1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x58, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x59, 0x2b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5a, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5b, 0x2c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5c, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5d, 0x5f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5e, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5f, 0x95);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x60, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x61, 0xb8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x62, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x63, 0xe9);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x64, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x65, 0x09);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x66, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x67, 0x33);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x68, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x69, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6a, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6b, 0x4e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6c, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6d, 0x5e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6e, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6f, 0x6f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x70, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x71, 0x82);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x72, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x73, 0xa3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x74, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x75, 0xd0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x76, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x77, 0xe6);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x78, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x79, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x78, 0x07, 0x04);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x01, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x02, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x03, 0x1b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x04, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x05, 0x44);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x06, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x07, 0x64);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x08, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x09, 0x7e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0a, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0b, 0x93);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0c, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0d, 0xa7);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0e, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0f, 0xb8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x10, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x11, 0xc9);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x12, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x13, 0xfe);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x14, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x15, 0x28);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x16, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x17, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x18, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x19, 0x9d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1a, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1b, 0xec);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1c, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1d, 0x27);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1e, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x1f, 0x29);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x20, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x21, 0x5c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x22, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x23, 0x93);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x24, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x25, 0xb8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x26, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x27, 0xeb);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x28, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x29, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2a, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2b, 0x48);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2c, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2d, 0x53);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2e, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2f, 0x5e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x30, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x31, 0x6b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x32, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x33, 0x79);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x34, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x35, 0x88);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x36, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x37, 0xa5);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x38, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x39, 0xd0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3a, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3b, 0xe6);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3c, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3d, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3e, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3f, 0x1b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x40, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x41, 0x44);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x42, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x43, 0x64);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x44, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x45, 0x7e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x46, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x47, 0x93);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x48, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x49, 0xa7);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4a, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4b, 0xb8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4c, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4d, 0xc9);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4e, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4f, 0xfe);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x50, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x51, 0x28);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x52, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x53, 0x6a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x54, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x55, 0x9d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x56, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x57, 0xec);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x58, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x59, 0x27);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5a, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5b, 0x29);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5c, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5d, 0x5c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5e, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5f, 0x93);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x60, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x61, 0xb8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x62, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x63, 0xeb);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x64, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x65, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x66, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x67, 0x48);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x68, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x69, 0x53);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6a, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6b, 0x5e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6c, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6d, 0x6b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6e, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6f, 0x79);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x70, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x71, 0x88);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x72, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x73, 0xa5);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x74, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x75, 0xd0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x76, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x77, 0xe6);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x78, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x79, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x78, 0x07, 0x05);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x16);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x01, 0x16);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x02, 0x16);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x03, 0x60);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x04, 0x20);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x78, 0x07, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x35, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x51, 0x0f, 0xff);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x53, 0x2c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x55, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x21, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x36, 0xc8);
	mipi_dsi_dcs_exit_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 120);
	mipi_dsi_dcs_set_display_on_multi(&dsi_ctx);
	mipi_dsi_usleep_range(&dsi_ctx, 10000, 11000);

	return dsi_ctx.accum_err;
}

static int ili7807d_djn_off(struct ili7807d_djn *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	ctx->dsi->mode_flags &= ~MIPI_DSI_MODE_LPM;

	mipi_dsi_dcs_set_display_off_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 50);
	mipi_dsi_dcs_enter_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 120);

	return dsi_ctx.accum_err;
}

static int ili7807d_djn_prepare(struct drm_panel *panel)
{
	struct ili7807d_djn *ctx = to_ili7807d_djn(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	ili7807d_djn_reset(ctx);

	ret = ili7807d_djn_on(ctx);
	if (ret < 0) {
		dev_err(dev, "Failed to initialize panel: %d\n", ret);
		gpiod_set_value_cansleep(ctx->reset_gpio, 1);
		return ret;
	}

	return 0;
}

static int ili7807d_djn_unprepare(struct drm_panel *panel)
{
	struct ili7807d_djn *ctx = to_ili7807d_djn(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	ret = ili7807d_djn_off(ctx);
	if (ret < 0)
		dev_err(dev, "Failed to un-initialize panel: %d\n", ret);

	gpiod_set_value_cansleep(ctx->reset_gpio, 1);

	return 0;
}

static const struct drm_display_mode ili7807d_djn_mode = {
	.clock = (1080 + 252 + 4 + 40) * (1920 + 14 + 4 + 10) * 60 / 1000,
	.hdisplay = 1080,
	.hsync_start = 1080 + 252,
	.hsync_end = 1080 + 252 + 4,
	.htotal = 1080 + 252 + 4 + 40,
	.vdisplay = 1920,
	.vsync_start = 1920 + 14,
	.vsync_end = 1920 + 14 + 4,
	.vtotal = 1920 + 14 + 4 + 10,
	.width_mm = 68,
	.height_mm = 120,
	.type = DRM_MODE_TYPE_DRIVER,
};

static int ili7807d_djn_get_modes(struct drm_panel *panel,
				  struct drm_connector *connector)
{
	return drm_connector_helper_get_modes_fixed(connector, &ili7807d_djn_mode);
}

static const struct drm_panel_funcs ili7807d_djn_panel_funcs = {
	.prepare = ili7807d_djn_prepare,
	.unprepare = ili7807d_djn_unprepare,
	.get_modes = ili7807d_djn_get_modes,
};

static int ili7807d_djn_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	struct ili7807d_djn *ctx;
	int ret;

	ctx = devm_drm_panel_alloc(dev, struct ili7807d_djn, panel,
				   &ili7807d_djn_panel_funcs,
				   DRM_MODE_CONNECTOR_DSI);
	if (IS_ERR(ctx))
		return PTR_ERR(ctx);

	ctx->reset_gpio = devm_gpiod_get(dev, "reset", GPIOD_OUT_HIGH);
	if (IS_ERR(ctx->reset_gpio))
		return dev_err_probe(dev, PTR_ERR(ctx->reset_gpio),
				     "Failed to get reset-gpios\n");

	ctx->dsi = dsi;
	mipi_dsi_set_drvdata(dsi, ctx);

	dsi->lanes = 4;
	dsi->format = MIPI_DSI_FMT_RGB888;
	dsi->mode_flags = MIPI_DSI_MODE_VIDEO | MIPI_DSI_MODE_VIDEO_BURST |
			  MIPI_DSI_MODE_VIDEO_HSE | MIPI_DSI_MODE_NO_EOT_PACKET |
			  MIPI_DSI_CLOCK_NON_CONTINUOUS |
			  MIPI_DSI_MODE_VIDEO_NO_HFP;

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

static void ili7807d_djn_remove(struct mipi_dsi_device *dsi)
{
	struct ili7807d_djn *ctx = mipi_dsi_get_drvdata(dsi);
	int ret;

	ret = mipi_dsi_detach(dsi);
	if (ret < 0)
		dev_err(&dsi->dev, "Failed to detach from DSI host: %d\n", ret);

	drm_panel_remove(&ctx->panel);
}

static const struct of_device_id ili7807d_djn_of_match[] = {
	{ .compatible = "lenovo,karatep-ili7807d-djn" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, ili7807d_djn_of_match);

static struct mipi_dsi_driver ili7807d_djn_driver = {
	.probe = ili7807d_djn_probe,
	.remove = ili7807d_djn_remove,
	.driver = {
		.name = "panel-lenovo-karatep-ili7807d-djn",
		.of_match_table = ili7807d_djn_of_match,
	},
};
module_mipi_dsi_driver(ili7807d_djn_driver);

MODULE_AUTHOR("mohamed4k-1 <mohamed4k-1@users.noreply.github.com>");
MODULE_DESCRIPTION("DRM driver for ili7807d_1080p_video_DJN");
MODULE_LICENSE("GPL");
