/**
 * ============================================================================
 * std::string_view [C++17]
 * ============================================================================
 * 使用场景：只读字符串引用，避免不必要的拷贝
 * 优势：零拷贝，高性能，可统一处理各种字符串类型
 *
 * 编译：g++ -std=c++17 05_string_view.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <string>
#include <string_view>
#include <vector>

// ============================================================================
// 旧写法 vs 新写法
// ============================================================================

// 【旧写法】接受 const string&
// 问题：如果传 char*，会创建临时 string 对象
void print_old(const std::string& s) {
    std::cout << s;
}

// 【新写法】使用 string_view
// 优点：对任何字符串类型都是零拷贝
void print_new(std::string_view sv) {
    std::cout << sv;
}

// ============================================================================
// 实用函数示例
// ============================================================================

// 统计单词数量
size_t count_words(std::string_view text) {
    size_t count = 0;
    bool in_word = false;

    for (char c : text) {
        if (c == ' ' || c == '\t' || c == '\n') {
            in_word = false;
        } else if (!in_word) {
            in_word = true;
            count++;
        }
    }
    return count;
}

// 去除首尾空白（返回 string_view，零拷贝）
std::string_view trim(std::string_view sv) {
    while (!sv.empty() && (sv.front() == ' ' || sv.front() == '\t')) {
        sv.remove_prefix(1);
    }
    while (!sv.empty() && (sv.back() == ' ' || sv.back() == '\t')) {
        sv.remove_suffix(1);
    }
    return sv;
}

// 检查是否以某前缀开头
bool starts_with(std::string_view str, std::string_view prefix) {
    return str.size() >= prefix.size() &&
           str.substr(0, prefix.size()) == prefix;
}

// 检查是否以某后缀结尾
bool ends_with(std::string_view str, std::string_view suffix) {
    return str.size() >= suffix.size() &&
           str.substr(str.size() - suffix.size()) == suffix;
}

// 分割字符串（返回 vector<string_view>，零拷贝）
std::vector<std::string_view> split(std::string_view str, char delim) {
    std::vector<std::string_view> result;
    size_t start = 0;

    for (size_t i = 0; i < str.size(); ++i) {
        if (str[i] == delim) {
            if (i > start) {
                result.push_back(str.substr(start, i - start));
            }
            start = i + 1;
        }
    }
    if (start < str.size()) {
        result.push_back(str.substr(start));
    }
    return result;
}

int main() {
    std::cout << "=== std::string_view [C++17] ===\n\n";

    // =========================================================================
    // 示例1：创建 string_view
    // =========================================================================
    std::cout << "--- 示例1：创建方式 ---\n";

    // 从各种来源创建（全部零拷贝）
    std::string str = "Hello from std::string";
    const char* cstr = "Hello from C-string";
    const char arr[] = "Hello from char array";

    std::string_view sv1 = str;    // 从 std::string
    std::string_view sv2 = cstr;   // 从 const char*
    std::string_view sv3 = arr;    // 从 char 数组
    std::string_view sv4 = "Hello from literal";  // 从字面量

    std::cout << "sv1: " << sv1 << "\n";
    std::cout << "sv2: " << sv2 << "\n";
    std::cout << "sv3: " << sv3 << "\n";
    std::cout << "sv4: " << sv4 << "\n";

    // 使用字面量后缀
    using namespace std::string_view_literals;
    auto sv5 = "Hello"sv;  // std::string_view
    std::cout << "sv5 类型: string_view, 值: " << sv5 << "\n";

    // =========================================================================
    // 示例2：函数参数传递
    // =========================================================================
    std::cout << "\n--- 示例2：函数参数 ---\n";

    // 所有类型都可以传给接受 string_view 的函数
    std::cout << "从 string: ";
    print_new(str);
    std::cout << "\n从 char*: ";
    print_new(cstr);
    std::cout << "\n从字面量: ";
    print_new("Hello from literal");
    std::cout << "\n";

    // =========================================================================
    // 示例3：子串操作（零拷贝）
    // =========================================================================
    std::cout << "\n--- 示例3：子串（零拷贝）---\n";

    std::string_view full = "Hello, World!";

    // 【旧写法】std::string::substr 会分配新内存
    std::string sub_old = str.substr(0, 5);  // 分配内存

    // 【新写法】string_view::substr 不分配内存
    std::string_view sub_new = full.substr(0, 5);  // 零拷贝！
    std::cout << "substr(0, 5): " << sub_new << "\n";

    // 从位置 7 开始
    std::string_view sub2 = full.substr(7);
    std::cout << "substr(7): " << sub2 << "\n";

    // =========================================================================
    // 示例4：remove_prefix / remove_suffix
    // =========================================================================
    std::cout << "\n--- 示例4：移除前后缀 ---\n";

    std::string_view sv = "<<<content>>>";
    std::cout << "原始: " << sv << "\n";

    sv.remove_prefix(3);  // 移除前3个字符
    std::cout << "remove_prefix(3): " << sv << "\n";

    sv.remove_suffix(3);  // 移除后3个字符
    std::cout << "remove_suffix(3): " << sv << "\n";

    // =========================================================================
    // 示例5：trim 示例
    // =========================================================================
    std::cout << "\n--- 示例5：trim ---\n";

    std::string_view padded = "   Hello World   ";
    std::cout << "原始: [" << padded << "]\n";
    std::cout << "trim: [" << trim(padded) << "]\n";

    // =========================================================================
    // 示例6：分割字符串
    // =========================================================================
    std::cout << "\n--- 示例6：分割字符串 ---\n";

    std::string_view csv = "apple,banana,cherry,date";
    auto parts = split(csv, ',');

    std::cout << "分割 \"" << csv << "\":\n";
    for (size_t i = 0; i < parts.size(); ++i) {
        std::cout << "  [" << i << "] " << parts[i] << "\n";
    }

    // =========================================================================
    // 示例7：常用方法
    // =========================================================================
    std::cout << "\n--- 示例7：常用方法 ---\n";

    std::string_view text = "Hello, World!";

    std::cout << "text: " << text << "\n";
    std::cout << "length(): " << text.length() << "\n";
    std::cout << "size(): " << text.size() << "\n";
    std::cout << "empty(): " << std::boolalpha << text.empty() << "\n";
    std::cout << "front(): " << text.front() << "\n";
    std::cout << "back(): " << text.back() << "\n";
    std::cout << "at(1): " << text.at(1) << "\n";
    std::cout << "[1]: " << text[1] << "\n";

    // 查找
    std::cout << "find('o'): " << text.find('o') << "\n";
    std::cout << "rfind('o'): " << text.rfind('o') << "\n";
    std::cout << "find(\"World\"): " << text.find("World") << "\n";
    std::cout << "find(\"xyz\"): " << text.find("xyz") << " (npos)\n";

    // 比较
    std::cout << "compare(\"Hello, World!\"): " << text.compare("Hello, World!") << "\n";

    // =========================================================================
    // 示例8：starts_with / ends_with
    // =========================================================================
    std::cout << "\n--- 示例8：前缀后缀检查 ---\n";

    std::string_view filename = "document.txt";
    std::cout << "filename: " << filename << "\n";
    std::cout << "starts_with(\"doc\"): " << starts_with(filename, "doc") << "\n";
    std::cout << "ends_with(\".txt\"): " << ends_with(filename, ".txt") << "\n";
    std::cout << "ends_with(\".pdf\"): " << ends_with(filename, ".pdf") << "\n";

    // 注：C++20 中 string_view 有内置的 starts_with/ends_with

    // =========================================================================
    // 示例9：转换为 string
    // =========================================================================
    std::cout << "\n--- 示例9：转换为 string ---\n";

    std::string_view view = "convert me";

    // 方式1：构造函数
    std::string s1(view);
    std::cout << "构造: " << s1 << "\n";

    // 方式2：显式转换
    std::string s2 = std::string(view);
    std::cout << "显式: " << s2 << "\n";

    // 方式3：data() + size()（用于需要指定长度的场景）
    std::string s3(view.data(), view.size());
    std::cout << "data+size: " << s3 << "\n";

    // =========================================================================
    // 示例10：危险！悬空引用
    // =========================================================================
    std::cout << "\n--- 示例10：注意事项 ---\n";

    // ⚠️ 错误示例（不要这样做）：
    // std::string_view bad = std::string("temporary");  // 危险！临时对象被销毁
    // std::cout << bad;  // 未定义行为

    // ✅ 正确做法：确保被引用的字符串生命周期更长
    std::string persistent = "I will live long";
    std::string_view safe = persistent;  // OK，persistent 仍然存在

    std::cout << "safe: " << safe << "\n";
    std::cout << "记住：string_view 不拥有数据！\n";

    return 0;
}

/*
 * 总结：
 *
 * 1. 什么是 string_view：
 *    - 只读的字符串视图（指针 + 长度）
 *    - 不拥有数据，只是引用
 *    - 16 字节大小（64位系统）
 *
 * 2. 创建方式：
 *    std::string_view sv = str;       // 从 string
 *    std::string_view sv = cstr;      // 从 char*
 *    std::string_view sv = "literal"; // 从字面量
 *    auto sv = "hello"sv;             // 字面量后缀
 *
 * 3. 主要优点：
 *    - 传参零拷贝
 *    - substr 零拷贝
 *    - 统一处理各种字符串类型
 *
 * 4. 使用场景：
 *    - 函数参数（只读字符串）
 *    - 字符串解析
 *    - 子串操作
 *    - 作为函数返回值（需谨慎）
 *
 * 5. 注意事项：
 *    ❌ 不要让 string_view 指向临时对象
 *    ❌ 不要存储指向局部变量的 string_view
 *    ✅ 确保被引用的数据生命周期足够长
 *    ✅ 需要拥有数据时，转换为 std::string
 */
