# set minimum cmake version
IF (MSVC)
cmake_minimum_required(VERSION 4.2 FATAL_ERROR)
ELSE ()
cmake_minimum_required(VERSION 3.30 FATAL_ERROR)
ENDIF ()

# project name and language
project (ex619_neuronal_net_001_prj  LANGUAGES CXX)


IF (MSVC)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
ELSE()
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
ENDIF()


IF (MSVC)
	# Activate C++ exception handling 
	IF (NOT CMAKE_CXX_FLAGS MATCHES "/EHsc") 
		SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /EHsc")
	ENDIF ()
ELSE ()
	if(CMAKE_BUILD_TYPE STREQUAL "")
		# Build type is not set e.g., command was "cmake .."
		message(STATUS " Build type unspecified, set to Release")
		set(CMAKE_BUILD_TYPE Release)
	else()
		message(STATUS " Build type specified as '${CMAKE_BUILD_TYPE}'")
	endif()

	SET( CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} -O3 -Wall -Wextra -Wnull-dereference")

	if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
		SET(GCC_STD_CPP_CONCEPTS_COMPILE_FLAGS "-fconcepts")
		SET( CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} ${GCC_STD_CPP_CONCEPTS_COMPILE_FLAGS}")
	endif()

	SET(GCC_STD_CPP_PERMISIV_COMPILE_FLAGS "-fpermissive")
	SET( CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} ${GCC_STD_CPP_PERMISIV_COMPILE_FLAGS}")
ENDIF () 

set(INCLUDE_DIRS "test/inc" "lib/inc")

include_directories(${INCLUDE_DIRS})

#------------------------------------------------------------------------------
# add the executable 001
#------------------------------------------------------------------------------

if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
	add_executable(ex619_neuronal_net_ex
		main/main_01_clang.cpp
	)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	# using GCC
	add_executable(ex619_neuronal_net_ex
		main/main_01_gcc.cpp	
	)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
	# using Visual Studio C++
	add_executable(ex619_neuronal_net_ex
		main/main_01_msvc.cpp	

		test/inc/log_network_parameters.h
		test/inc/test_neuronal_net.h
		test/src/log_network_parameters.cpp
		test/src/test_neuronal_net.cpp
	)
endif()
