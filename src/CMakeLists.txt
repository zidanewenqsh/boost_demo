# 包含 Boost 检查脚本
include(${CMAKE_SOURCE_DIR}/check_boost.cmake)

# 执行 Boost 安装检查
check_boost_installation("${BOOST_ROOT}")

# 手动设置 Boost 库路径（解决版本兼容性问题）
set(Boost_INCLUDE_DIRS "${BOOST_ROOT}")
set(Boost_LIBRARY_DIRS "${BOOST_ROOT}/stage/lib")

# 手动查找所需的 Boost 库 (Release 版本, x64)
find_library(Boost_FILESYSTEM_LIBRARY 
    NAMES boost_filesystem-vc143-mt-x64-1_89 libboost_filesystem-vc143-mt-x64-1_89
    PATHS ${Boost_LIBRARY_DIRS}
    NO_DEFAULT_PATH)

find_library(Boost_THREAD_LIBRARY 
    NAMES boost_thread-vc143-mt-x64-1_89 libboost_thread-vc143-mt-x64-1_89
    PATHS ${Boost_LIBRARY_DIRS}
    NO_DEFAULT_PATH)

find_library(Boost_REGEX_LIBRARY 
    NAMES boost_regex-vc143-mt-x64-1_89 libboost_regex-vc143-mt-x64-1_89
    PATHS ${Boost_LIBRARY_DIRS}
    NO_DEFAULT_PATH)

find_library(Boost_CHRONO_LIBRARY 
    NAMES boost_chrono-vc143-mt-x64-1_89 libboost_chrono-vc143-mt-x64-1_89
    PATHS ${Boost_LIBRARY_DIRS}
    NO_DEFAULT_PATH)

# 注意：在 Boost 1.89 中，system 库已经是 header-only，不需要链接

# 检查是否找到所有库
set(REQUIRED_LIBS Boost_FILESYSTEM_LIBRARY Boost_THREAD_LIBRARY Boost_REGEX_LIBRARY Boost_CHRONO_LIBRARY)
foreach(lib ${REQUIRED_LIBS})
    if(NOT ${lib})
        message(FATAL_ERROR "未找到 ${lib}")
    else()
        message(STATUS "找到: ${lib} = ${${lib}}")
    endif()
endforeach()

# 设置 Boost 库列表 (不包含 system，因为它是 header-only)
set(Boost_LIBRARIES 
    ${Boost_FILESYSTEM_LIBRARY}
    ${Boost_THREAD_LIBRARY}
    ${Boost_REGEX_LIBRARY}
    ${Boost_CHRONO_LIBRARY}
)

message(STATUS "✓ 成功配置 Boost 库")
message(STATUS "  包含目录: ${Boost_INCLUDE_DIRS}")
message(STATUS "  库目录: ${Boost_LIBRARY_DIRS}")
message(STATUS "  库文件: ${Boost_LIBRARIES}")

# 示例程序列表
set(EXAMPLES
    example1_filesystem
    example2_thread
    example3_regex
    example4_asio
    example5_algorithm
)

# 为每个示例创建可执行文件
foreach(EXAMPLE ${EXAMPLES})
    add_executable(${EXAMPLE} ${EXAMPLE}.cpp)
    
    # 链接 Boost 库
    target_link_libraries(${EXAMPLE} ${Boost_LIBRARIES})
    
    # 设置编译属性
    target_include_directories(${EXAMPLE} PRIVATE ${Boost_INCLUDE_DIRS})
    
    # Windows 特定设置
    if(WIN32)
        target_compile_definitions(${EXAMPLE} PRIVATE 
            _WIN32_WINNT=0x0601
            WIN32_LEAN_AND_MEAN
            BOOST_ALL_NO_LIB
        )
        
        # asio示例需要网络库
        if(${EXAMPLE} STREQUAL "example4_asio")
            target_link_libraries(${EXAMPLE} ws2_32 wsock32)
        endif()
    endif()
endforeach()

# 一次性复制所有需要的Boost DLL到输出目录
set(boost_dll_dir "${BOOST_ROOT}/stage/lib")
if(EXISTS "${boost_dll_dir}")
    # 定义工程实际使用的Boost组件
    set(required_boost_components filesystem thread regex chrono)
    
    foreach(component ${required_boost_components})
        # 查找对应的DLL文件
        file(GLOB component_dlls 
            "${boost_dll_dir}/boost_${component}-vc143-mt-*.dll"
            "${boost_dll_dir}/libboost_${component}-vc143-mt-*.dll"
        )
        
        foreach(dll_file ${component_dlls})
            get_filename_component(dll_name ${dll_file} NAME)
            # 只为第一个示例程序添加复制命令（所有程序共享同一输出目录）
            add_custom_command(TARGET example1_filesystem POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${dll_file}"
                "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>"
                COMMENT "复制 Boost DLL: ${dll_name}")
            message(STATUS "配置复制 Boost DLL: ${dll_name}")
        endforeach()
    endforeach()
    
    message(STATUS "✓ Boost DLL将复制到: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
else()
    message(STATUS "Boost DLL目录不存在，使用静态库链接")
endif()

# 说明
message(STATUS "注意: system库在Boost 1.89中是header-only，无需DLL")
message(STATUS "所有可执行文件共享同一输出目录，DLL只需复制一次")
