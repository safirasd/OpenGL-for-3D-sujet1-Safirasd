cmake_minimum_required(VERSION 3.5)

project(tp1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(tp1 main.cpp
    renderer.h renderer.cpp
    vertexarray.h vertexarray.cpp
    shader.h shader.cpp
    vertexbuffer.h vertexbuffer.cpp
    SimpleVertexShader.vsh SimpleFragmentShader.fsh
    object.h object.cpp
    uvbuffer.h uvbuffer.cpp
    texture.h texture.cpp

    camera.h camera.cpp
    controls.h controls.cpp
    navigationcontrols.h navigationcontrols.cpp
    fpscontrols.h fpscontrols.cpp
    aquarium.h
    aquarium.cpp poisson.cpp poisson.h
    stb_image.h
    stb_image.cpp

)

target_link_libraries(tp1 glfw GLEW libGLEW.so libGLU.so libGL.so)

include(GNUInstallDirs)
install(TARGETS tp1
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

