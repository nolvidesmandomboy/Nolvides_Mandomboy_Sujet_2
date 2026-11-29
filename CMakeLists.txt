cmake_minimum_required(VERSION 3.5)

project(Simulateur_d_Avion LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Simulateur_d_Avion main.cpp stb_image/stb_image.h stb_image/stb_image.cpp camera.cpp camera.h
controls.cpp controls.h fpscontrols.cpp fpscontrols.h indexbuffer.cpp indexbuffer.h navigationcontrols.cpp navigationcontrols.h
object.cpp object.h pointlight.cpp pointlight.h renderer.cpp renderer.h shader.cpp shader.h texture.cpp texture.h userinterface.cpp
userinterface.h uvbuffer.cpp uvbuffer.h vertexarray.cpp vertexarray.h vertexbuffer.cpp vertexbuffer.h vertexbufferlayout.cpp vertexbufferlayout.h
imgui/backends/imgui_impl_glfw.cpp imgui/backends/imgui_impl_glfw.h imgui/backends/imgui_impl_opengl3.cpp imgui/backends/imgui_impl_opengl3.h imgui/imconfig.h imgui/imgui.cpp imgui/imgui.h imgui/imgui_demo.cpp imgui/imgui_draw.cpp imgui/imgui_internal.h imgui/imgui_tables.cpp imgui/imgui_widgets.cpp imgui/imstb_rectpack.h imgui/imstb_textedit.h imgui/imstb_truetype.h
pilotcontrols.h pilotcontrols.cpp)

target_compile_definitions(Simulateur_d_Avion PRIVATE GLM_ENABLE_EXPERIMENTAL)

#find_package( OpenGL REQUIRED )

#set( GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE )
#set( GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE )
#set( GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE )
#add_executable( Starting ${PROJECT_SOURCE_DIR}/main.cpp )
#target_include_directories(Starting PRIVATE
#    ${PROJECT_SOURCE_DIR}/GLEW/include
#)


find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)

target_link_libraries(Simulateur_d_Avion PRIVATE
    OpenGL::GL
    OpenGL::GLU
    GLEW::GLEW
    glfw
)
