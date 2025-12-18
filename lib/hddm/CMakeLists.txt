set(HDDM_COMMON_SOURCES make_PartMesh.c hddm_solver_rs.c hddm_solver_cs.c
                        set_hddm_func.c advlas_skyline.c)

function(add_hddm_variant target_name mode_define extra_src)
  add_library(${target_name} STATIC ${HDDM_COMMON_SOURCES} ${extra_src})
  target_include_directories(
    ${target_name}
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
    PRIVATE ${CMAKE_SOURCE_DIR}/lib/std ${CMAKE_SOURCE_DIR}/lib/mymt_aij_solver
            ${CMAKE_SOURCE_DIR}/lib/fem)
  target_compile_definitions(${target_name} PRIVATE ${ADVFW_OS} ${mode_define})
  target_link_libraries(${target_name} PUBLIC adventure_io)
  if(ADV_CFLAGS)
    separate_arguments(_adv_cflags NATIVE_COMMAND ${ADV_CFLAGS})
    target_compile_options(${target_name} PRIVATE ${_adv_cflags})
  endif()
endfunction()

if(BUILD_SINGLE)
  add_hddm_variant(hddm-s __ADVFW_SINGLE_MODE__ make_PartMesh_s.c)
endif()

if(BUILD_PARALLEL OR BUILD_HIERARCHICAL)
  find_package(MPI REQUIRED COMPONENTS C)
endif()

if(BUILD_PARALLEL)
  add_hddm_variant(hddm-p __ADVFW_PARALLEL_MODE__ make_PartMesh_p.c)
  target_link_libraries(hddm-p PRIVATE MPI::MPI_C)
endif()

if(BUILD_HIERARCHICAL)
  add_hddm_variant(hddm-h __ADVFW_HIERARCHICAL_MODE__ make_PartMesh_h.c)
  target_link_libraries(hddm-h PRIVATE MPI::MPI_C)
endif()
