cmake_minimum_required(VERSION 3.16)
project(ADVENTURE_FullWave C)

# Build configuration
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE
      Release
      CACHE STRING "Build type" FORCE)
endif()
string(APPEND CMAKE_C_FLAGS_RELEASE " -O2 -Wall")
string(APPEND CMAKE_C_FLAGS_DEBUG " -g -Wall")

# Build mode toggles (Step 1 builds lib/std variants)
option(BUILD_SINGLE "Build single-mode artifacts" ON)
option(BUILD_PARALLEL "Build MPI parallel-mode artifacts" ON)
option(BUILD_HIERARCHICAL "Build hierarchical-mode artifacts" ON)

# Operating system define used by sources
set(ADVFW_OS
    "__ADVFW_OS_UNIX__"
    CACHE STRING "OS define used by sources")

# ADVENTURE installation (assumed at $HOME/ADVENTURE by default)
set(ADV_ROOT
    "$ENV{HOME}/ADVENTURE"
    CACHE PATH "ADVENTURE installation root")
# Derive include/lib directories from ADV_ROOT (override ADV_ROOT to relocate)
set(ADV_INCLUDE_DIR "${ADV_ROOT}/include")
set(ADV_LIBRARY_DIR "${ADV_ROOT}/lib")

# Imported static libraries from ADVENTURE
add_library(AdvBase STATIC IMPORTED GLOBAL)
set_target_properties(AdvBase PROPERTIES IMPORTED_LOCATION
                                         "${ADV_LIBRARY_DIR}/libAdvBase.a")
add_library(AdvDocIO STATIC IMPORTED GLOBAL)
set_target_properties(AdvDocIO PROPERTIES IMPORTED_LOCATION
                                          "${ADV_LIBRARY_DIR}/libAdvDocIO.a")
add_library(AdvFileIO STATIC IMPORTED GLOBAL)
set_target_properties(AdvFileIO PROPERTIES IMPORTED_LOCATION
                                           "${ADV_LIBRARY_DIR}/libAdvFileIO.a")

# Interface target to propagate include paths and link libs
add_library(adventure_io INTERFACE)
target_include_directories(adventure_io INTERFACE "${ADV_INCLUDE_DIR}")
# Prefer dependent libs first, bases last; wrap in a link group to resolve
# circular refs
target_link_libraries(adventure_io INTERFACE -Wl,--start-group AdvDocIO
                                             AdvFileIO AdvBase -Wl,--end-group)

# Optional: allow extra flags from advsys-config if present
find_program(ADVSYS_CONFIG advsys-config)
set(ADV_CFLAGS
    ""
    CACHE STRING "Extra CFLAGS (e.g., from advsys-config --cflags)")
set(ADV_LIBS
    ""
    CACHE STRING "Extra LIBS (e.g., from advsys-config --libs docio)")
if(ADVSYS_CONFIG AND NOT ADV_CFLAGS)
  execute_process(
    COMMAND ${ADVSYS_CONFIG} --cflags
    OUTPUT_VARIABLE _adv_cflags
    OUTPUT_STRIP_TRAILING_WHITESPACE)
  set(ADV_CFLAGS
      "${_adv_cflags}"
      CACHE STRING "" FORCE)
endif()
if(ADVSYS_CONFIG AND NOT ADV_LIBS)
  execute_process(
    COMMAND ${ADVSYS_CONFIG} --libs docio
    OUTPUT_VARIABLE _adv_libs
    OUTPUT_STRIP_TRAILING_WHITESPACE)
  set(ADV_LIBS
      "${_adv_libs}"
      CACHE STRING "" FORCE)
endif()

if(ADV_LIBS)
  separate_arguments(_adv_libs NATIVE_COMMAND ${ADV_LIBS})
  target_link_libraries(adventure_io INTERFACE ${_adv_libs})
endif()

# Allow manual extra libs (e.g., "-lAlib -lZ")
set(ADV_EXTRA_LIBS
    ""
    CACHE STRING "Additional libraries for ADVENTURE linkage")
if(ADV_EXTRA_LIBS)
  separate_arguments(_adv_extra NATIVE_COMMAND ${ADV_EXTRA_LIBS})
  target_link_libraries(adventure_io INTERFACE ${_adv_extra})
endif()

add_subdirectory(lib/std)
add_subdirectory(lib/fem)
add_subdirectory(lib/mymt_aij_solver)
add_subdirectory(lib/hddm)
add_subdirectory(tools/makefem)
add_subdirectory(tools/makeUCD)
add_subdirectory(tools/makepml)
add_subdirectory(tools/chpch)
add_subdirectory(main/fullwave)

# ------------------------------------------------------------------
# Install (executables to $HOME/ADVENTURE/bin by default)
# ------------------------------------------------------------------
if(NOT CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
  # Respect user-provided CMAKE_INSTALL_PREFIX
else()
  # Default to ADV_ROOT (e.g., $HOME/ADVENTURE)
  set(CMAKE_INSTALL_PREFIX
      "${ADV_ROOT}"
      CACHE PATH "Install prefix" FORCE)
endif()

set(ADVFW_EXECUTABLES adv_makefem adv_makeUCD adv_makepml adv_chpch)
if(BUILD_SINGLE)
  list(APPEND ADVFW_EXECUTABLES adv_fullwave-s)
endif()
if(BUILD_PARALLEL)
  list(APPEND ADVFW_EXECUTABLES adv_fullwave-p)
endif()
if(BUILD_HIERARCHICAL)
  list(APPEND ADVFW_EXECUTABLES adv_fullwave-h)
endif()

foreach(EXE ${ADVFW_EXECUTABLES})
  if(TARGET ${EXE})
    install(TARGETS ${EXE} RUNTIME DESTINATION bin)
  endif()
endforeach()
