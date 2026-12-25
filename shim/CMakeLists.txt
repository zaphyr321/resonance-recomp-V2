cmake_minimum_required(VERSION 3.22)
project(vkshim C CXX ASM)

# Lokasi source libadrenotools (git clone --recursive https://github.com/bylaws/libadrenotools)
set(ADRENOTOOLS_DIR "" CACHE PATH "path libadrenotools")

add_library(vkshim SHARED vkshim.c)
set_target_properties(vkshim PROPERTIES OUTPUT_NAME vkshim)   # -> libvkshim.so (12 huruf, sama panjang dgn libvulkan.so)
target_link_libraries(vkshim log dl)

if(ADRENOTOOLS_DIR)
  add_subdirectory(${ADRENOTOOLS_DIR} adrenotools)
  target_compile_definitions(vkshim PRIVATE USE_ADRENOTOOLS=1 USE_ADRENOTOOLS_OPEN=1)
  target_link_libraries(vkshim adrenotools)
endif()
