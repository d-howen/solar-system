cmake_minimum_required(VERSION 3.16)


include(FetchContent)


# GLFW
FetchContent_Declare(
glfw
GIT_REPOSITORY https://github.com/glfw/glfw.git
GIT_TAG 3.3.8
)
FetchContent_MakeAvailable(glfw)


# GLAD
FetchContent_Declare(
glad
GIT_REPOSITORY https://github.com/Dav1dde/glad.git
GIT_TAG v0.1.36
)
FetchContent_MakeAvailable(glad)


# Dear ImGui
FetchContent_Declare(
imgui
GIT_REPOSITORY https://github.com/ocornut/imgui.git
GIT_TAG v1.89.8
)
FetchContent_MakeAvailable(glfw glad imgui)


# Sources
file(GLOB_RECURSE SRC_FILES src/*.cpp)
file(GLOB_RECURSE INC_FILES include/*.hpp)


add_executable(${PROJECT_NAME} ${SRC_FILES} ${INC_FILES})


target_include_directories(${PROJECT_NAME} PRIVATE
${glad_SOURCE_DIR}/include
${imgui_SOURCE_DIR}
${CMAKE_CURRENT_SOURCE_DIR}/include
)


# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
glfw
glad
)


# ImGui: add a minimal integration compilation
target_sources(${PROJECT_NAME} PRIVATE
${imgui_SOURCE_DIR}/imgui.cpp
${imgui_SOURCE_DIR}/imgui_draw.cpp
${imgui_SOURCE_DIR}/imgui_tables.cpp
${imgui_SOURCE_DIR}/imgui_widgets.cpp
${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
)


target_compile_definitions(${PROJECT_NAME} PRIVATE -DIMGUI_IMPL_OPENGL_LOADER_GLAD)


target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)


# Platform specifics
if (APPLE)
find_library(COCOA Cocoa)
find_library(IOKIT IOKit)
find_library(COREVIDEO CoreVideo)
target_link_libraries(${PROJECT_NAME} PRIVATE ${COCOA} ${IOKIT} ${COREVIDEO})
endif()


# Copy shaders at build time
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders"
COMMAND ${CMAKE_COMMAND} -E copy_directory
${CMAKE_SOURCE_DIR}/shaders "$<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders"
)