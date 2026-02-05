/**
 * ============================================================================
 * std::format [C++20]
 * ============================================================================
 * 使用场景：字符串格式化
 * 优势：类型安全，比 printf 安全，比 stringstream 简洁
 *
 * 编译：g++ -std=c++20 05_format.cpp -o demo
 * 注意：某些编译器可能不完全支持 <format>
 * ============================================================================
 */

#include <iostream>
#include <string>
#include <vector>

// 检查是否支持 <format>
#if __has_include(<format>)
#include <format>
#define HAS_FORMAT 1
#else
#define HAS_FORMAT 0
#include <sstream>
#include <iomanip>
#endif

int main() {
    std::cout << "=== std::format [C++20] ===\n\n";

#if HAS_FORMAT

    // =========================================================================
    // 示例1：基本用法
    // =========================================================================
    std::cout << "--- 示例1：基本用法 ---\n";

    std::string name = "张三";
    int age = 25;
    double score = 95.5;

    // 【旧写法1】printf（不安全）
    printf("printf: 姓名=%s, 年龄=%d, 分数=%.1f\n", name.c_str(), age, score);

    // 【旧写法2】stringstream（繁琐）
    std::ostringstream oss;
    oss << "stringstream: 姓名=" << name << ", 年龄=" << age
        << ", 分数=" << std::fixed << std::setprecision(1) << score;
    std::cout << oss.str() << "\n";

    // 【新写法】std::format（安全又简洁）
    auto str = std::format("format: 姓名={}, 年龄={}, 分数={:.1f}", name, age, score);
    std::cout << str << "\n";

    // =========================================================================
    // 示例2：位置参数
    // =========================================================================
    std::cout << "\n--- 示例2：位置参数 ---\n";

    // 默认按顺序
    std::cout << std::format("默认顺序: {} {} {}\n", "A", "B", "C");

    // 指定位置（0-based）
    std::cout << std::format("位置参数: {1} {0} {2}\n", "A", "B", "C");

    // 重复使用
    std::cout << std::format("重复使用: {0} {0} {1} {1}\n", "Hello", "World");

    // =========================================================================
    // 示例3：对齐和填充
    // =========================================================================
    std::cout << "\n--- 示例3：对齐和填充 ---\n";

    // 左对齐 <
    std::cout << std::format("左对齐: |{:<10}|\n", "left");

    // 右对齐 >
    std::cout << std::format("右对齐: |{:>10}|\n", "right");

    // 居中 ^
    std::cout << std::format("居中:   |{:^10}|\n", "center");

    // 自定义填充字符
    std::cout << std::format("填充*:  |{:*^10}|\n", "fill");
    std::cout << std::format("填充-:  |{:-<10}|\n", "left");
    std::cout << std::format("填充0:  |{:0>10}|\n", 42);

    // =========================================================================
    // 示例4：数值格式化
    // =========================================================================
    std::cout << "\n--- 示例4：数值格式化 ---\n";

    int num = 255;

    // 不同进制
    std::cout << std::format("十进制: {}\n", num);
    std::cout << std::format("十六进制: {:x}\n", num);
    std::cout << std::format("十六进制(大写): {:X}\n", num);
    std::cout << std::format("八进制: {:o}\n", num);
    std::cout << std::format("二进制: {:b}\n", num);

    // 带前缀
    std::cout << std::format("带前缀: {:#x} {:#o} {:#b}\n", num, num, num);

    // 正号
    std::cout << std::format("正号: {:+} {:+}\n", 42, -42);

    // =========================================================================
    // 示例5：浮点数格式化
    // =========================================================================
    std::cout << "\n--- 示例5：浮点数格式化 ---\n";

    double pi = 3.14159265358979;
    double big = 1234567890.123;

    // 精度
    std::cout << std::format("默认: {}\n", pi);
    std::cout << std::format("精度2: {:.2f}\n", pi);
    std::cout << std::format("精度6: {:.6f}\n", pi);

    // 科学计数法
    std::cout << std::format("科学计数: {:e}\n", big);
    std::cout << std::format("科学计数(大写): {:E}\n", big);

    // 自动选择
    std::cout << std::format("自动: {:g}\n", pi);
    std::cout << std::format("自动: {:g}\n", big);

    // 宽度和精度组合
    std::cout << std::format("宽度10精度3: |{:10.3f}|\n", pi);

    // =========================================================================
    // 示例6：布尔值和指针
    // =========================================================================
    std::cout << "\n--- 示例6：布尔值和指针 ---\n";

    bool flag = true;
    int* ptr = &num;

    std::cout << std::format("布尔(默认): {}\n", flag);
    // std::cout << std::format("布尔(字符串): {:s}\n", flag);  // 某些实现支持

    std::cout << std::format("指针: {}\n", static_cast<void*>(ptr));

    // =========================================================================
    // 示例7：转义和特殊字符
    // =========================================================================
    std::cout << "\n--- 示例7：转义 ---\n";

    // 双花括号表示字面量花括号
    std::cout << std::format("花括号: {{}} 包含 {}\n", "内容");

    // =========================================================================
    // 示例8：format_to（输出到迭代器）
    // =========================================================================
    std::cout << "\n--- 示例8：format_to ---\n";

    std::string buffer;
    std::format_to(std::back_inserter(buffer), "Hello, {}!", "World");
    std::cout << "format_to: " << buffer << "\n";

    // 预分配空间
    buffer.clear();
    buffer.resize(100);
    auto result = std::format_to(buffer.begin(), "Value: {}", 42);
    buffer.resize(result - buffer.begin());
    std::cout << "format_to(预分配): " << buffer << "\n";

    // =========================================================================
    // 示例9：格式化到固定大小缓冲区
    // =========================================================================
    std::cout << "\n--- 示例9：format_to_n ---\n";

    char small_buffer[10];
    auto [out, size] = std::format_to_n(small_buffer, sizeof(small_buffer) - 1,
                                         "Hello, {}!", "World");
    *out = '\0';
    std::cout << "format_to_n: " << small_buffer << " (写入 " << size << " 字符)\n";

    // =========================================================================
    // 示例10：formatted_size（计算长度）
    // =========================================================================
    std::cout << "\n--- 示例10：formatted_size ---\n";

    auto len = std::formatted_size("Hello, {}! Number: {}", "World", 42);
    std::cout << "预计长度: " << len << "\n";

    // =========================================================================
    // 示例11：实际应用 - 表格打印
    // =========================================================================
    std::cout << "\n--- 示例11：表格打印 ---\n";

    struct Item {
        std::string name;
        int quantity;
        double price;
    };

    std::vector<Item> items = {
        {"苹果", 10, 5.5},
        {"香蕉", 25, 3.2},
        {"橙子", 15, 4.8}
    };

    // 打印表头
    std::cout << std::format("{:<10} {:>8} {:>10}\n", "名称", "数量", "单价");
    std::cout << std::format("{:-<10} {:->8} {:->10}\n", "", "", "");

    // 打印数据
    double total = 0;
    for (const auto& item : items) {
        std::cout << std::format("{:<10} {:>8} {:>10.2f}\n",
                                  item.name, item.quantity, item.price);
        total += item.quantity * item.price;
    }

    std::cout << std::format("{:-<10} {:->8} {:->10}\n", "", "", "");
    std::cout << std::format("{:<10} {:>8} {:>10.2f}\n", "总计", "", total);

#else
    std::cout << "编译器不支持 <format>，请使用支持 C++20 的编译器\n";
    std::cout << "如 GCC 13+, Clang 14+, MSVC 2019 16.10+\n";
#endif

    return 0;
}

/*
 * 总结：
 *
 * 1. 基本语法：
 *    std::format("格式字符串", 参数...);
 *
 * 2. 占位符语法：
 *    {}           默认格式
 *    {n}          位置参数
 *    {:格式}     格式说明
 *    {n:格式}    位置+格式
 *
 * 3. 格式说明符：
 *    [[fill]align][sign][#][0][width][.precision][type]
 *
 *    align: < 左对齐, > 右对齐, ^ 居中
 *    sign:  + 总是显示符号, - 只负数, 空格
 *    #:     显示进制前缀
 *    0:     零填充
 *    width: 最小宽度
 *    precision: 精度
 *    type:  d 十进制, x 十六进制, o 八进制, b 二进制
 *           f 定点, e 科学计数, g 自动
 *
 * 4. 相关函数：
 *    std::format()        返回 string
 *    std::format_to()     输出到迭代器
 *    std::format_to_n()   输出到固定大小缓冲区
 *    std::formatted_size() 计算格式化后的长度
 *
 * 5. C++23 新增：
 *    std::print()         直接打印到流
 *    std::println()       打印并换行
 *
 * 6. 优点：
 *    - 类型安全（编译期检查）
 *    - 比 printf 更安全
 *    - 比 iostream 更简洁
 *    - 支持自定义类型格式化
 */
