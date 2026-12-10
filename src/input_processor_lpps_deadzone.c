#define DT_DRV_COMPAT nickey_lpps_deadzone

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <drivers/input_processor.h>

#include "lpps_deadzone.h"

struct lpps_deadzone_config {
    int32_t threshold;
};

struct lpps_deadzone_data {
    bool frame_has_motion;
};

static int lpps_deadzone_handle_event(const struct device *dev, struct input_event *event,
                                      uint32_t param1, uint32_t param2,
                                      struct zmk_input_processor_state *state) {
    ARG_UNUSED(param1);
    ARG_UNUSED(param2);
    ARG_UNUSED(state);

    if (event->type != INPUT_EV_REL ||
        (event->code != INPUT_REL_X && event->code != INPUT_REL_Y)) {
        return ZMK_INPUT_PROC_CONTINUE;
    }

    const struct lpps_deadzone_config *cfg = dev->config;
    struct lpps_deadzone_data *data = dev->data;
    return lpps_deadzone_filter(&event->value, cfg->threshold, event->sync,
                                &data->frame_has_motion)
               ? ZMK_INPUT_PROC_CONTINUE
               : ZMK_INPUT_PROC_STOP;
}

static const struct zmk_input_processor_driver_api lpps_deadzone_api = {
    .handle_event = lpps_deadzone_handle_event,
};

#define LPPS_DEADZONE_INST(n)                                                                       \
    BUILD_ASSERT(DT_INST_PROP(n, threshold) >= 0 && DT_INST_PROP(n, threshold) <= 127,               \
                 "LPPS deadzone threshold must be between 0 and 127");                            \
    static const struct lpps_deadzone_config lpps_deadzone_config_##n = {                           \
        .threshold = DT_INST_PROP(n, threshold),                                                   \
    };                                                                                            \
    static struct lpps_deadzone_data lpps_deadzone_data_##n;                                        \
    DEVICE_DT_INST_DEFINE(n, NULL, NULL, &lpps_deadzone_data_##n, &lpps_deadzone_config_##n,          \
                          POST_KERNEL, CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &lpps_deadzone_api);

DT_INST_FOREACH_STATUS_OKAY(LPPS_DEADZONE_INST)
