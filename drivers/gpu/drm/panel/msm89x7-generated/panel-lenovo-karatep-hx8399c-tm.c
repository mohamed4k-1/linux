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

struct hx8399c_tm {
	struct drm_panel panel;
	struct mipi_dsi_device *dsi;
	struct gpio_desc *reset_gpio;
};

static inline struct hx8399c_tm *to_hx8399c_tm(struct drm_panel *panel)
{
	return container_of_const(panel, struct hx8399c_tm, panel);
}

static void hx8399c_tm_reset(struct hx8399c_tm *ctx)
{
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(20);
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	usleep_range(2000, 3000);
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(20);
}

static int hx8399c_tm_on(struct hx8399c_tm *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	ctx->dsi->mode_flags |= MIPI_DSI_MODE_LPM;

	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb9, 0xff, 0x83, 0x99);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x51, 0x0f, 0xff);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x53, 0x2c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x55, 0x01);
	mipi_dsi_dcs_exit_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 150);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbd, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb1, 0x24);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbd, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd0, 0x39);
	mipi_dsi_dcs_set_display_on_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 50);

	return dsi_ctx.accum_err;
}

static int hx8399c_tm_off(struct hx8399c_tm *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	ctx->dsi->mode_flags &= ~MIPI_DSI_MODE_LPM;

	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb1, 0x00);
	mipi_dsi_dcs_set_display_off_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 50);
	mipi_dsi_dcs_enter_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 120);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb1, 0x01);

	return dsi_ctx.accum_err;
}

static int hx8399c_tm_prepare(struct drm_panel *panel)
{
	struct hx8399c_tm *ctx = to_hx8399c_tm(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	hx8399c_tm_reset(ctx);

	ret = hx8399c_tm_on(ctx);
	if (ret < 0) {
		dev_err(dev, "Failed to initialize panel: %d\n", ret);
		gpiod_set_value_cansleep(ctx->reset_gpio, 1);
		return ret;
	}

	return 0;
}

static int hx8399c_tm_unprepare(struct drm_panel *panel)
{
	struct hx8399c_tm *ctx = to_hx8399c_tm(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	ret = hx8399c_tm_off(ctx);
	if (ret < 0)
		dev_err(dev, "Failed to un-initialize panel: %d\n", ret);

	gpiod_set_value_cansleep(ctx->reset_gpio, 1);

	return 0;
}

static const struct drm_display_mode hx8399c_tm_mode = {
	.clock = (1080 + 230 + 30 + 30) * (1920 + 6 + 6 + 6) * 60 / 1000,
	.hdisplay = 1080,
	.hsync_start = 1080 + 230,
	.hsync_end = 1080 + 230 + 30,
	.htotal = 1080 + 230 + 30 + 30,
	.vdisplay = 1920,
	.vsync_start = 1920 + 6,
	.vsync_end = 1920 + 6 + 6,
	.vtotal = 1920 + 6 + 6 + 6,
	.width_mm = 68,
	.height_mm = 120,
	.type = DRM_MODE_TYPE_DRIVER,
};

static int hx8399c_tm_get_modes(struct drm_panel *panel,
				struct drm_connector *connector)
{
	return drm_connector_helper_get_modes_fixed(connector, &hx8399c_tm_mode);
}

static const struct drm_panel_funcs hx8399c_tm_panel_funcs = {
	.prepare = hx8399c_tm_prepare,
	.unprepare = hx8399c_tm_unprepare,
	.get_modes = hx8399c_tm_get_modes,
};

static int hx8399c_tm_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	struct hx8399c_tm *ctx;
	int ret;

	ctx = devm_drm_panel_alloc(dev, struct hx8399c_tm, panel,
				   &hx8399c_tm_panel_funcs,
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

static void hx8399c_tm_remove(struct mipi_dsi_device *dsi)
{
	struct hx8399c_tm *ctx = mipi_dsi_get_drvdata(dsi);
	int ret;

	ret = mipi_dsi_detach(dsi);
	if (ret < 0)
		dev_err(&dsi->dev, "Failed to detach from DSI host: %d\n", ret);

	drm_panel_remove(&ctx->panel);
}

static const struct of_device_id hx8399c_tm_of_match[] = {
	{ .compatible = "lenovo,karatep-hx8399c-tm" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, hx8399c_tm_of_match);

static struct mipi_dsi_driver hx8399c_tm_driver = {
	.probe = hx8399c_tm_probe,
	.remove = hx8399c_tm_remove,
	.driver = {
		.name = "panel-lenovo-karatep-hx8399c-tm",
		.of_match_table = hx8399c_tm_of_match,
	},
};
module_mipi_dsi_driver(hx8399c_tm_driver);

MODULE_AUTHOR("mohamed4k-1 <mohamed4k-1@users.noreply.github.com>");
MODULE_DESCRIPTION("DRM driver for hx8399c_1080p_video_tm");
MODULE_LICENSE("GPL");
