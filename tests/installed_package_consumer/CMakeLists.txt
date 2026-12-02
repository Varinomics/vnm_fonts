cmake_minimum_required(VERSION 3.21)

# The standalone case finds and links the installed SDK. A second configure
# reaches the same package through an existing source dependency.
project(vnm_fonts_installed_package_consumer LANGUAGES CXX)

if(NOT VNM_FONTS_EXPECTED_PREFIX)
    message(FATAL_ERROR "VNM_FONTS_EXPECTED_PREFIX must identify the staged installation.")
endif()
if(VNM_FONTS_PREEXISTING_SOURCE_DIR)
    add_subdirectory("${VNM_FONTS_PREEXISTING_SOURCE_DIR}" source-fonts)
endif()
find_package(vnm_fonts CONFIG REQUIRED
    PATHS "${VNM_FONTS_EXPECTED_PREFIX}" NO_DEFAULT_PATH)
if(VNM_FONTS_PREEXISTING_SOURCE_DIR)
    get_target_property(resources vnm::fonts VNM_FONTS_RESOURCE_DIRECTORY)
    if(NOT resources STREQUAL "${VNM_FONTS_PREEXISTING_SOURCE_DIR}/fonts")
        message(FATAL_ERROR "Package discovery changed the source target's resource directory")
    endif()
endif()
file(REAL_PATH "${VNM_FONTS_EXPECTED_PREFIX}" expected_prefix)
file(REAL_PATH "${vnm_fonts_DIR}" resolved_package)
cmake_path(IS_PREFIX expected_prefix "${resolved_package}" NORMALIZE package_is_staged)
if(NOT package_is_staged)
    message(FATAL_ERROR "vnm_fonts resolved outside the staged installation: ${resolved_package}")
endif()

if(NOT TARGET vnm::fonts)
    message(FATAL_ERROR "The installed package did not define vnm::fonts.")
endif()
if(NOT VNM_FONTS_DIRECTORY)
    message(FATAL_ERROR "The installed package did not set VNM_FONTS_DIRECTORY.")
endif()
if(NOT EXISTS ${VNM_FONTS_DIRECTORY}/RobotoCondensed-Regular.ttf)
    message(FATAL_ERROR
        "The installed VNM_FONTS_DIRECTORY (${VNM_FONTS_DIRECTORY}) does not hold "
        "the shipped fonts, so the file contract does not survive installation.")
endif()

# Linking is the assertion. An unresolved vnm_fonts::register_shipped_font is
# exactly how the missing package surfaced in vnm_framework's packaging smoke
# test, so the call has to be reachable from a real link, not merely compiled.
add_executable(consumer consumer.cpp)
target_link_libraries(consumer PRIVATE vnm::fonts)

add_executable(subset_consumer ../vnm_fonts_subset_tests.cpp)
target_link_libraries(subset_consumer PRIVATE vnm::fonts)
vnm_fonts_embed_subset(subset_consumer FontAwesome.otf msdf/RobotoCondensed-Light.ttf)
