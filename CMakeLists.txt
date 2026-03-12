cmake_minimum_required(VERSION 3.10)
project(image_metadata_utility)

set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig REQUIRED)
pkg_check_modules(EXIV2 REQUIRED exiv2)

include_directories(${EXIV2_INCULDE_DIRS})
link_directories(${EXIV2_LIBRARY_DIRS})

add_executable(ImageMetadataUtility ImageMetadataUtility.cpp)
target_link_libraries(ImageMetadataUtility ${EXIV2_LIBRARIES})
