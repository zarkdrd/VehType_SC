#!/bin/bash

# 设置目标目录
DIR="."

# 进入目标目录
cd $DIR

# 生成指定文件名的软连接
for file in *.so.*; do
    # 提取文件名（去除版本号后缀）
    link_name=$(echo $file | sed 's/\.[0-9]*$//')
    
    # 创建软连接
    #ln -s "$DIR/$file" "$link_name"
    ln -s "$file" "$link_name"
done