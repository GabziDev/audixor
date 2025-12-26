cmake_minimum_required(VERSION 3.16)

project(audixor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

include_directories(${PROJECT_SOURCE_DIR}/include)

file(GLOB_RECURSE SOURCES
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
)

add_executable(${PROJECT_NAME} ${SOURCES})

# binary
install(TARGETS ${PROJECT_NAME}
        RUNTIME DESTINATION bin)

# headers
install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/
        DESTINATION include)

# templates
install(DIRECTORY ${PROJECT_SOURCE_DIR}/templates
        DESTINATION share/${PROJECT_NAME}/)