#include <stdio.h>

#include <app.h>

#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"

void app_main(void) {
    setvbuf(stdin, NULL, _IONBF, 0);

    usb_serial_jtag_vfs_set_rx_line_endings(ESP_LINE_ENDINGS_CR);
    usb_serial_jtag_vfs_set_tx_line_endings(ESP_LINE_ENDINGS_CRLF);

    usb_serial_jtag_driver_config_t usb_serial_jtag_config = {
        .rx_buffer_size = 1024,
        .tx_buffer_size = 1024
    };

    usb_serial_jtag_driver_install(&usb_serial_jtag_config);

    usb_serial_jtag_vfs_use_driver();

    app();
}
