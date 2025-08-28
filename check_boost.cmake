# 简化的 Boost 库检查脚本

function(check_boost_installation boost_root)
    message(STATUS "=== 检查 Boost 安装 ===")
    message(STATUS "检查路径: ${boost_root}")
    
    # 检查主目录
    if(NOT EXISTS "${boost_root}")
        message(FATAL_ERROR "❌ Boost 根目录不存在: ${boost_root}")
        return()
    endif()
    
    # 检查头文件
    if(EXISTS "${boost_root}/boost")
        message(STATUS "✓ 头文件目录存在")
    else()
        message(WARNING "⚠️  未找到头文件目录: ${boost_root}/boost")
    endif()
    
    # 检查库文件目录
    set(lib_found FALSE)
    if(EXISTS "${boost_root}/stage/lib")
        message(STATUS "✓ 库目录: stage/lib")
        file(GLOB lib_files "${boost_root}/stage/lib/*.lib")
        list(LENGTH lib_files lib_count)
        if(lib_count GREATER 0)
            message(STATUS "  找到 ${lib_count} 个库文件")
            set(lib_found TRUE)
        endif()
    elseif(EXISTS "${boost_root}/lib")
        message(STATUS "✓ 库目录: lib")
        file(GLOB lib_files "${boost_root}/lib/*.lib")
        list(LENGTH lib_files lib_count)
        if(lib_count GREATER 0)
            message(STATUS "  找到 ${lib_count} 个库文件")
            set(lib_found TRUE)
        endif()
    endif()
    
    if(NOT lib_found)
        message(WARNING "⚠️  未找到编译好的库文件")
        message(STATUS "建议运行: .\\bootstrap.bat && .\\b2")
    endif()
    
    # 检查版本
    if(EXISTS "${boost_root}/boost/version.hpp")
        file(READ "${boost_root}/boost/version.hpp" version_content)
        string(REGEX MATCH "BOOST_VERSION ([0-9]+)" _ "${version_content}")
        if(CMAKE_MATCH_1)
            math(EXPR major "${CMAKE_MATCH_1} / 100000")
            math(EXPR minor "(${CMAKE_MATCH_1} / 100) % 1000")
            math(EXPR patch "${CMAKE_MATCH_1} % 100")
            message(STATUS "✓ Boost 版本: ${major}.${minor}.${patch}")
        endif()
    endif()
    
    message(STATUS "=== 检查完成 ===")
endfunction()

# 独立运行时执行检查
if(CMAKE_SCRIPT_MODE_FILE)
    check_boost_installation("E:/Face/3rdparty/boost_1_89_0")
endif()
