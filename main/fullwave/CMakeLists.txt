set(FULLWAVE_SOURCES
  main.c
  options.c
  fullwave.c
)

function(add_fullwave_exe exe_name hddm_target fw_target mode_define)
  add_executable(${exe_name} ${FULLWAVE_SOURCES})
  target_include_directories(${exe_name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
  target_compile_definitions(${exe_name} PRIVATE ${ADVFW_OS} ${mode_define})
  target_link_libraries(${exe_name}
    PRIVATE
      ${hddm_target}
      fem
      solver
      ${fw_target}
      adventure_io
      m
  )
endfunction()

if(BUILD_SINGLE)
  add_fullwave_exe(adv_fullwave-s hddm-s fw-s __ADVFW_SINGLE_MODE__)
endif()

if(BUILD_PARALLEL OR BUILD_HIERARCHICAL)
  find_package(MPI REQUIRED COMPONENTS C)
endif()

if(BUILD_PARALLEL)
  add_fullwave_exe(adv_fullwave-p hddm-p fw-p __ADVFW_PARALLEL_MODE__)
  target_link_libraries(adv_fullwave-p PRIVATE MPI::MPI_C)
endif()

if(BUILD_HIERARCHICAL)
  add_fullwave_exe(adv_fullwave-h hddm-h fw-h __ADVFW_HIERARCHICAL_MODE__)
  target_link_libraries(adv_fullwave-h PRIVATE MPI::MPI_C)
endif()

