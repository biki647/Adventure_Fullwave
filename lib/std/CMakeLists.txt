set(FW_STD_SOURCES
    struct.c
    mem.c
    timefunc.c
    iofunc.c
    comm_mpi.c
    fdname.c
    fileio.c
    func_main.c
    sort.c
    real.c
    complex_adv.c
    errormessage.c)

function(add_fw_variant target_name mode_define)
  add_library(${target_name} STATIC ${FW_STD_SOURCES})
  target_include_directories(${target_name} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
  target_compile_definitions(${target_name} PRIVATE ${ADVFW_OS} ${mode_define})
  target_link_libraries(${target_name} PUBLIC adventure_io)
  if(ADV_CFLAGS)
    separate_arguments(_adv_cflags NATIVE_COMMAND ${ADV_CFLAGS})
    target_compile_options(${target_name} PRIVATE ${_adv_cflags})
  endif()
endfunction()

if(BUILD_SINGLE)
  add_fw_variant(fw-s __ADVFW_SINGLE_MODE__)
endif()

if(BUILD_PARALLEL OR BUILD_HIERARCHICAL)
  find_package(MPI REQUIRED COMPONENTS C)
endif()

if(BUILD_PARALLEL)
  add_fw_variant(fw-p __ADVFW_PARALLEL_MODE__)
  target_link_libraries(fw-p PRIVATE MPI::MPI_C)
endif()

if(BUILD_HIERARCHICAL)
  add_fw_variant(fw-h __ADVFW_HIERARCHICAL_MODE__)
  target_link_libraries(fw-h PRIVATE MPI::MPI_C)
endif()
