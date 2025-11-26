cmake_minimum_required(VERSION 3.16)​

project(OpenGLApp LANGUAGES CXX)​

​

set(CMAKE_CXX_STANDARD 17)​

set(CMAKE_CXX_STANDARD_REQUIRED ON)​

​

# Directorios relativos​

set(INCLUDE_DIR include)​

set(SRC_DIR src)​

set(EXTERNAL_DIR external)​

​

# Forzar que la build se genere en /build​

if (CMAKE_BINARY_DIR STREQUAL CMAKE_SOURCE_DIR)​

    message(FATAL_ERROR "No compiles en la raíz. Usa: cmake -S . -B build")​

endif()​

​

# Salidas organizadas dentro de build​

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)​

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)​

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)​

​

# ======================​

# GLFW​

# ======================​

add_subdirectory(${EXTERNAL_DIR}/glfw)​

​

# ======================​

# GLAD​

# ======================​

add_library(glad ${EXTERNAL_DIR}/glad/src/glad.c)​

target_include_directories(glad PUBLIC ${EXTERNAL_DIR}/glad/include)​

​

# ======================​

# Archivos del proyecto​

# ======================​

file(GLOB PROJECT_SOURCES​

    ${SRC_DIR}/*.cpp​

)​

​

file(GLOB PROJECT_HEADERS​

    ${INCLUDE_DIR}/*.h​

)​

​

add_executable(${PROJECT_NAME}​

    ${PROJECT_SOURCES}​

    ${PROJECT_HEADERS}​

)​

​

# Mostrar .h y .cpp en la solución de Visual Studio​

source_group("Source Files" FILES ${PROJECT_SOURCES})​

source_group("Header Files" FILES ${PROJECT_HEADERS})​

​

# ======================​

# Includes​

# ======================​

target_include_directories(${PROJECT_NAME} PUBLIC​

    ${INCLUDE_DIR}​

    ${EXTERNAL_DIR}/glad/include​

    ${EXTERNAL_DIR}/glfw/include​

    ${EXTERNAL_DIR}/glm​

)​

​

# ======================​

# Links​

# ======================​

target_link_libraries(${PROJECT_NAME}​

    PRIVATE glad glfw​

)​