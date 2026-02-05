/**
 * ============================================================================
 * std::variant [C++17]
 * ============================================================================
 * 使用场景：类型安全的联合体，存储多种类型之一
 * 优势：编译期类型检查，无需虚函数开销，替代 union
 *
 * 编译：g++ -std=c++17 04_variant.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <variant>
#include <string>
#include <vector>

using namespace std::string_literals;

// ============================================================================
// 旧写法 vs 新写法
// ============================================================================

// 【旧写法】使用 union（不安全，不能存 string）
struct OldResult {
    enum Type { INT, DOUBLE, NONE } type;
    union {
        int i;
        double d;
        // std::string s;  // 错误！union 不能存非平凡类型
    };
};

// 【旧写法】使用继承多态（需要虚函数，堆分配）
class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
};

// 【新写法】使用 variant
using Result = std::variant<int, double, std::string>;  // 可以存这三种类型之一

// ============================================================================
// 实用示例
// ============================================================================

// JSON 值的简化表示
using JsonValue = std::variant<
    std::nullptr_t,                      // null
    bool,                                // true/false
    int,                                 // 整数
    double,                              // 浮点数
    std::string                          // 字符串
    // std::vector<JsonValue>,           // 数组（需要递归定义）
    // std::map<std::string, JsonValue>  // 对象
>;

// 计算器操作
struct Add { double a, b; };
struct Sub { double a, b; };
struct Mul { double a, b; };
struct Div { double a, b; };
using Operation = std::variant<Add, Sub, Mul, Div>;

// 执行操作
double execute(const Operation& op) {
    return std::visit([](auto&& arg) -> double {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, Add>) return arg.a + arg.b;
        else if constexpr (std::is_same_v<T, Sub>) return arg.a - arg.b;
        else if constexpr (std::is_same_v<T, Mul>) return arg.a * arg.b;
        else if constexpr (std::is_same_v<T, Div>) return arg.a / arg.b;
    }, op);
}

int main() {
    std::cout << "=== std::variant [C++17] ===\n\n";

    // =========================================================================
    // 示例1：基本用法
    // =========================================================================
    std::cout << "--- 示例1：基本用法 ---\n";

    Result r = 42;  // 存储 int
    std::cout << "存储 int: " << std::get<int>(r) << "\n";
    std::cout << "当前类型索引: " << r.index() << "\n";  // 0

    r = 3.14;  // 现在存储 double
    std::cout << "存储 double: " << std::get<double>(r) << "\n";
    std::cout << "当前类型索引: " << r.index() << "\n";  // 1

    r = "hello world"s;  // 现在存储 string
    std::cout << "存储 string: " << std::get<std::string>(r) << "\n";
    std::cout << "当前类型索引: " << r.index() << "\n";  // 2

    // =========================================================================
    // 示例2：std::get 获取值
    // =========================================================================
    std::cout << "\n--- 示例2：std::get ---\n";

    Result r2 = 100;

    // 通过类型获取
    std::cout << "get<int>: " << std::get<int>(r2) << "\n";

    // 通过索引获取
    std::cout << "get<0>: " << std::get<0>(r2) << "\n";  // 0 对应 int

    // 类型不匹配会抛异常
    try {
        std::cout << std::get<std::string>(r2) << "\n";
    } catch (const std::bad_variant_access& e) {
        std::cout << "异常: " << e.what() << "\n";
    }

    // =========================================================================
    // 示例3：std::get_if（安全获取，返回指针）
    // =========================================================================
    std::cout << "\n--- 示例3：std::get_if ---\n";

    Result r3 = "test"s;

    // 返回指针，失败返回 nullptr
    if (auto* p = std::get_if<int>(&r3)) {
        std::cout << "是 int: " << *p << "\n";
    } else {
        std::cout << "不是 int\n";
    }

    if (auto* p = std::get_if<std::string>(&r3)) {
        std::cout << "是 string: " << *p << "\n";
    }

    // =========================================================================
    // 示例4：std::holds_alternative（检查类型）
    // =========================================================================
    std::cout << "\n--- 示例4：holds_alternative ---\n";

    Result r4 = 42;
    std::cout << std::boolalpha;
    std::cout << "是 int? " << std::holds_alternative<int>(r4) << "\n";
    std::cout << "是 double? " << std::holds_alternative<double>(r4) << "\n";
    std::cout << "是 string? " << std::holds_alternative<std::string>(r4) << "\n";

    // =========================================================================
    // 示例5：std::visit（最强大的访问方式）
    // =========================================================================
    std::cout << "\n--- 示例5：std::visit ---\n";

    // 方式1：泛型 lambda + if constexpr
    Result r5 = 3.14;
    std::visit([](auto&& arg) {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, int>) {
            std::cout << "int: " << arg << "\n";
        } else if constexpr (std::is_same_v<T, double>) {
            std::cout << "double: " << arg << "\n";
        } else {
            std::cout << "string: " << arg << "\n";
        }
    }, r5);

    // 方式2：返回值
    r5 = "hello"s;
    auto len = std::visit([](auto&& arg) -> size_t {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, std::string>) {
            return arg.length();
        } else {
            return sizeof(arg);
        }
    }, r5);
    std::cout << "大小/长度: " << len << "\n";

    // =========================================================================
    // 示例6：overloaded 模式（模拟模式匹配）
    // =========================================================================
    std::cout << "\n--- 示例6：overloaded 模式 ---\n";

    // 定义 overloaded 辅助结构（C++17 常用技巧）
    template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
    // C++17 需要推导指引，C++20 不需要
    template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

    Result r6 = 42;

    // 使用 overloaded 实现模式匹配风格
    std::visit(overloaded{
        [](int i)    { std::cout << "处理 int: " << i << "\n"; },
        [](double d) { std::cout << "处理 double: " << d << "\n"; },
        [](const std::string& s) { std::cout << "处理 string: " << s << "\n"; }
    }, r6);

    r6 = "world"s;
    std::visit(overloaded{
        [](int i)    { std::cout << "处理 int: " << i << "\n"; },
        [](double d) { std::cout << "处理 double: " << d << "\n"; },
        [](const std::string& s) { std::cout << "处理 string: " << s << "\n"; }
    }, r6);

    // =========================================================================
    // 示例7：计算器示例
    // =========================================================================
    std::cout << "\n--- 示例7：计算器 ---\n";

    std::vector<Operation> operations = {
        Add{10, 5},
        Sub{10, 5},
        Mul{10, 5},
        Div{10, 5}
    };

    for (const auto& op : operations) {
        std::cout << "结果: " << execute(op) << "\n";
    }

    // =========================================================================
    // 示例8：emplace 和比较
    // =========================================================================
    std::cout << "\n--- 示例8：其他操作 ---\n";

    Result r7;
    r7.emplace<std::string>("constructed");  // 原地构造
    std::cout << "emplace: " << std::get<std::string>(r7) << "\n";

    // variant 支持比较（按当前类型比较）
    Result a = 10;
    Result b = 10;
    Result c = 20;
    std::cout << "a == b: " << (a == b) << "\n";
    std::cout << "a < c: " << (a < c) << "\n";

    return 0;
}

/*
 * 总结：
 *
 * 1. 定义：std::variant<Type1, Type2, ...>
 *
 * 2. 获取值：
 *    std::get<T>(v)      // 按类型，失败抛异常
 *    std::get<N>(v)      // 按索引，失败抛异常
 *    std::get_if<T>(&v)  // 按类型，失败返回 nullptr
 *
 * 3. 检查类型：
 *    v.index()                    // 返回当前类型索引
 *    std::holds_alternative<T>(v) // 检查是否为类型 T
 *
 * 4. 访问（推荐）：
 *    std::visit(visitor, v)  // 最灵活，类型安全
 *
 * 5. 修改：
 *    v = value;          // 赋值
 *    v.emplace<T>(args); // 原地构造
 *
 * 6. 使用场景：
 *    - 多态但不想用虚函数
 *    - 存储多种可能的结果类型
 *    - 实现状态机
 *    - JSON/配置解析
 *
 * 7. 与 union 的区别：
 *    - 类型安全
 *    - 可以存非平凡类型（如 string）
 *    - 知道当前存储的是什么类型
 *    - 有运行时开销（存储类型标签）
 */
