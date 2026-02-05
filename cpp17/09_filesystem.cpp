/**
 * ============================================================================
 * std::filesystem [C++17]
 * ============================================================================
 * 使用场景：文件和目录操作
 * 优势：跨平台，类型安全，功能完整
 *
 * 编译：g++ -std=c++17 09_filesystem.cpp -o demo
 * 注意：某些编译器可能需要链接 -lstdc++fs
 * ============================================================================
 */

#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

// 辅助函数：安全打印路径
void print_path_info(const fs::path& p) {
    std::cout << "完整路径: " << p << "\n";
    std::cout << "  root_name:      " << p.root_name() << "\n";
    std::cout << "  root_directory: " << p.root_directory() << "\n";
    std::cout << "  root_path:      " << p.root_path() << "\n";
    std::cout << "  relative_path:  " << p.relative_path() << "\n";
    std::cout << "  parent_path:    " << p.parent_path() << "\n";
    std::cout << "  filename:       " << p.filename() << "\n";
    std::cout << "  stem:           " << p.stem() << "\n";
    std::cout << "  extension:      " << p.extension() << "\n";
}

// 辅助函数：格式化文件大小
std::string format_size(uintmax_t size) {
    const char* units[] = {"B", "KB", "MB", "GB", "TB"};
    int unit_index = 0;
    double dsize = static_cast<double>(size);

    while (dsize >= 1024.0 && unit_index < 4) {
        dsize /= 1024.0;
        unit_index++;
    }

    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%.2f %s", dsize, units[unit_index]);
    return buffer;
}

int main() {
    std::cout << "=== std::filesystem [C++17] ===\n\n";

    // =========================================================================
    // 示例1：路径操作
    // =========================================================================
    std::cout << "--- 示例1：路径操作 ---\n";

    // 创建路径
    fs::path p1 = "/home/user/documents/file.txt";
    fs::path p2 = "relative/path/to/file.txt";

    // 路径拼接（使用 / 运算符）
    fs::path base = "/home/user";
    fs::path full = base / "documents" / "file.txt";
    std::cout << "拼接路径: " << full << "\n";

    // 路径组成部分
    print_path_info(p1);

    // 路径转换
    std::cout << "\n路径转换:\n";
    std::cout << "  string(): " << p1.string() << "\n";
    std::cout << "  generic_string(): " << p1.generic_string() << "\n";

    // =========================================================================
    // 示例2：当前目录操作
    // =========================================================================
    std::cout << "\n--- 示例2：当前目录 ---\n";

    fs::path current = fs::current_path();
    std::cout << "当前目录: " << current << "\n";

    // 临时目录
    fs::path temp = fs::temp_directory_path();
    std::cout << "临时目录: " << temp << "\n";

    // =========================================================================
    // 示例3：文件/目录检查
    // =========================================================================
    std::cout << "\n--- 示例3：存在性检查 ---\n";

    std::cout << std::boolalpha;
    std::cout << "当前目录存在: " << fs::exists(current) << "\n";
    std::cout << "是目录: " << fs::is_directory(current) << "\n";
    std::cout << "是普通文件: " << fs::is_regular_file(current) << "\n";
    std::cout << "是符号链接: " << fs::is_symlink(current) << "\n";
    std::cout << "是空: " << fs::is_empty(current) << "\n";

    // =========================================================================
    // 示例4：遍历目录
    // =========================================================================
    std::cout << "\n--- 示例4：遍历目录 ---\n";

    std::cout << "当前目录内容（前10个）:\n";
    int count = 0;
    for (const auto& entry : fs::directory_iterator(current)) {
        if (++count > 10) {
            std::cout << "  ... (还有更多)\n";
            break;
        }

        std::cout << "  ";
        if (entry.is_directory()) {
            std::cout << "[DIR]  ";
        } else if (entry.is_regular_file()) {
            std::cout << "[FILE] ";
        } else if (entry.is_symlink()) {
            std::cout << "[LINK] ";
        } else {
            std::cout << "[????] ";
        }

        std::cout << entry.path().filename().string();

        if (entry.is_regular_file()) {
            std::cout << " (" << format_size(entry.file_size()) << ")";
        }
        std::cout << "\n";
    }

    // =========================================================================
    // 示例5：递归遍历
    // =========================================================================
    std::cout << "\n--- 示例5：递归遍历 ---\n";

    // 只计数，不打印全部
    size_t dir_count = 0, file_count = 0;
    uintmax_t total_size = 0;

    // 使用 recursive_directory_iterator
    for (const auto& entry : fs::recursive_directory_iterator(current,
            fs::directory_options::skip_permission_denied)) {
        if (entry.is_directory()) {
            dir_count++;
        } else if (entry.is_regular_file()) {
            file_count++;
            total_size += entry.file_size();
        }

        // 避免遍历太多
        if (dir_count + file_count > 1000) {
            std::cout << "（遍历超过1000项，停止）\n";
            break;
        }
    }

    std::cout << "统计: " << dir_count << " 个目录, "
              << file_count << " 个文件, 总大小 "
              << format_size(total_size) << "\n";

    // =========================================================================
    // 示例6：文件操作（演示 API，不实际执行）
    // =========================================================================
    std::cout << "\n--- 示例6：文件操作 API ---\n";

    std::cout << "创建目录:\n";
    std::cout << "  fs::create_directory(path)      // 创建单级目录\n";
    std::cout << "  fs::create_directories(path)    // 递归创建\n";

    std::cout << "\n复制:\n";
    std::cout << "  fs::copy(src, dst)              // 复制文件/目录\n";
    std::cout << "  fs::copy_file(src, dst)         // 仅复制文件\n";
    std::cout << "  fs::copy_file(src, dst, opt)    // 带选项（覆盖等）\n";

    std::cout << "\n删除:\n";
    std::cout << "  fs::remove(path)                // 删除文件或空目录\n";
    std::cout << "  fs::remove_all(path)            // 递归删除\n";

    std::cout << "\n重命名/移动:\n";
    std::cout << "  fs::rename(old, new)            // 重命名或移动\n";

    std::cout << "\n其他:\n";
    std::cout << "  fs::file_size(path)             // 获取文件大小\n";
    std::cout << "  fs::last_write_time(path)       // 最后修改时间\n";
    std::cout << "  fs::permissions(path, perms)    // 修改权限\n";
    std::cout << "  fs::space(path)                 // 磁盘空间信息\n";

    // =========================================================================
    // 示例7：磁盘空间
    // =========================================================================
    std::cout << "\n--- 示例7：磁盘空间 ---\n";

    fs::space_info si = fs::space(current);
    std::cout << "容量:   " << format_size(si.capacity) << "\n";
    std::cout << "空闲:   " << format_size(si.free) << "\n";
    std::cout << "可用:   " << format_size(si.available) << "\n";

    // =========================================================================
    // 示例8：路径比较和操作
    // =========================================================================
    std::cout << "\n--- 示例8：路径比较 ---\n";

    fs::path a = "/home/user/../user/./documents";
    fs::path b = "/home/user/documents";

    std::cout << "a: " << a << "\n";
    std::cout << "b: " << b << "\n";
    std::cout << "a == b: " << (a == b) << "\n";

    // 规范化路径
    // 注意：canonical 要求路径存在
    // fs::path canonical_a = fs::canonical(a);

    // weakly_canonical 不要求路径存在
    fs::path weakly = fs::weakly_canonical(a);
    std::cout << "weakly_canonical(a): " << weakly << "\n";

    // 相对路径
    fs::path from = "/home/user/documents";
    fs::path to = "/home/user/downloads/file.txt";
    fs::path rel = fs::relative(to, from);
    std::cout << "relative(to, from): " << rel << "\n";

    // =========================================================================
    // 示例9：错误处理
    // =========================================================================
    std::cout << "\n--- 示例9：错误处理 ---\n";

    // 方式1：异常
    try {
        fs::file_size("/nonexistent/file.txt");
    } catch (const fs::filesystem_error& e) {
        std::cout << "异常: " << e.what() << "\n";
        std::cout << "  path1: " << e.path1() << "\n";
        std::cout << "  code:  " << e.code().message() << "\n";
    }

    // 方式2：error_code（不抛异常）
    std::error_code ec;
    auto size = fs::file_size("/nonexistent/file.txt", ec);
    if (ec) {
        std::cout << "错误: " << ec.message() << "\n";
    }

    return 0;
}

/*
 * 总结：
 *
 * 1. 路径类 (fs::path)：
 *    - / 运算符拼接路径
 *    - filename(), stem(), extension() 获取部分
 *    - string(), generic_string() 转换为字符串
 *
 * 2. 状态查询：
 *    fs::exists()
 *    fs::is_directory()
 *    fs::is_regular_file()
 *    fs::is_symlink()
 *    fs::is_empty()
 *    fs::file_size()
 *    fs::last_write_time()
 *
 * 3. 目录遍历：
 *    fs::directory_iterator        // 单层
 *    fs::recursive_directory_iterator  // 递归
 *
 * 4. 文件操作：
 *    fs::create_directory()
 *    fs::create_directories()
 *    fs::copy()
 *    fs::copy_file()
 *    fs::remove()
 *    fs::remove_all()
 *    fs::rename()
 *
 * 5. 路径操作：
 *    fs::current_path()
 *    fs::temp_directory_path()
 *    fs::canonical()
 *    fs::weakly_canonical()
 *    fs::relative()
 *    fs::absolute()
 *
 * 6. 错误处理：
 *    - 抛异常（默认）
 *    - 传入 error_code 参数（不抛异常）
 */
