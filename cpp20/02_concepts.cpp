/**
 * ============================================================================
 * Concepts (概念) [C++20]
 * ============================================================================
 * 使用场景：约束模板参数，提供更好的错误信息
 * 优势：替代 SFINAE，代码更清晰，编译错误更友好
 *
 * 编译：g++ -std=c++20 02_concepts.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <concepts>
#include <string>
#include <vector>
#include <type_traits>

// ============================================================================
// 旧写法 vs 新写法
// ============================================================================

// 【旧写法】SFINAE - 复杂难懂，错误信息糟糕
template<typename T>
typename std::enable_if<std::is_integral<T>::value, T>::type
add_old(T a, T b) {
    return a + b;
}

// 【新写法1】requires 子句
template<typename T>
requires std::integral<T> || std::floating_point<T>
T add_v1(T a, T b) {
    return a + b;
}

// 【新写法2】概念作为类型约束
template<std::integral T>
T add_v2(T a, T b) {
    return a + b;
}

// 【新写法3】auto 简写（最简洁）
auto add_v3(std::integral auto a, std::integral auto b) {
    return a + b;
}

// 【新写法4】尾置 requires
template<typename T>
T add_v4(T a, T b) requires std::integral<T> {
    return a + b;
}

// ============================================================================
// 标准库概念
// ============================================================================

void standard_concepts_demo() {
    std::cout << "--- 标准库概念 ---\n";
    std::cout << std::boolalpha;

    // 核心语言概念
    std::cout << "same_as<int, int>: " << std::same_as<int, int> << "\n";
    std::cout << "derived_from<std::string, std::string>: "
              << std::derived_from<std::string, std::string> << "\n";
    std::cout << "convertible_to<int, double>: "
              << std::convertible_to<int, double> << "\n";

    // 算术概念
    std::cout << "integral<int>: " << std::integral<int> << "\n";
    std::cout << "integral<double>: " << std::integral<double> << "\n";
    std::cout << "floating_point<double>: " << std::floating_point<double> << "\n";
    std::cout << "signed_integral<int>: " << std::signed_integral<int> << "\n";
    std::cout << "unsigned_integral<unsigned>: "
              << std::unsigned_integral<unsigned> << "\n";

    // 比较概念
    std::cout << "equality_comparable<int>: "
              << std::equality_comparable<int> << "\n";
    std::cout << "totally_ordered<int>: " << std::totally_ordered<int> << "\n";

    // 对象概念
    std::cout << "copyable<int>: " << std::copyable<int> << "\n";
    std::cout << "movable<std::string>: " << std::movable<std::string> << "\n";

    // 可调用概念
    auto lambda = [](int x) { return x * 2; };
    std::cout << "invocable<lambda, int>: "
              << std::invocable<decltype(lambda), int> << "\n";
}

// ============================================================================
// 自定义概念
// ============================================================================

// 概念：可打印
template<typename T>
concept Printable = requires(T t) {
    { std::cout << t } -> std::same_as<std::ostream&>;
};

// 概念：容器
template<typename T>
concept Container = requires(T c) {
    { c.begin() } -> std::input_or_output_iterator;
    { c.end() } -> std::input_or_output_iterator;
    { c.size() } -> std::convertible_to<std::size_t>;
};

// 概念：可哈希
template<typename T>
concept Hashable = requires(T a) {
    { std::hash<T>{}(a) } -> std::convertible_to<std::size_t>;
};

// 概念：数值类型
template<typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// 概念：可相加
template<typename T>
concept Addable = requires(T a, T b) {
    { a + b } -> std::same_as<T>;
};

// 概念：带有 length 方法
template<typename T>
concept HasLength = requires(T t) {
    { t.length() } -> std::convertible_to<std::size_t>;
};

// 概念：范围（简化版）
template<typename R>
concept Range = requires(R r) {
    std::begin(r);
    std::end(r);
};

// ============================================================================
// 使用自定义概念
// ============================================================================

// 使用 Printable
void print(Printable auto const& value) {
    std::cout << value << "\n";
}

// 使用 Container
template<Container C>
void print_container(const C& c) {
    std::cout << "Container [" << c.size() << "]: ";
    for (const auto& item : c) {
        std::cout << item << " ";
    }
    std::cout << "\n";
}

// 使用 Numeric
template<Numeric T>
T square(T x) {
    return x * x;
}

// 使用 Range
void print_range(Range auto&& r) {
    std::cout << "Range: ";
    for (const auto& item : r) {
        std::cout << item << " ";
    }
    std::cout << "\n";
}

// 组合概念
template<typename T>
concept PrintableNumeric = Printable<T> && Numeric<T>;

void print_numeric(PrintableNumeric auto value) {
    std::cout << "PrintableNumeric: " << value << "\n";
}

// ============================================================================
// requires 表达式详解
// ============================================================================

// 简单要求
template<typename T>
concept SimpleReq = requires(T t) {
    t.foo();          // 要求有 foo() 方法
    t.bar(1);         // 要求有 bar(int) 方法
    T::static_func(); // 要求有静态方法
};

// 类型要求
template<typename T>
concept TypeReq = requires {
    typename T::value_type;     // 要求有 value_type 类型
    typename T::iterator;       // 要求有 iterator 类型
};

// 复合要求
template<typename T>
concept CompoundReq = requires(T a, T b) {
    // 要求表达式有效，且返回类型满足约束
    { a + b } -> std::same_as<T>;
    { a - b } -> std::convertible_to<T>;
    { a < b } -> std::convertible_to<bool>;
    // noexcept 要求
    { a.swap(b) } noexcept;
};

// 嵌套要求
template<typename T>
concept NestedReq = requires(T t) {
    requires sizeof(T) >= 4;           // 嵌套的概念要求
    requires std::is_class_v<T>;       // 使用 type_traits
};

// ============================================================================
// 概念的重载解析
// ============================================================================

// 更通用的版本
void process(auto x) {
    std::cout << "通用: " << x << "\n";
}

// 更受约束的版本（优先匹配）
void process(std::integral auto x) {
    std::cout << "整数: " << x << "\n";
}

// 最受约束的版本（最优先）
void process(std::signed_integral auto x) {
    std::cout << "有符号整数: " << x << "\n";
}

// ============================================================================
// 实用示例
// ============================================================================

// 安全的数值转换
template<Numeric To, Numeric From>
To safe_cast(From value) {
    return static_cast<To>(value);
}

// 通用的 max 函数
template<typename T>
requires std::totally_ordered<T>
const T& my_max(const T& a, const T& b) {
    return (a > b) ? a : b;
}

// 序列化
template<typename T>
std::string serialize(const T& value) {
    if constexpr (std::same_as<T, bool>) {
        return value ? "true" : "false";
    } else if constexpr (Numeric<T>) {
        return std::to_string(value);
    } else if constexpr (std::same_as<T, std::string>) {
        return "\"" + value + "\"";
    } else if constexpr (Container<T>) {
        std::string result = "[";
        bool first = true;
        for (const auto& item : value) {
            if (!first) result += ", ";
            result += serialize(item);
            first = false;
        }
        return result + "]";
    } else {
        return "[object]";
    }
}

int main() {
    std::cout << "=== Concepts [C++20] ===\n\n";

    // =========================================================================
    // 示例1：基本使用
    // =========================================================================
    std::cout << "--- 示例1：基本使用 ---\n";

    std::cout << "add_v1(1, 2): " << add_v1(1, 2) << "\n";
    std::cout << "add_v1(1.5, 2.5): " << add_v1(1.5, 2.5) << "\n";
    std::cout << "add_v2(10, 20): " << add_v2(10, 20) << "\n";
    std::cout << "add_v3(100, 200): " << add_v3(100, 200) << "\n";

    // 以下会产生清晰的编译错误：
    // add_v1("hello", "world");  // 错误：不满足 integral 或 floating_point

    // =========================================================================
    // 示例2：标准库概念
    // =========================================================================
    std::cout << "\n";
    standard_concepts_demo();

    // =========================================================================
    // 示例3：自定义概念
    // =========================================================================
    std::cout << "\n--- 示例3：自定义概念 ---\n";

    print(42);
    print("Hello");
    print(3.14);

    print_container(std::vector{1, 2, 3, 4, 5});
    print_container(std::string{"Hello"});

    std::cout << "square(5): " << square(5) << "\n";
    std::cout << "square(3.14): " << square(3.14) << "\n";

    print_numeric(42);
    print_numeric(3.14);

    // =========================================================================
    // 示例4：重载解析
    // =========================================================================
    std::cout << "\n--- 示例4：重载解析 ---\n";

    process(3.14);      // 通用
    process(42u);       // 整数（无符号）
    process(42);        // 有符号整数（最特化）

    // =========================================================================
    // 示例5：实用函数
    // =========================================================================
    std::cout << "\n--- 示例5：实用函数 ---\n";

    std::cout << "safe_cast<int>(3.14): " << safe_cast<int>(3.14) << "\n";
    std::cout << "my_max(3, 5): " << my_max(3, 5) << "\n";
    std::cout << "my_max(\"abc\", \"xyz\"): " << my_max(std::string("abc"), std::string("xyz")) << "\n";

    // =========================================================================
    // 示例6：序列化
    // =========================================================================
    std::cout << "\n--- 示例6：序列化 ---\n";

    std::cout << "serialize(true): " << serialize(true) << "\n";
    std::cout << "serialize(42): " << serialize(42) << "\n";
    std::cout << "serialize(3.14): " << serialize(3.14) << "\n";
    std::cout << "serialize(\"hello\"): " << serialize(std::string("hello")) << "\n";
    std::cout << "serialize(vector): " << serialize(std::vector{1, 2, 3}) << "\n";

    return 0;
}

/*
 * 总结：
 *
 * 1. 概念定义语法：
 *    template<typename T>
 *    concept ConceptName = 约束表达式;
 *
 * 2. 使用概念的方式：
 *    template<ConceptName T>           // 作为类型约束
 *    void foo(ConceptName auto x)      // auto 简写
 *    template<typename T> requires C<T> // requires 子句
 *    void foo(T x) requires C<T>       // 尾置 requires
 *
 * 3. requires 表达式：
 *    requires (参数列表) {
 *        简单要求;           // expression;
 *        类型要求;           // typename Type;
 *        复合要求;           // { expr } -> concept;
 *        嵌套要求;           // requires constraint;
 *    }
 *
 * 4. 常用标准库概念：
 *    same_as, derived_from, convertible_to
 *    integral, floating_point, signed_integral, unsigned_integral
 *    equality_comparable, totally_ordered
 *    copyable, movable, regular
 *    invocable, predicate
 *
 * 5. 概念的优点：
 *    - 更清晰的代码意图
 *    - 更好的编译错误信息
 *    - 更简洁的语法（vs SFINAE）
 *    - 支持重载解析（更特化的概念优先）
 */
