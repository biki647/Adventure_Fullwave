set(MAKEFEM_SOURCES main.c options.c)

add_executable(adv_makefem ${MAKEFEM_SOURCES})
target_include_directories(adv_makefem PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(adv_makefem PRIVATE fw-s adventure_io m)
