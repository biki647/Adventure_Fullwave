set(FEM_SOURCES make_MESH.c tetrahedral.c make_elem.c make_elem_em.c post.c)

add_library(fem STATIC ${FEM_SOURCES})

target_include_directories(
  fem
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
  PRIVATE ${CMAKE_SOURCE_DIR}/lib/std ${CMAKE_SOURCE_DIR}/lib/mymt_aij_solver)

target_compile_definitions(fem PRIVATE ${ADVFW_OS})
target_link_libraries(fem PUBLIC adventure_io)

if(ADV_CFLAGS)
  separate_arguments(_adv_cflags NATIVE_COMMAND ${ADV_CFLAGS})
  target_compile_options(fem PRIVATE ${_adv_cflags})
endif()
