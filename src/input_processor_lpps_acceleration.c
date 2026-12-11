#define DT_DRV_COMPAT nickey_lpps_acceleration

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <drivers/input_processor.h>

#include "lpps_acceleration.h"

struct lpps_acceleration_config {
    int32_t full_speed;
};

struct lpps_acceleration_data {
    int32_t x_remainder;
    int32_t y_remainder;
};

static int lpps_acceleration_handle_event(const struct device *dev, struct input_event *event,
                                          uint32_t param1, uint32_t param2,
                                          struct zmk_input_processor_state *state) {
    ARG_UNUSED(param1);
    ARG_UNUSED(param2);
    ARG_UNUSED(state);
    if (event->type != INPUT_EV_REL ||
        (event->code != INPUT_REL_X && event->code != INPUT_REL_Y)) {
        return ZMK_INPUT_PROC_CONTINUE;
    }
    const struct lpps_acceleration_config *cfg = dev->config;
    struct lpps_acceleration_data *data = dev->data;
    int32_t *remainder = event->code == INPUT_REL_X ? &data->x_remainder : &data->y_remainder;
    event->value = lpps_accelerate(event->value, cfg->full_speed, remainder);
    return ZMK_INPUT_PROC_CONTINUE;
}

static const struct zmk_input_processor_driver_api lpps_acceleration_api = {
    .handle_event = lpps_acceleration_handle_event,
};

#define LPPS_ACCELERATION_INST(n)                                                                  \
    BUILD_ASSERT(DT_INST_PROP(n, full_speed) > 0 && DT_INST_PROP(n, full_speed) <= 127,               \
                 "Full-speed threshold must be between 1 and 127");                              \
    static const struct lpps_acceleration_config lpps_acceleration_config_##n = {                   \
        .full_speed = DT_INST_PROP(n, full_speed),                                                 \
    };                                                                                            \
    static struct lpps_acceleration_data lpps_acceleration_data_##n;                                \
    DEVICE_DT_INST_DEFINE(n, NULL, NULL, &lpps_acceleration_data_##n, &lpps_acceleration_config_##n,  \
                          POST_KERNEL, CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &lpps_acceleration_api);

DT_INST_FOREACH_STATUS_OKAY(LPPS_ACCELERATION_INST)
