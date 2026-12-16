// SPDX-License-Identifier: GPL-2.0-only
/*
 * ASoC driver for Awinic AW87319 I2C speaker amplifier
 */

#include <linux/delay.h>
#include <linux/gpio/consumer.h>
#include <linux/i2c.h>
#include <linux/module.h>
#include <linux/of.h>
#include <sound/soc.h>

struct aw87319_priv {
	struct i2c_client *client;
	struct gpio_desc *gpiod_reset;
};

struct aw87319_reg_val {
	u8 reg;
	u8 val;
};

static const struct aw87319_reg_val aw87319_spk_init[] = {
	{ 0x64, 0x2c }, /* Hardware unlock / boost setup */
	{ 0x02, 0x28 }, /* BATSAFE */
	{ 0x03, 0x07 }, /* BOV */
	{ 0x04, 0x07 }, /* BP */
	{ 0x05, 0x0d }, /* Gain */
	{ 0x06, 0x03 }, /* AGC3 Po */
	{ 0x07, 0x52 }, /* AGC3 */
	{ 0x08, 0x28 }, /* AGC2 */
	{ 0x09, 0x02 }, /* AGC1 */
	{ 0x01, 0x03 }, /* Class-D enable, boost enable */
	{ 0x01, 0x07 }, /* Chip enable, Class-D enable, boost enable */
};

static int aw87319_power_on(struct aw87319_priv *aw)
{
	int ret;
	size_t i;

	if (aw->gpiod_reset) {
		gpiod_set_value_cansleep(aw->gpiod_reset, 0);
		usleep_range(1000, 2000);
		gpiod_set_value_cansleep(aw->gpiod_reset, 1);
		msleep(10);
	}

	for (i = 0; i < ARRAY_SIZE(aw87319_spk_init); i++) {
		ret = i2c_smbus_write_byte_data(aw->client,
						aw87319_spk_init[i].reg,
						aw87319_spk_init[i].val);
		if (ret < 0) {
			dev_err(&aw->client->dev,
				"Failed to write reg 0x%02x: %d\n",
				aw87319_spk_init[i].reg, ret);
			gpiod_set_value_cansleep(aw->gpiod_reset, 0);
			return ret;
		}
	}

	return 0;
}

static void aw87319_power_off(struct aw87319_priv *aw)
{
	i2c_smbus_write_byte_data(aw->client, 0x01, 0x00);
	if (aw->gpiod_reset) {
		gpiod_set_value_cansleep(aw->gpiod_reset, 0);
		usleep_range(1000, 2000);
	}
}

static int aw87319_drv_event(struct snd_soc_dapm_widget *w,
			     struct snd_kcontrol *kcontrol, int event)
{
	struct snd_soc_component *c = snd_soc_dapm_to_component(w->dapm);
	struct aw87319_priv *aw = snd_soc_component_get_drvdata(c);

	switch (event) {
	case SND_SOC_DAPM_POST_PMU:
		return aw87319_power_on(aw);
	case SND_SOC_DAPM_PRE_PMD:
		aw87319_power_off(aw);
		return 0;
	default:
		WARN_ON_ONCE(1);
		return -EINVAL;
	}
}

static const struct snd_soc_dapm_widget aw87319_dapm_widgets[] = {
	SND_SOC_DAPM_INPUT("IN"),
	SND_SOC_DAPM_OUT_DRV_E("DRV", SND_SOC_NOPM, 0, 0, NULL, 0,
			       aw87319_drv_event,
			       SND_SOC_DAPM_POST_PMU | SND_SOC_DAPM_PRE_PMD),
	SND_SOC_DAPM_OUTPUT("OUT"),
};

static const struct snd_soc_dapm_route aw87319_dapm_routes[] = {
	{ "DRV", NULL, "IN" },
	{ "OUT", NULL, "DRV" },
};

static const struct snd_soc_component_driver aw87319_component_driver = {
	.dapm_widgets = aw87319_dapm_widgets,
	.num_dapm_widgets = ARRAY_SIZE(aw87319_dapm_widgets),
	.dapm_routes = aw87319_dapm_routes,
	.num_dapm_routes = ARRAY_SIZE(aw87319_dapm_routes),
};

static int aw87319_i2c_probe(struct i2c_client *client)
{
	struct device *dev = &client->dev;
	struct aw87319_priv *aw;

	aw = devm_kzalloc(dev, sizeof(*aw), GFP_KERNEL);
	if (!aw)
		return -ENOMEM;

	aw->client = client;
	i2c_set_clientdata(client, aw);

	aw->gpiod_reset = devm_gpiod_get_optional(dev, "reset", GPIOD_OUT_LOW);
	if (IS_ERR(aw->gpiod_reset))
		return dev_err_probe(dev, PTR_ERR(aw->gpiod_reset),
				     "Failed to get 'reset' gpio\n");

	return devm_snd_soc_register_component(dev, &aw87319_component_driver,
					       NULL, 0);
}

static const struct of_device_id aw87319_of_match[] = {
	{ .compatible = "awinic,aw87319" },
	{ }
};
MODULE_DEVICE_TABLE(of, aw87319_of_match);

static const struct i2c_device_id aw87319_i2c_id[] = {
	{ "aw87319" },
	{ }
};
MODULE_DEVICE_TABLE(i2c, aw87319_i2c_id);

static struct i2c_driver aw87319_i2c_driver = {
	.driver = {
		.name = "aw87319",
		.of_match_table = of_match_ptr(aw87319_of_match),
	},
	.probe = aw87319_i2c_probe,
	.id_table = aw87319_i2c_id,
};
module_i2c_driver(aw87319_i2c_driver);

MODULE_DESCRIPTION("ASoC Awinic AW87319 Audio Amplifier driver");
MODULE_LICENSE("GPL");
