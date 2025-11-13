# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_dynamic_removal_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED dynamic_removal_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(dynamic_removal_FOUND FALSE)
  elseif(NOT dynamic_removal_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(dynamic_removal_FOUND FALSE)
  endif()
  return()
endif()
set(_dynamic_removal_CONFIG_INCLUDED TRUE)

# output package information
if(NOT dynamic_removal_FIND_QUIETLY)
  message(STATUS "Found dynamic_removal: 1.0.0 (${dynamic_removal_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'dynamic_removal' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT ${dynamic_removal_DEPRECATED_QUIET})
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(dynamic_removal_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "ament_cmake_export_dependencies-extras.cmake")
foreach(_extra ${_extras})
  include("${dynamic_removal_DIR}/${_extra}")
endforeach()
