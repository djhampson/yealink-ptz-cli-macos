#include "yealink-ptz.h"
#include <iostream>
#include <string>
#include <cstring>

void print_usage(const char* prog) {
    std::cout << "Yealink UVC86 PTZ Control - C++ Version\n\n";
    std::cout << "Usage:\n";
    std::cout << "  " << prog << " --status\n";
    std::cout << "  " << prog << " --pan <degrees> [--tilt <degrees>] [--zoom <percent>]\n";
    std::cout << "  " << prog << " --home\n\n";
    std::cout << "Examples:\n";
    std::cout << "  " << prog << " --status\n";
    std::cout << "  " << prog << " --pan 45 --tilt 20 --zoom 50\n";
    std::cout << "  " << prog << " --home\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 0;
    }

    YealinkPTZ ptz;

    if (!ptz.init()) {
        std::cerr << "Failed to initialize camera\n";
        return 1;
    }

    bool show_status = false;
    bool go_home = false;
    float pan = 0, tilt = 0;
    int zoom = 0;
    bool set_pan = false, set_tilt = false, set_zoom = false;

    // Parse arguments
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];

        if (arg == "--status") {
            show_status = true;
        } else if (arg == "--home") {
            go_home = true;
        } else if (arg == "--pan" && i + 1 < argc) {
            pan = std::stof(argv[++i]);
            set_pan = true;
        } else if (arg == "--tilt" && i + 1 < argc) {
            tilt = std::stof(argv[++i]);
            set_tilt = true;
        } else if (arg == "--zoom" && i + 1 < argc) {
            zoom = std::stoi(argv[++i]);
            set_zoom = true;
        } else {
            std::cerr << "Unknown argument: " << arg << "\n";
            print_usage(argv[0]);
            return 1;
        }
    }

    // Execute commands
    if (show_status) {
        float current_pan, current_tilt;
        int current_zoom;

        std::cout << "\n==================================================\n";
        std::cout << "YEALINK UVC86 CAMERA STATUS\n";
        std::cout << "==================================================\n";

        if (ptz.get_pan_tilt(current_pan, current_tilt)) {
            printf("Pan:  %+7.2f deg\n", current_pan);
            printf("Tilt: %+7.2f deg\n", current_tilt);
        }

        if (ptz.get_zoom(current_zoom)) {
            printf("Zoom: %3d%%\n", current_zoom);
        }

        std::cout << "==================================================\n\n";
    }

    if (go_home) {
        std::cout << "Moving to home position...\n";
        ptz.set_pan_tilt(0, 0);
        ptz.set_zoom(0);
    }

    if (set_pan || set_tilt) {
        float current_pan, current_tilt;

        // Get current position for values not specified
        if (!set_pan || !set_tilt) {
            ptz.get_pan_tilt(current_pan, current_tilt);
            if (!set_pan) pan = current_pan;
            if (!set_tilt) tilt = current_tilt;
        }

        ptz.set_pan_tilt(pan, tilt);
    }

    if (set_zoom) {
        ptz.set_zoom(zoom);
    }

    ptz.cleanup();
    return 0;
}
