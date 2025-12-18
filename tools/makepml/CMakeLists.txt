set(MAKEPML_SOURCES
    pml.c
    common.c
    io.c
    setup.c
    elem_vertex.c
    elem_edge.c
    elem_face.c)

add_executable(adv_makepml ${MAKEPML_SOURCES})
target_include_directories(adv_makepml PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(adv_makepml PRIVATE m)
