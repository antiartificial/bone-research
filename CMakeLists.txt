cmake_minimum_required(VERSION 3.16)
project(ServicesPreflet)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(Qt6 REQUIRED COMPONENTS Core Widgets DBus)

# Enable Qt MOC
set(CMAKE_AUTOMOC ON)

# Add executable
add_executable(services-preflet
    src/main.cpp
)

# Link libraries
target_link_libraries(services-preflet
    Qt6::Core
    Qt6::Widgets
    Qt6::DBus
)

# Install
install(TARGETS services-preflet DESTINATION bin)