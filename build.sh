# 清理之前的构建
rm -rf build

# 创建构建目录
mkdir -p build
cd build

# 使用 Visual Studio 2022 生成项目文件
echo "使用 Visual Studio 2022 配置项目..."
cmake .. -G "Visual Studio 17 2022" -A x64

# 构建项目 (Release 配置)
echo "构建 Release 配置..."
cmake --build . --config Release

# # 构建项目 (Debug 配置)
# echo "构建 Debug 配置..."
# cmake --build . --config Debug

# 返回根目录
cd ..

echo "构建完成！"
echo "可执行文件位置:"
echo "  Release: build/bin/Release/"
echo "  Debug: build/bin/Debug/"

# 如果需要，可以复制其他资源文件
# cp -r model build/bin/Release/
# cp -r datas/* build/bin/Release/
