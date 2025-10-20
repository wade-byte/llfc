cmake_minimum_required(VERSION 3.16)

# -------------------------------
# 项目信息与基础配置
# -------------------------------
project(llfc VERSION 0.1 LANGUAGES CXX)

# C++标准配置
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# -------------------------------
# Qt6 依赖配置
# -------------------------------
find_package(Qt6 REQUIRED COMPONENTS Widgets StateMachine)

# 启用Qt自动处理（推荐使用，简化配置）
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# -------------------------------
# 项目文件收集
# -------------------------------
set(SRC_ROOT ${CMAKE_SOURCE_DIR}/src)
set(RES_DIR ${CMAKE_SOURCE_DIR}/sources)

# 主程序入口
set(MAIN_SOURCES ${SRC_ROOT}/main.cpp)

# 核心模块
set(CORE_SOURCES
    ${SRC_ROOT}/core/signalbus.cpp
    ${SRC_ROOT}/core/windowmanager.cpp
)
set(CORE_HEADERS
    ${SRC_ROOT}/core/signalbus.h
    ${SRC_ROOT}/core/windowmanager.h
    ${SRC_ROOT}/core/windowstate.h
)

# UI模块 - 按功能分组
set(LOGIN_SOURCES
    ${SRC_ROOT}/ui/login/LoginWindow.cpp
)
set(LOGIN_HEADERS
    ${SRC_ROOT}/ui/login/LoginWindow.h
)

set(REGISTER_SOURCES
    ${SRC_ROOT}/ui/register/RegisterWindow.cpp
)
set(REGISTER_HEADERS
    ${SRC_ROOT}/ui/register/RegisterWindow.h
)

set(FORGOT_SOURCES
    ${SRC_ROOT}/ui/forgot/ForgotPasswordWindow.cpp
)
set(FORGOT_HEADERS
    ${SRC_ROOT}/ui/forgot/ForgotPasswordWindow.h
)

set(MAIN_UI_SOURCES
    ${SRC_ROOT}/ui/main/MainWindow.cpp
)
set(MAIN_UI_HEADERS
    ${SRC_ROOT}/ui/main/MainWindow.h
)

set(SERVICE_SOURCES
    ${SRC_ROOT}/service/vaildator.cpp
    ${SRC_ROOT}/service/errorshowdecorator.cpp
)
set(SERVICE_HEADERS
    ${SRC_ROOT}/service/validator.h
    ${SRC_ROOT}/service/errorshowdecorator.h
)


# 资源文件
set(RESOURCE_FILES ${RES_DIR}/image.qrc)

# -------------------------------
# 创建可执行目标
# -------------------------------
add_executable(${PROJECT_NAME}
    ${MAIN_SOURCES}
)

# 使用 target_sources() 显式地将源文件和头文件添加到目标中
target_sources(${PROJECT_NAME} PRIVATE
    ${CORE_SOURCES} ${CORE_HEADERS}
    ${LOGIN_SOURCES} ${LOGIN_HEADERS}
    ${REGISTER_SOURCES} ${REGISTER_HEADERS}
    ${FORGOT_SOURCES} ${FORGOT_HEADERS}
    ${MAIN_UI_SOURCES} ${MAIN_UI_HEADERS}
    ${SERVICE_SOURCES} ${SERVICE_HEADERS}
    ${RESOURCE_FILES}
)

# -------------------------------
# 包含目录配置
# -------------------------------
target_include_directories(${PROJECT_NAME} PRIVATE
    ${SRC_ROOT}
    ${SRC_ROOT}/core
    ${SRC_ROOT}/service
    ${SRC_ROOT}/ui
    ${SRC_ROOT}/ui/login
    ${SRC_ROOT}/ui/register
    ${SRC_ROOT}/ui/forgot
    ${SRC_ROOT}/ui/main
)

# -------------------------------
# Qt库链接
# -------------------------------
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Widgets
    Qt6::StateMachine
)

# -------------------------------
# 平台特定配置
# -------------------------------
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE  # 隐藏控制台窗口
    )
endif()

if(APPLE)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE TRUE     # macOS应用包格式
    )
endif()

# -------------------------------
# 输出目录配置
# -------------------------------
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)

# -------------------------------
# 安装配置（可选）
# -------------------------------
if(NOT SKIP_INSTALL_RULES)
    install(TARGETS ${PROJECT_NAME}
        RUNTIME DESTINATION bin
        BUNDLE  DESTINATION .
    )
endif()

# -------------------------------
# 编译特性配置
# -------------------------------
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${PROJECT_NAME} PRIVATE DEBUG=1)
    message(STATUS "构建类型: Debug")
else()
    target_compile_definitions(${PROJECT_NAME} PRIVATE NDEBUG=1)
    message(STATUS "构建类型: Release")
endif()
