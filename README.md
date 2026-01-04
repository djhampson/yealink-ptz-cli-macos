# Yealink PTZ CLI - macOS

Command-line tool for controlling Yealink UVC86 camera Pan, Tilt, and Zoom on macOS.

## Features

- Control PTZ camera from the command line
- No conflicts with video streaming
- Real-time camera control
- Uses libusb for direct USB communication

## Building

### Prerequisites

```bash
# Install dependencies via Homebrew
brew install libusb cmake pkg-config
```

### Build Steps

Use the provided build script:

```bash
./build-cli.sh
```

Or build manually:

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(sysctl -n hw.ncpu)
```

The executable will be created at `build/yealink-ptz-cli`.

## Installation

To install system-wide:

```bash
sudo cp build/yealink-ptz-cli /usr/local/bin/
```

## Usage

### Check camera status
```bash
sudo yealink-ptz-cli --status
```

### Move camera
```bash
sudo yealink-ptz-cli --pan 45 --tilt 20 --zoom 50
```

### Return to home position
```bash
sudo yealink-ptz-cli --home
```

### Command-line options
- `--status` - Display current pan, tilt, and zoom values
- `--pan <degrees>` - Set pan position in degrees
- `--tilt <degrees>` - Set tilt position in degrees
- `--zoom <percent>` - Set zoom level (0-100%)
- `--home` - Return camera to center position (0, 0, 0)

## Technical Details

This tool uses libusb to send UVC control transfers directly to the camera without interfering with the video stream. It communicates with the Yealink UVC86 camera (VID: 0x6993, PID: 0xB050) using standard UVC PTZ control commands.
