function(setup_test test_file)
  file(GLOB source ${test_file}.cpp)
  add_library(test_file SHARED ${source})
endfunction()

include_directories(.)

# build unit test libraries
file(GLOB files "*_test.cpp")
foreach(file ${files})
  get_filename_component(basename "${file}" NAME_WE)
  list(APPEND tests "${basename}")
  setup_test(${basename})
endforeach()

# binary
add_executable(run_tests UnitTest.cpp)
set_target_properties(run_tests PROPERTIES OUTPUT_NAME run_tests)
add_test(NAME unittests COMMAND run_tests)

# target_link_libraries(run_tests PRIVATE ${tests})

