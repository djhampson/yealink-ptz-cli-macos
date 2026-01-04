cmake_minimum_required(VERSION 3.16)

project(yealink-ptz-cli VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find libusb via pkg-config (macOS)
find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBUSB REQUIRED libusb-1.0)

# Sources
set(SOURCES
    src/yealink-ptz-cli.cpp
    src/yealink-ptz-libusb.cpp
)

set(HEADERS
    src/yealink-ptz.h
)

# Create executable
add_executable(yealink-ptz-cli
    ${SOURCES}
    ${HEADERS}
)

# Include and link libusb
target_include_directories(yealink-ptz-cli PRIVATE
    ${LIBUSB_INCLUDE_DIRS}
)

target_link_directories(yealink-ptz-cli PRIVATE
    ${LIBUSB_LIBRARY_DIRS}
)

target_link_libraries(yealink-ptz-cli PRIVATE
    ${LIBUSB_LINK_LIBRARIES}
)

# Installation
install(TARGETS yealink-ptz-cli
    RUNTIME DESTINATION bin
)
