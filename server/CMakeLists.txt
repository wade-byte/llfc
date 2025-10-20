cmake_minimum_required(VERSION 3.20)
project(llfc_server)

# 设置 C++ 标准为 C++17，并要求此标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------
# 重要：指定 Boost 库的查找路径
# ---------------------------------------------------------------
set(CMAKE_PREFIX_PATH "E:/boost")

# root
set(SRC_ROOT ${CMAKE_SOURCE_DIR}/src)
# 主程序入口
set(MAIN_SOURCES ${SRC_ROOT}/main.cpp)


# gateserver 模块
set(GATE_SERVER_SOURCES ${SRC_ROOT}/gateserver/gateserver.cpp)
set(GATE_SERVER_HEADERS ${SRC_ROOT}/gateserver/gateserver.hpp)

# singleton
set(SINGLETON_HEADERS ${SRC_ROOT}/singleton/singleton.hpp)


# -------------------------------
# 创建可执行目标
# -------------------------------
add_executable(${PROJECT_NAME}
    ${MAIN_SOURCES}
)

# 添加包含目录
target_include_directories(${PROJECT_NAME} PRIVATE
    ${SRC_ROOT}/singleton
    ${SRC_ROOT}/gateserver
)  

# 添加源
target_sources(${PROJECT_NAME} PRIVATE
    ${GATE_SERVER_SOURCES} ${GATE_SERVER_HEADERS}
    ${SINGLETON_HEADERS}
)

# ---------------------------------------------------------------
# 查找 Boost 库
# ---------------------------------------------------------------
find_package(Boost 1.89.0 REQUIRED COMPONENTS filesystem)

# ---------------------------------------------------------------
# 链接 Boost 库
# ---------------------------------------------------------------
target_link_libraries(${PROJECT_NAME} Boost::filesystem)

