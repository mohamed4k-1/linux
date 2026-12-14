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

struct hx8399c_yas {
	struct drm_panel panel;
	struct mipi_dsi_device *dsi;
	struct gpio_desc *reset_gpio;
};

static inline struct hx8399c_yas *to_hx8399c_yas(struct drm_panel *panel)
{
	return container_of_const(panel, struct hx8399c_yas, panel);
}

static void hx8399c_yas_reset(struct hx8399c_yas *ctx)
{
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(20);
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	usleep_range(2000, 3000);
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(20);
}

static int hx8399c_yas_on(struct hx8399c_yas *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	ctx->dsi->mode_flags |= MIPI_DSI_MODE_LPM;

	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb9, 0xff, 0x83, 0x99);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd2, 0x33);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb1,
					 0x02, 0x04, 0x70, 0x90, 0x01, 0x32,
					 0x33, 0x11, 0x11, 0x4d, 0x57, 0x56,
					 0x73, 0x02, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb2,
					 0x00, 0x80, 0x80, 0xae, 0x05, 0x07,
					 0x5a, 0x11, 0x10, 0x10, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb4,
					 0x00, 0xff, 0x04, 0x08, 0x0c, 0x00,
					 0x00, 0x00, 0x10, 0x00, 0x00, 0x02,
					 0x00, 0x24, 0x02, 0x04, 0x09, 0x21,
					 0x03, 0x00, 0x00, 0x0a, 0x90, 0x88,
					 0x04, 0x08, 0x0c, 0x00, 0x00, 0x00,
					 0x04, 0x00, 0x00, 0x02, 0x00, 0x24,
					 0x02, 0x04, 0x08, 0x00, 0x00, 0x02,
					 0x88, 0x00, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd3,
					 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
					 0x04, 0x04, 0x32, 0x10, 0x04, 0x00,
					 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,
					 0x00, 0x00, 0x00, 0x00, 0x00, 0x21,
					 0x00, 0x05, 0x05, 0x13, 0x00, 0x00,
					 0x00, 0x05, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd5,
					 0x00, 0x00, 0x21, 0x20, 0x19, 0x19,
					 0x18, 0x18, 0x00, 0x00, 0x01, 0x00,
					 0x18, 0x18, 0x03, 0x02, 0x19, 0x19,
					 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
					 0x00, 0x00, 0x31, 0x31, 0x30, 0x30,
					 0x2f, 0x2f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd6,
					 0x40, 0x40, 0x20, 0x21, 0x18, 0x18,
					 0x19, 0x19, 0x40, 0x40, 0x02, 0x03,
					 0x18, 0x18, 0x00, 0x01, 0x19, 0x19,
					 0x40, 0x40, 0x40, 0x40, 0x40, 0x40,
					 0x40, 0x40, 0x31, 0x31, 0x30, 0x30,
					 0x2f, 0x2f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd8,
					 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
					 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
					 0x00, 0x00, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbd, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd8,
					 0xaa, 0xae, 0xea, 0xaa, 0xaa, 0xae,
					 0xea, 0xaa);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbd, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xe0,
					 0x01, 0x11, 0x1b, 0x15, 0x35, 0x3f,
					 0x4c, 0x48, 0x50, 0x59, 0x61, 0x67,
					 0x6b, 0x72, 0x7a, 0x7d, 0x82, 0x8d,
					 0x8e, 0x98, 0x8b, 0x97, 0x98, 0x4b,
					 0x44, 0x47, 0x7a, 0x01, 0x11, 0x1b,
					 0x15, 0x35, 0x3f, 0x4c, 0x48, 0x50,
					 0x59, 0x60, 0x67, 0x6b, 0x72, 0x79,
					 0x7d, 0x83, 0x8b, 0x8e, 0x97, 0x8b,
					 0x97, 0x97, 0x4b, 0x44, 0x47, 0x7a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc0, 0x25, 0x5a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb6, 0x91, 0x91);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcc, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x36, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc9, 0x07, 0x00, 0x30);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x51, 0xff);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x53, 0x2c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x55, 0x01);
	mipi_dsi_dcs_exit_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 150);
	mipi_dsi_dcs_set_display_on_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 50);

	return dsi_ctx.accum_err;
}

static int hx8399c_yas_off(struct hx8399c_yas *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	ctx->dsi->mode_flags &= ~MIPI_DSI_MODE_LPM;

	mipi_dsi_dcs_set_display_off_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 50);
	mipi_dsi_dcs_enter_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 120);

	return dsi_ctx.accum_err;
}

static int hx8399c_yas_prepare(struct drm_panel *panel)
{
	struct hx8399c_yas *ctx = to_hx8399c_yas(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	hx8399c_yas_reset(ctx);

	ret = hx8399c_yas_on(ctx);
	if (ret < 0) {
		dev_err(dev, "Failed to initialize panel: %d\n", ret);
		gpiod_set_value_cansleep(ctx->reset_gpio, 1);
		return ret;
	}

	return 0;
}

static int hx8399c_yas_unprepare(struct drm_panel *panel)
{
	struct hx8399c_yas *ctx = to_hx8399c_yas(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	ret = hx8399c_yas_off(ctx);
	if (ret < 0)
		dev_err(dev, "Failed to un-initialize panel: %d\n", ret);

	gpiod_set_value_cansleep(ctx->reset_gpio, 1);

	return 0;
}

static const struct drm_display_mode hx8399c_yas_mode = {
	.clock = (1080 + 43 + 43 + 43) * (1920 + 6 + 6 + 6) * 60 / 1000,
	.hdisplay = 1080,
	.hsync_start = 1080 + 43,
	.hsync_end = 1080 + 43 + 43,
	.htotal = 1080 + 43 + 43 + 43,
	.vdisplay = 1920,
	.vsync_start = 1920 + 6,
	.vsync_end = 1920 + 6 + 6,
	.vtotal = 1920 + 6 + 6 + 6,
	.width_mm = 68,
	.height_mm = 120,
	.type = DRM_MODE_TYPE_DRIVER,
};

static int hx8399c_yas_get_modes(struct drm_panel *panel,
				 struct drm_connector *connector)
{
	return drm_connector_helper_get_modes_fixed(connector, &hx8399c_yas_mode);
}

static const struct drm_panel_funcs hx8399c_yas_panel_funcs = {
	.prepare = hx8399c_yas_prepare,
	.unprepare = hx8399c_yas_unprepare,
	.get_modes = hx8399c_yas_get_modes,
};

static int hx8399c_yas_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	struct hx8399c_yas *ctx;
	int ret;

	ctx = devm_drm_panel_alloc(dev, struct hx8399c_yas, panel,
				   &hx8399c_yas_panel_funcs,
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
			  MIPI_DSI_CLOCK_NON_CONTINUOUS;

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

static void hx8399c_yas_remove(struct mipi_dsi_device *dsi)
{
	struct hx8399c_yas *ctx = mipi_dsi_get_drvdata(dsi);
	int ret;

	ret = mipi_dsi_detach(dsi);
	if (ret < 0)
		dev_err(&dsi->dev, "Failed to detach from DSI host: %d\n", ret);

	drm_panel_remove(&ctx->panel);
}

static const struct of_device_id hx8399c_yas_of_match[] = {
	{ .compatible = "lenovo,karatep-hx8399c-yas" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, hx8399c_yas_of_match);

static struct mipi_dsi_driver hx8399c_yas_driver = {
	.probe = hx8399c_yas_probe,
	.remove = hx8399c_yas_remove,
	.driver = {
		.name = "panel-lenovo-karatep-hx8399c-yas",
		.of_match_table = hx8399c_yas_of_match,
	},
};
module_mipi_dsi_driver(hx8399c_yas_driver);

MODULE_AUTHOR("mohamed4k-1 <mohamed4k-1@users.noreply.github.com>");
MODULE_DESCRIPTION("DRM driver for hx8399c_1080p_video_yas");
MODULE_LICENSE("GPL");
