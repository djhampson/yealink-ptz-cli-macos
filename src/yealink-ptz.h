#pragma once

#include <cstdint>

// Yealink UVC86 Camera USB identifiers
#define YEALINK_VENDOR_ID  0x6993
#define YEALINK_PRODUCT_ID 0xB050

// UVC Control Selectors
#define CONTROL_PAN_TILT 0x0D00
#define CONTROL_ZOOM     0x0B00
#define UVC_INTERFACE    1

// UVC Request Types
#define GET_CUR 0x81
#define SET_CUR 0x01

class YealinkPTZ {
public:
    YealinkPTZ();
    ~YealinkPTZ();

    bool init();
    void cleanup();

    bool get_pan_tilt(float &pan, float &tilt);
    bool set_pan_tilt(float pan_degrees, float tilt_degrees);

    bool get_zoom(int &zoom);
    bool set_zoom(int zoom_percent);

    bool is_connected() const;

private:
    void* ctx;      // Platform-specific context (libusb_context* or YealinkPTZImpl*)
    void* device;   // Platform-specific device handle

    bool find_camera();
};
