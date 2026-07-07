set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(database_tests database_test.cpp) 

target_link_libraries(database_tests 
	PRIVATE 
		CxxServer
)

add_test(NAME DatabaseTests COMMAND database_test) 