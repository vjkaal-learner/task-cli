add_library(tasks STATIC task.c list.c)
target_include_directories(tasks PUBLIC ${CMAKE_SOURCE_DIR}/inc)
