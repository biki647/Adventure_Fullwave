set(CHPCH_SOURCES chpch.c)

add_executable(adv_chpch ${CHPCH_SOURCES})
target_include_directories(adv_chpch PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
# chpch depends on fem, solver and fw-s (similar to tools/makefem)
target_link_libraries(adv_chpch PRIVATE fem solver fw-s m)
