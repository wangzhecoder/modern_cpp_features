/**
 * ============================================================================
 * std::any [C++17]
 * ============================================================================
 * 使用场景：存储任意类型的值
 * 优势：类型安全的 void*，支持值语义
 *
 * 编译：g++ -std=c++17 10_any.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <any>
#include <string>
#include <vector>
#include <map>
#include <functional>

using namespace std::string_literals;

// ============================================================================
// 实用示例：配置系统
// ============================================================================

class Config {
    std::map<std::string, std::any> settings;

public:
    template<typename T>
    void set(const std::string& key, T value) {
        settings[key] = std::move(value);
    }

    template<typename T>
    T get(const std::string& key) const {
        return std::any_cast<T>(settings.at(key));
    }

    template<typename T>
    T get_or(const std::string& key, T default_value) const {
        auto it = settings.find(key);
        if (it == settings.end()) {
            return default_value;
        }
        if (auto* p = std::any_cast<T>(&it->second)) {
            return *p;
        }
        return default_value;
    }

    bool has(const std::string& key) const {
        return settings.count(key) > 0;
    }

    void print_all() const {
        for (const auto& [key, value] : settings) {
            std::cout << "  " << key << ": ";
            if (auto* p = std::any_cast<int>(&value)) {
                std::cout << *p << " (int)";
            } else if (auto* p = std::any_cast<double>(&value)) {
                std::cout << *p << " (double)";
            } else if (auto* p = std::any_cast<std::string>(&value)) {
                std::cout << *p << " (string)";
            } else if (auto* p = std::any_cast<bool>(&value)) {
                std::cout << std::boolalpha << *p << " (bool)";
            } else {
                std::cout << "[" << value.type().name() << "]";
            }
            std::cout << "\n";
        }
    }
};

int main() {
    std::cout << "=== std::any [C++17] ===\n\n";

    // =========================================================================
    // 示例1：基本用法
    // =========================================================================
    std::cout << "--- 示例1：基本用法 ---\n";

    std::any a;  // 空
    std::cout << "初始状态:\n";
    std::cout << "  has_value: " << std::boolalpha << a.has_value() << "\n";

    a = 42;  // 存储 int
    std::cout << "\n存储 int:\n";
    std::cout << "  has_value: " << a.has_value() << "\n";
    std::cout << "  type: " << a.type().name() << "\n";
    std::cout << "  value: " << std::any_cast<int>(a) << "\n";

    a = 3.14;  // 存储 double
    std::cout << "\n存储 double:\n";
    std::cout << "  value: " << std::any_cast<double>(a) << "\n";

    a = "hello world"s;  // 存储 string
    std::cout << "\n存储 string:\n";
    std::cout << "  value: " << std::any_cast<std::string>(a) << "\n";

    // =========================================================================
    // 示例2：std::any_cast（类型转换）
    // =========================================================================
    std::cout << "\n--- 示例2：any_cast ---\n";

    a = 100;

    // 方式1：值转换（拷贝）
    int val1 = std::any_cast<int>(a);
    std::cout << "值转换: " << val1 << "\n";

    // 方式2：引用转换（不拷贝，可修改）
    std::any_cast<int&>(a) = 200;
    std::cout << "引用修改后: " << std::any_cast<int>(a) << "\n";

    // 方式3：const 引用
    const int& val2 = std::any_cast<const int&>(a);
    std::cout << "const 引用: " << val2 << "\n";

    // =========================================================================
    // 示例3：类型不匹配异常
    // =========================================================================
    std::cout << "\n--- 示例3：异常处理 ---\n";

    a = 42;
    try {
        // 尝试转换为错误类型
        std::string s = std::any_cast<std::string>(a);
    } catch (const std::bad_any_cast& e) {
        std::cout << "捕获异常: " << e.what() << "\n";
    }

    // =========================================================================
    // 示例4：指针形式（不抛异常）
    // =========================================================================
    std::cout << "\n--- 示例4：指针形式 ---\n";

    a = 42;

    // 返回指针，失败返回 nullptr
    if (int* p = std::any_cast<int>(&a)) {
        std::cout << "是 int: " << *p << "\n";
    }

    if (std::string* p = std::any_cast<std::string>(&a)) {
        std::cout << "是 string: " << *p << "\n";
    } else {
        std::cout << "不是 string\n";
    }

    // =========================================================================
    // 示例5：emplace 和 make_any
    // =========================================================================
    std::cout << "\n--- 示例5：emplace 和 make_any ---\n";

    // emplace：原地构造（避免拷贝）
    a.emplace<std::string>(10, 'x');  // 构造 "xxxxxxxxxx"
    std::cout << "emplace<string>(10, 'x'): " << std::any_cast<std::string>(a) << "\n";

    // make_any：工厂函数
    auto b = std::make_any<std::vector<int>>(5, 100);  // 5 个 100
    std::cout << "make_any<vector<int>>(5, 100): ";
    for (int x : std::any_cast<std::vector<int>>(b)) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // =========================================================================
    // 示例6：reset
    // =========================================================================
    std::cout << "\n--- 示例6：reset ---\n";

    std::any c = 42;
    std::cout << "reset 前: " << c.has_value() << "\n";

    c.reset();  // 清空
    std::cout << "reset 后: " << c.has_value() << "\n";

    c = std::any{};  // 另一种清空方式
    // 或 c = {};

    // =========================================================================
    // 示例7：存储复杂类型
    // =========================================================================
    std::cout << "\n--- 示例7：复杂类型 ---\n";

    // 存储 lambda
    std::any func_any = std::function<int(int)>([](int x) { return x * 2; });
    auto func = std::any_cast<std::function<int(int)>>(func_any);
    std::cout << "lambda(21): " << func(21) << "\n";

    // 存储 vector
    std::any vec_any = std::vector<std::string>{"hello", "world"};
    auto& vec = std::any_cast<std::vector<std::string>&>(vec_any);
    std::cout << "vector: ";
    for (const auto& s : vec) std::cout << s << " ";
    std::cout << "\n";

    // =========================================================================
    // 示例8：配置系统实例
    // =========================================================================
    std::cout << "\n--- 示例8：配置系统 ---\n";

    Config config;
    config.set("server.host", "localhost"s);
    config.set("server.port", 8080);
    config.set("debug", true);
    config.set("timeout", 30.5);

    std::cout << "所有配置:\n";
    config.print_all();

    std::cout << "\n获取配置:\n";
    std::cout << "  host: " << config.get<std::string>("server.host") << "\n";
    std::cout << "  port: " << config.get<int>("server.port") << "\n";
    std::cout << "  debug: " << config.get<bool>("debug") << "\n";
    std::cout << "  missing: " << config.get_or<int>("missing", -1) << "\n";

    // =========================================================================
    // 示例9：any vs variant vs optional
    // =========================================================================
    std::cout << "\n--- 示例9：any vs variant vs optional ---\n";

    std::cout << "std::any:\n";
    std::cout << "  - 可存储任意类型\n";
    std::cout << "  - 类型信息在运行时\n";
    std::cout << "  - 访问时需要知道确切类型\n";
    std::cout << "  - 有堆分配开销（小对象可能优化）\n";

    std::cout << "\nstd::variant:\n";
    std::cout << "  - 只能存储预定义的类型列表之一\n";
    std::cout << "  - 类型安全，编译期检查\n";
    std::cout << "  - 可以用 visit 处理所有类型\n";
    std::cout << "  - 无堆分配\n";

    std::cout << "\nstd::optional:\n";
    std::cout << "  - 只存储一种类型或空\n";
    std::cout << "  - 表示\"可能没有值\"\n";
    std::cout << "  - 无堆分配\n";

    return 0;
}

/*
 * 总结：
 *
 * 1. 创建：
 *    std::any a;              // 空
 *    std::any a = value;      // 有值
 *    auto a = std::make_any<T>(args...);  // 工厂函数
 *
 * 2. 检查：
 *    a.has_value()  // 是否有值
 *    a.type()       // 获取 type_info
 *
 * 3. 访问（异常版）：
 *    std::any_cast<T>(a)       // 值（拷贝）
 *    std::any_cast<T&>(a)      // 引用（可修改）
 *    std::any_cast<const T&>(a)  // const 引用
 *
 * 4. 访问（安全版）：
 *    std::any_cast<T>(&a)      // 返回指针，失败返回 nullptr
 *
 * 5. 修改：
 *    a = value;
 *    a.emplace<T>(args...);
 *    a.reset();
 *
 * 6. 使用场景：
 *    - 需要存储不确定类型的场景
 *    - 配置系统
 *    - 消息传递
 *    - 插件系统
 *
 * 7. 注意事项：
 *    - 访问时必须知道确切类型
 *    - 可能有堆分配开销
 *    - 如果类型集合固定，优先用 variant
 */
