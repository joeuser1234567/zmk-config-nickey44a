#define DT_DRV_COMPAT nickey_lpps_auto_mouse

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <drivers/input_processor.h>

#include "lpps_auto_mouse.h"

struct lpps_auto_mouse_config {
    const struct device *processor;
    int32_t threshold;
};

static int lpps_auto_mouse_handle_event(const struct device *dev, struct input_event *event,
                                        uint32_t layer, uint32_t timeout,
                                        struct zmk_input_processor_state *state) {
    const struct lpps_auto_mouse_config *cfg = dev->config;

    /* Do not discard the event: small pointer movements and zero-valued sync
     * events must still reach the input listener, without refreshing the layer. */
    if (event->type != INPUT_EV_REL ||
        (event->code != INPUT_REL_X && event->code != INPUT_REL_Y) ||
        !lpps_auto_mouse_should_activate(event->value, cfg->threshold)) {
        return ZMK_INPUT_PROC_CONTINUE;
    }

    return zmk_input_processor_handle_event(cfg->processor, event, layer, timeout, state);
}

static const struct zmk_input_processor_driver_api lpps_auto_mouse_api = {
    .handle_event = lpps_auto_mouse_handle_event,
};

#define LPPS_AUTO_MOUSE_INST(n)                                                                    \
    BUILD_ASSERT(DT_INST_PROP(n, threshold) >= 0, "Auto mouse threshold must be nonnegative");      \
    static const struct lpps_auto_mouse_config lpps_auto_mouse_config_##n = {                       \
        .processor = DEVICE_DT_GET(DT_INST_PHANDLE(n, processor)),                                 \
        .threshold = DT_INST_PROP(n, threshold),                                                   \
    };                                                                                            \
    DEVICE_DT_INST_DEFINE(n, NULL, NULL, NULL, &lpps_auto_mouse_config_##n,                          \
                          POST_KERNEL, CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &lpps_auto_mouse_api);

DT_INST_FOREACH_STATUS_OKAY(LPPS_AUTO_MOUSE_INST)
