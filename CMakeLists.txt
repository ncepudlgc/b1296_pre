cmake_minimum_required(VERSION 3.10)
project(TwelveDataClient)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(Boost REQUIRED COMPONENTS system)
find_package(OpenSSL REQUIRED)
find_package(PkgConfig REQUIRED)

# Find nlohmann/json
find_path(JSON_INCLUDE_DIR nlohmann/json.hpp
    PATHS
    /usr/include
    /usr/local/include
    /opt/homebrew/include
)

if(NOT JSON_INCLUDE_DIR)
    message(FATAL_ERROR "nlohmann/json not found. Please install it using your package manager.")
endif()

# Find websocketpp
find_path(WEBSOCKETPP_INCLUDE_DIR websocketpp/config/asio_client.hpp
    PATHS
    ${CMAKE_SOURCE_DIR}/third_party/websocketpp
    /usr/include
    /usr/local/include
    /opt/homebrew/include
)

if(NOT WEBSOCKETPP_INCLUDE_DIR)
    message(WARNING "websocketpp not found in third_party/. Please clone it:")
    message("  git clone https://github.com/zaphoyd/websocketpp.git third_party/websocketpp")
    message(FATAL_ERROR "websocketpp is required")
endif()

# Include directories
include_directories(
    ${JSON_INCLUDE_DIR}
    ${WEBSOCKETPP_INCLUDE_DIR}
)

# Source files
set(SOURCES
    main.cpp
    WebSocketClient.cpp
    Logger.cpp
)

# Create executable
add_executable(twelve_data_client ${SOURCES})

# Link libraries
target_link_libraries(twelve_data_client
    ${Boost_LIBRARIES}
    OpenSSL::SSL
    OpenSSL::Crypto
    pthread
)

# Compiler flags
target_compile_options(twelve_data_client PRIVATE
    -Wall
    -Wextra
)

# Installation
install(TARGETS twelve_data_client
    RUNTIME DESTINATION bin
)

# Print configuration summary
message(STATUS "Configuration Summary:")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Boost Libraries: ${Boost_LIBRARIES}")
message(STATUS "  JSON Include: ${JSON_INCLUDE_DIR}")
message(STATUS "  WebSocketPP Include: ${WEBSOCKETPP_INCLUDE_DIR}")
