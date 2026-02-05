/**
 * ============================================================================
 * std::optional [C++17]
 * ============================================================================
 * 使用场景：函数可能返回空值，替代指针/特殊值表示"无"
 * 优势：类型安全，语义清晰，避免空指针问题
 *
 * 编译：g++ -std=c++17 03_optional.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include <map>

// ============================================================================
// 旧写法 vs 新写法对比
// ============================================================================

// 【旧写法1】使用指针表示"无结果"
int* find_old_ptr(std::vector<int>& v, int target) {
    for (auto& x : v) {
        if (x == target) return &x;
    }
    return nullptr;  // 返回空指针表示未找到
}

// 【旧写法2】使用特殊值表示"无结果"
int find_old_special(const std::vector<int>& v, int target) {
    for (auto x : v) {
        if (x == target) return x;
    }
    return -1;  // 问题：-1 可能是合法值
}

// 【新写法】使用 optional
std::optional<int> find_new(const std::vector<int>& v, int target) {
    for (auto x : v) {
        if (x == target) return x;  // 隐式构造 optional<int>
    }
    return std::nullopt;  // 明确表示"无值"
}

// ============================================================================
// 更多实用示例
// ============================================================================

// 解析整数，可能失败
std::optional<int> parse_int(const std::string& s) {
    try {
        size_t pos;
        int result = std::stoi(s, &pos);
        if (pos == s.length()) {  // 确保整个字符串都被解析
            return result;
        }
        return std::nullopt;
    } catch (...) {
        return std::nullopt;
    }
}

// 从 map 中获取值
std::optional<std::string> get_config(const std::map<std::string, std::string>& config,
                                       const std::string& key) {
    auto it = config.find(key);
    if (it != config.end()) {
        return it->second;
    }
    return std::nullopt;
}

// 结构体中的可选字段
struct User {
    std::string name;
    int age;
    std::optional<std::string> email;     // 邮箱可选
    std::optional<std::string> phone;     // 电话可选
    std::optional<std::string> address;   // 地址可选
};

int main() {
    std::cout << "=== std::optional [C++17] ===\n\n";

    // =========================================================================
    // 示例1：基本用法
    // =========================================================================
    std::cout << "--- 示例1：基本用法 ---\n";

    std::vector<int> nums{1, 2, 3, 4, 5};

    // 使用 optional
    if (auto result = find_new(nums, 3); result.has_value()) {
        std::cout << "找到: " << result.value() << "\n";
    }

    // 更简洁的写法（optional 可隐式转 bool）
    if (auto result = find_new(nums, 3)) {
        std::cout << "找到: " << *result << "\n";  // 用 * 解引用
    }

    auto not_found = find_new(nums, 99);
    std::cout << "找 99: " << (not_found ? "找到" : "未找到") << "\n";

    // =========================================================================
    // 示例2：value_or - 提供默认值
    // =========================================================================
    std::cout << "\n--- 示例2：value_or ---\n";

    auto val1 = find_new(nums, 3).value_or(-1);
    std::cout << "找到时: " << val1 << "\n";

    auto val2 = find_new(nums, 99).value_or(-1);
    std::cout << "未找到时的默认值: " << val2 << "\n";

    // value_or 常用于配置默认值
    std::map<std::string, std::string> config{{"host", "localhost"}};
    auto host = get_config(config, "host").value_or("127.0.0.1");
    auto port = get_config(config, "port").value_or("8080");
    std::cout << "配置: " << host << ":" << port << "\n";

    // =========================================================================
    // 示例3：value() - 必须有值，否则抛异常
    // =========================================================================
    std::cout << "\n--- 示例3：value() 异常 ---\n";

    try {
        auto empty_opt = find_new(nums, 99);
        int val = empty_opt.value();  // 抛出 std::bad_optional_access
        std::cout << val << "\n";
    } catch (const std::bad_optional_access& e) {
        std::cout << "捕获异常: " << e.what() << "\n";
    }

    // =========================================================================
    // 示例4：emplace 和 reset
    // =========================================================================
    std::cout << "\n--- 示例4：emplace 和 reset ---\n";

    std::optional<std::string> opt;
    std::cout << "初始状态: " << (opt ? "有值" : "空") << "\n";

    opt.emplace("Hello");  // 原地构造
    std::cout << "emplace 后: " << *opt << "\n";

    opt = "World";  // 赋值
    std::cout << "赋值后: " << *opt << "\n";

    opt.reset();  // 清空
    std::cout << "reset 后: " << (opt ? "有值" : "空") << "\n";

    opt = std::nullopt;  // 另一种清空方式
    std::cout << "= nullopt 后: " << (opt ? "有值" : "空") << "\n";

    // =========================================================================
    // 示例5：箭头运算符访问成员
    // =========================================================================
    std::cout << "\n--- 示例5：箭头运算符 ---\n";

    std::optional<std::string> str_opt = "Hello, World!";

    // 使用 -> 访问成员
    std::cout << "长度: " << str_opt->length() << "\n";
    std::cout << "首字符: " << str_opt->front() << "\n";
    std::cout << "是否为空: " << std::boolalpha << str_opt->empty() << "\n";

    // =========================================================================
    // 示例6：结构体中的可选字段
    // =========================================================================
    std::cout << "\n--- 示例6：可选字段 ---\n";

    User user1{"张三", 25, "zhangsan@example.com", std::nullopt, std::nullopt};
    User user2{"李四", 30, std::nullopt, "13800138000", std::nullopt};

    auto print_user = [](const User& u) {
        std::cout << "姓名: " << u.name << ", 年龄: " << u.age << "\n";
        std::cout << "  邮箱: " << u.email.value_or("未填写") << "\n";
        std::cout << "  电话: " << u.phone.value_or("未填写") << "\n";
        std::cout << "  地址: " << u.address.value_or("未填写") << "\n";
    };

    print_user(user1);
    std::cout << "\n";
    print_user(user2);

    // =========================================================================
    // 示例7：optional 比较
    // =========================================================================
    std::cout << "\n--- 示例7：比较操作 ---\n";

    std::optional<int> a = 5;
    std::optional<int> b = 10;
    std::optional<int> c;  // 空
    std::optional<int> d = 5;

    std::cout << std::boolalpha;
    std::cout << "a(5) == d(5): " << (a == d) << "\n";
    std::cout << "a(5) < b(10): " << (a < b) << "\n";
    std::cout << "c(空) < a(5): " << (c < a) << "\n";  // 空值小于任何有值
    std::cout << "a(5) == 5: " << (a == 5) << "\n";    // 可以直接和值比较
    std::cout << "c(空) == nullopt: " << (c == std::nullopt) << "\n";

    // =========================================================================
    // 示例8：make_optional
    // =========================================================================
    std::cout << "\n--- 示例8：make_optional ---\n";

    auto opt1 = std::make_optional(42);
    auto opt2 = std::make_optional<std::string>(5, 'x');  // 构造 "xxxxx"

    std::cout << "opt1: " << *opt1 << "\n";
    std::cout << "opt2: " << *opt2 << "\n";

    return 0;
}

/*
 * 总结：
 *
 * 1. 创建 optional：
 *    std::optional<T> opt;              // 空
 *    std::optional<T> opt = value;      // 有值
 *    std::optional<T> opt = std::nullopt; // 空
 *    auto opt = std::make_optional(v);  // 有值
 *
 * 2. 检查是否有值：
 *    opt.has_value()  // 返回 bool
 *    if (opt)         // 隐式转 bool
 *    opt == std::nullopt  // 比较
 *
 * 3. 获取值：
 *    *opt           // 解引用（不检查）
 *    opt.value()    // 获取值（无值则抛异常）
 *    opt.value_or(default)  // 获取值或默认值
 *    opt->member    // 访问成员
 *
 * 4. 修改：
 *    opt = value;       // 赋值
 *    opt.emplace(args); // 原地构造
 *    opt.reset();       // 清空
 *    opt = std::nullopt; // 清空
 *
 * 5. 何时使用 optional：
 *    - 函数可能失败或返回空
 *    - 结构体中的可选字段
 *    - 替代指针表示"可能没有"
 *    - 替代特殊值（如 -1, "", nullptr）
 *
 * 6. 何时不使用：
 *    - 如果总是有值，直接用值类型
 *    - 如果需要区分多种错误，用 variant 或 expected
 */
