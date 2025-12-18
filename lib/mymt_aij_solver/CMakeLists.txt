set(SOLVER_SOURCES mymt_aij_rs.c mymt_aij_ra.c mymt_aij_cs.c mymt_aij_ca.c
                   advlas_skyline_c.c)

add_library(solver STATIC ${SOLVER_SOURCES})

target_include_directories(
  solver
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
  PRIVATE ${CMAKE_SOURCE_DIR}/lib/std)

target_compile_definitions(solver PRIVATE ${ADVFW_OS})
target_link_libraries(solver PUBLIC adventure_io)

if(ADV_CFLAGS)
  separate_arguments(_adv_cflags NATIVE_COMMAND ${ADV_CFLAGS})
  target_compile_options(solver PRIVATE ${_adv_cflags})
endif()
