#!/bin/bash
set -e

echo "=========================================="
echo "Yealink PTZ CLI Tool Build Script"
echo "=========================================="

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

# Check for Homebrew
if ! command -v brew &>/dev/null; then
    echo -e "${RED}Error: Homebrew not found${NC}"
    exit 1
fi

# Install dependencies
echo -e "\n${YELLOW}[1/3] Checking dependencies...${NC}"

DEPS_TO_INSTALL=()

if ! command -v cmake &>/dev/null; then
    DEPS_TO_INSTALL+=("cmake")
fi

if ! brew list libusb &>/dev/null; then
    DEPS_TO_INSTALL+=("libusb")
fi

if ! command -v pkg-config &>/dev/null; then
    DEPS_TO_INSTALL+=("pkg-config")
fi

if [ ${#DEPS_TO_INSTALL[@]} -gt 0 ]; then
    echo -e "${YELLOW}Installing: ${DEPS_TO_INSTALL[*]}${NC}"
    brew install "${DEPS_TO_INSTALL[@]}"
else
    echo -e "${GREEN}✓ All dependencies installed${NC}"
fi

# Build
echo -e "\n${YELLOW}[2/3] Building...${NC}"

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
BUILD_DIR="$SCRIPT_DIR/build"

rm -rf "$BUILD_DIR"
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

cmake .. -DCMAKE_BUILD_TYPE=Release

if [ $? -ne 0 ]; then
    echo -e "${RED}CMake configuration failed${NC}"
    exit 1
fi

make -j$(sysctl -n hw.ncpu)

if [ $? -ne 0 ]; then
    echo -e "${RED}Build failed${NC}"
    exit 1
fi

echo -e "${GREEN}✓ Build successful!${NC}"

# Test
echo -e "\n${YELLOW}[3/3] Testing...${NC}"

if [ -f "$BUILD_DIR/yealink-ptz-cli" ]; then
    echo -e "${GREEN}✓ Executable created: $BUILD_DIR/yealink-ptz-cli${NC}"
    echo ""
    echo "To test (requires camera connected):"
    echo "  sudo $BUILD_DIR/yealink-ptz-cli --status"
    echo ""
    echo "To install system-wide:"
    echo "  sudo cp $BUILD_DIR/yealink-ptz-cli /usr/local/bin/"
else
    echo -e "${RED}Build failed - executable not found${NC}"
    exit 1
fi

echo -e "\n${GREEN}Build complete!${NC}"
