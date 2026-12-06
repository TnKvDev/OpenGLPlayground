cmake_minimum_required(VERSION 3.20)
project(OpenglPlayground)
 
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_FLAGS "-g")

# glad
file(GLOB GLAD_SOURCE
		"src/glad.c"
)

# ufbx
file(GLOB UFBX_SOURCE
	"src/ufbx.c"
)
 
# Source files
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")

list(APPEND SOURCES ${GLAD_SOURCE} ${UFBX_SOURCE})
add_executable(${PROJECT_NAME} ${SOURCES})
 
# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    include
    Libs/include
    Libs/include/glad
    Libs/include/GLFW
    Libs/include/glm
    Libs/include/KHR
    Libs/include/stb
    Libs/include/tiny_object_loader
)
 
# Find needed dependency
find_package(OpenGL REQUIRED)
 
# Link libraries 
target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    OpenGL::GL
    dl
    pthread
)
