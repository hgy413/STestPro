import os

def merge_source_files():
    # 设置输出文件名和扩展名过滤条件
    output_file = 'content.hpp'
    valid_extensions = ('.h', '.cpp')
    
    # 收集所有符合条件的文件路径
    file_paths = []
    for root, dirs, files in os.walk('.'):
        for file in files:
            if file.endswith(valid_extensions):
                full_path = os.path.join(root, file)
                file_paths.append(full_path)
    
    # 按路径的字母顺序排序
    file_paths.sort()
    
    # 合并文件内容
    with open(output_file, 'w', encoding='utf-8') as outfile:
        for path in file_paths:
            try:
                with open(path, 'r', encoding='utf-8') as infile:
                    outfile.write(f'/* ----- {os.path.relpath(path)} ----- */\n')
                    outfile.write(infile.read())
                    outfile.write('\n\n')  # 添加文件间隔
            except UnicodeDecodeError:
                print(f"警告: 文件 {path} 包含非UTF-8编码内容，已跳过")
            except Exception as e:
                print(f"处理 {path} 时发生错误: {str(e)}")
    
    print(f'成功合并 {len(file_paths)} 个文件到 {output_file}')

if __name__ == '__main__':
    merge_source_files()