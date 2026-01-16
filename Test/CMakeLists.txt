cmake_minimum_required(VERSION 3.10)
project(ORd_Model)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add source files
set(SOURCES
    main_refactored.cpp
    currents.cpp
    calcium.cpp
)

# Add header files
set(HEADERS
    constants.h
    state.h
    currents.h
    calcium.h
)

# Create executable
add_executable(ord_model ${SOURCES} ${HEADERS})

# Link math library
target_link_libraries(ord_model m)

# Set output directory
set_target_properties(ord_model PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# Add compilation options
if(MSVC)
    target_compile_options(ord_model PRIVATE /W4)
else()
    target_compile_options(ord_model PRIVATE -Wall -Wextra -O2)
endif()
