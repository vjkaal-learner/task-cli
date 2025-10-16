# Find CMocka (via pkg-config)
find_package(PkgConfig REQUIRED)
pkg_check_modules(CMOCKA REQUIRED cmocka)

file(GLOB TEST_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/test_*.c")
message(STATUS "Discovered test sources: ${TEST_SOURCES}")

foreach(test_source ${TEST_SOURCES})
  # Extract filename without extension
  get_filename_component(test_name ${test_source} NAME_WE)


  # Create executable
  add_executable(${test_name} ${test_source})

  # Link with tasks library and CMocka
  target_link_libraries(${test_name} tasks ${CMOCKA_LIBRARIES})
  target_include_directories(${test_name} PRIVATE ${CMOCKA_INCLUDE_DIRS})

  if(test_name STREQUAL "test_initializeList_mallocfails")
    message(STATUS "Discovered test: ${test_name}")
    target_link_options(${test_name} PRIVATE "-Wl,--wrap=malloc")
  endif()


  # Register with CTest
  add_test(NAME ${test_name} COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/${test_name} -v)
endforeach()