cmake_minimum_required (VERSION 3.28)

project(NaturalEngine)

add_executable(${PROJECT_NAME} main.cpp
								glad.c
								src/Backend/GLFW.h
								src/Backend/GLFW.cpp
								src/Backend/BackEnd.h
								src/Backend/BackEnd.cpp
								)

# This adds the "Extern/include" folder to the list of places to search.
target_include_directories(${PROJECT_NAME} PUBLIC "${CMAKE_SOURCE_DIR}/Extern/include")

# This adds the "Extern/lib" folder to the list of places to search.
target_link_directories(${PROJECT_NAME} PUBLIC "${CMAKE_SOURCE_DIR}/Extern/lib")

# List the actual .lib files you want to use.
target_link_libraries(${PROJECT_NAME} PUBLIC glfw3.lib freetype.lib)
