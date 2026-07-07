set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable CTest framework
enable_testing()

# Find all .cpp files in the current directory
file(GLOB TEST_FILES "*.cpp")

# Loop through every file found
foreach(SOURCE_FILE ${TEST_FILES})
    
    # Get the file name without the .cpp extension
    get_filename_component(TEST_NAME ${SOURCE_FILE} NAME_WE)
    
    # Define the executable
    add_executable(${TEST_NAME} ${SOURCE_FILE})
    
    # Link your library
    target_link_libraries(${TEST_NAME} PRIVATE CxxServer)
    
    # Register the test
    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})

endforeach()
