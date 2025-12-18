set(MAKEUCD_SOURCES main.c options.c)

add_executable(adv_makeUCD ${MAKEUCD_SOURCES})
target_include_directories(adv_makeUCD PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(adv_makeUCD PRIVATE fem solver fw-s adventure_io m)
