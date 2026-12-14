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

struct nt35596_tm {
	struct drm_panel panel;
	struct mipi_dsi_device *dsi;
	struct gpio_desc *reset_gpio;
};

static inline struct nt35596_tm *to_nt35596_tm(struct drm_panel *panel)
{
	return container_of_const(panel, struct nt35596_tm, panel);
}

static void nt35596_tm_reset(struct nt35596_tm *ctx)
{
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(20);
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	usleep_range(2000, 3000);
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(20);
}

static int nt35596_tm_on(struct nt35596_tm *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd3, 0x0a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd4, 0x0e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x04);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x07, 0x20);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x08, 0x05);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x05);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc5, 0x30);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x51, 0xff);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x53, 0x24);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x55, 0x01);
	mipi_dsi_dcs_exit_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 120);
	mipi_dsi_dcs_set_display_on_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 32);

	return dsi_ctx.accum_err;
}

static int nt35596_tm_off(struct nt35596_tm *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	mipi_dsi_dcs_set_display_off_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 50);
	mipi_dsi_dcs_enter_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 120);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x4f, 0x01);
	mipi_dsi_usleep_range(&dsi_ctx, 10000, 11000);

	return dsi_ctx.accum_err;
}

static int nt35596_tm_prepare(struct drm_panel *panel)
{
	struct nt35596_tm *ctx = to_nt35596_tm(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	nt35596_tm_reset(ctx);

	ret = nt35596_tm_on(ctx);
	if (ret < 0) {
		dev_err(dev, "Failed to initialize panel: %d\n", ret);
		gpiod_set_value_cansleep(ctx->reset_gpio, 1);
		return ret;
	}

	return 0;
}

static int nt35596_tm_unprepare(struct drm_panel *panel)
{
	struct nt35596_tm *ctx = to_nt35596_tm(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	ret = nt35596_tm_off(ctx);
	if (ret < 0)
		dev_err(dev, "Failed to un-initialize panel: %d\n", ret);

	gpiod_set_value_cansleep(ctx->reset_gpio, 1);

	return 0;
}

static const struct drm_display_mode nt35596_tm_mode = {
	.clock = (1080 + 252 + 20 + 40) * (1920 + 14 + 4 + 6) * 60 / 1000,
	.hdisplay = 1080,
	.hsync_start = 1080 + 252,
	.hsync_end = 1080 + 252 + 20,
	.htotal = 1080 + 252 + 20 + 40,
	.vdisplay = 1920,
	.vsync_start = 1920 + 14,
	.vsync_end = 1920 + 14 + 4,
	.vtotal = 1920 + 14 + 4 + 6,
	.width_mm = 68,
	.height_mm = 120,
	.type = DRM_MODE_TYPE_DRIVER,
};

static int nt35596_tm_get_modes(struct drm_panel *panel,
				struct drm_connector *connector)
{
	return drm_connector_helper_get_modes_fixed(connector, &nt35596_tm_mode);
}

static const struct drm_panel_funcs nt35596_tm_panel_funcs = {
	.prepare = nt35596_tm_prepare,
	.unprepare = nt35596_tm_unprepare,
	.get_modes = nt35596_tm_get_modes,
};

static int nt35596_tm_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	struct nt35596_tm *ctx;
	int ret;

	ctx = devm_drm_panel_alloc(dev, struct nt35596_tm, panel,
				   &nt35596_tm_panel_funcs,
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
			  MIPI_DSI_MODE_VIDEO_NO_HFP | MIPI_DSI_MODE_LPM;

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

static void nt35596_tm_remove(struct mipi_dsi_device *dsi)
{
	struct nt35596_tm *ctx = mipi_dsi_get_drvdata(dsi);
	int ret;

	ret = mipi_dsi_detach(dsi);
	if (ret < 0)
		dev_err(&dsi->dev, "Failed to detach from DSI host: %d\n", ret);

	drm_panel_remove(&ctx->panel);
}

static const struct of_device_id nt35596_tm_of_match[] = {
	{ .compatible = "lenovo,karatep-nt35596-tm" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, nt35596_tm_of_match);

static struct mipi_dsi_driver nt35596_tm_driver = {
	.probe = nt35596_tm_probe,
	.remove = nt35596_tm_remove,
	.driver = {
		.name = "panel-lenovo-karatep-nt35596-tm",
		.of_match_table = nt35596_tm_of_match,
	},
};
module_mipi_dsi_driver(nt35596_tm_driver);

MODULE_AUTHOR("mohamed4k-1 <mohamed4k-1@users.noreply.github.com>");
MODULE_DESCRIPTION("DRM driver for nt35596_1080p_video_tm");
MODULE_LICENSE("GPL");
