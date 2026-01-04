#include "yealink-ptz.h"
#include <libusb.h>
#include <cstring>
#include <iostream>

YealinkPTZ::YealinkPTZ() : ctx(nullptr), device(nullptr) {
}

YealinkPTZ::~YealinkPTZ() {
    cleanup();
}

bool YealinkPTZ::init() {
    libusb_context** ctx_ptr = reinterpret_cast<libusb_context**>(&ctx);
    int ret = libusb_init(ctx_ptr);
    if (ret < 0) {
        std::cerr << "[Yealink PTZ] Failed to initialize libusb: "
                  << libusb_error_name(ret) << "\n";
        return false;
    }

    return find_camera();
}

void YealinkPTZ::cleanup() {
    if (device) {
        libusb_close(static_cast<libusb_device_handle*>(device));
        device = nullptr;
    }
    if (ctx) {
        libusb_exit(static_cast<libusb_context*>(ctx));
        ctx = nullptr;
    }
}

bool YealinkPTZ::find_camera() {
    if (!ctx) return false;

    device = libusb_open_device_with_vid_pid(static_cast<libusb_context*>(ctx),
                                              YEALINK_VENDOR_ID, YEALINK_PRODUCT_ID);

    if (!device) {
        std::cerr << "[Yealink PTZ] Camera not found (VID:PID = "
                  << std::hex << YEALINK_VENDOR_ID << ":" << YEALINK_PRODUCT_ID
                  << std::dec << ")\n";
        return false;
    }

    // Don't detach kernel driver - this would disrupt video streaming
    // UVC control transfers should work without detaching

    std::cout << "[Yealink PTZ] Camera found and ready\n";
    return true;
}

bool YealinkPTZ::get_pan_tilt(float &pan, float &tilt) {
    if (!device) return false;

    uint8_t data[8];
    int ret = libusb_control_transfer(
        static_cast<libusb_device_handle*>(device),
        0xA1,  // bmRequestType: Device-to-Host, Class, Interface
        GET_CUR,
        CONTROL_PAN_TILT,
        UVC_INTERFACE << 8,
        data,
        sizeof(data),
        10000  // 10 second timeout
    );

    if (ret < 0) {
        std::cerr << "[Yealink PTZ] Failed to read pan/tilt: "
                  << libusb_error_name(ret) << "\n";
        return false;
    }

    // Unpack int32 values (little-endian)
    int32_t pan_arcsec = data[0] | (data[1] << 8) | (data[2] << 16) | (data[3] << 24);
    int32_t tilt_arcsec = data[4] | (data[5] << 8) | (data[6] << 16) | (data[7] << 24);

    // Convert arc-seconds to degrees
    pan = pan_arcsec / 3600.0f;
    tilt = tilt_arcsec / 3600.0f;

    return true;
}

bool YealinkPTZ::set_pan_tilt(float pan_degrees, float tilt_degrees) {
    if (!device) return false;

    // Convert degrees to arc-seconds
    int32_t pan_arcsec = static_cast<int32_t>(pan_degrees * 3600);
    int32_t tilt_arcsec = static_cast<int32_t>(tilt_degrees * 3600);

    // Pack as little-endian int32
    uint8_t data[8];
    data[0] = pan_arcsec & 0xFF;
    data[1] = (pan_arcsec >> 8) & 0xFF;
    data[2] = (pan_arcsec >> 16) & 0xFF;
    data[3] = (pan_arcsec >> 24) & 0xFF;
    data[4] = tilt_arcsec & 0xFF;
    data[5] = (tilt_arcsec >> 8) & 0xFF;
    data[6] = (tilt_arcsec >> 16) & 0xFF;
    data[7] = (tilt_arcsec >> 24) & 0xFF;

    int ret = libusb_control_transfer(
        static_cast<libusb_device_handle*>(device),
        0x21,  // bmRequestType: Host-to-Device, Class, Interface
        SET_CUR,
        CONTROL_PAN_TILT,
        UVC_INTERFACE << 8,
        data,
        sizeof(data),
        10000  // 10 second timeout
    );

    if (ret < 0) {
        std::cerr << "[Yealink PTZ] Failed to set pan/tilt: "
                  << libusb_error_name(ret) << "\n";
        return false;
    }

    printf("[Yealink PTZ] Set Pan=%.2f°, Tilt=%.2f°\n", pan_degrees, tilt_degrees);
    return true;
}

bool YealinkPTZ::get_zoom(int &zoom) {
    if (!device) return false;

    uint8_t data[2];
    int ret = libusb_control_transfer(
        static_cast<libusb_device_handle*>(device),
        0xA1,
        GET_CUR,
        CONTROL_ZOOM,
        UVC_INTERFACE << 8,
        data,
        sizeof(data),
        10000
    );

    if (ret < 0) {
        std::cerr << "[Yealink PTZ] Failed to read zoom: "
                  << libusb_error_name(ret) << "\n";
        return false;
    }

    // Unpack uint16 (little-endian)
    zoom = data[0] | (data[1] << 8);
    return true;
}

bool YealinkPTZ::set_zoom(int zoom_percent) {
    if (!device) return false;

    // Clamp to 0-100
    if (zoom_percent < 0) zoom_percent = 0;
    if (zoom_percent > 100) zoom_percent = 100;

    uint8_t data[2];
    data[0] = zoom_percent & 0xFF;
    data[1] = (zoom_percent >> 8) & 0xFF;

    int ret = libusb_control_transfer(
        static_cast<libusb_device_handle*>(device),
        0x21,
        SET_CUR,
        CONTROL_ZOOM,
        UVC_INTERFACE << 8,
        data,
        sizeof(data),
        10000
    );

    if (ret < 0) {
        std::cerr << "[Yealink PTZ] Failed to set zoom: "
                  << libusb_error_name(ret) << "\n";
        return false;
    }

    printf("[Yealink PTZ] Set Zoom=%d%%\n", zoom_percent);
    return true;
}

bool YealinkPTZ::is_connected() const {
    return device != nullptr;
}
