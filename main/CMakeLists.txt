include_directories(${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/lib/fem ${CMAKE_SOURCE_DIR}/lib/std)

file(GLOB MAIN_SOURCES fullwave/*.c fullwave/*.h)

add_executable(fullwave ${MAIN_SOURCES})

target_link_libraries(fullwave PUBLIC fem std hddm mymt_aij_solver MKL::MKL)
target_include_directories(fullwave PUBLIC ${CMAKE_SOURCE_DIR}/lib/hddm)
target_compile_definitions(fullwave PUBLIC ${OPERATING_SYSTEM})

if(${SOLVER_TYPE} STREQUAL "parallel")
    set_target_properties(fullwave PROPERTIES OUTPUT_NAME "adv_fullwave-p")
else()
    set_target_properties(fullwave PROPERTIES OUTPUT_NAME "adv_fullwave-s")
endif()

install(TARGETS fullwave RUNTIME DESTINATION ${CMAKE_INSTALL_PREFIX}/bin)
