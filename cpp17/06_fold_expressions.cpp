/**
 * ============================================================================
 * 折叠表达式 (Fold Expressions) [C++17]
 * ============================================================================
 * 使用场景：可变参数模板中的参数展开
 * 优势：代码更简洁，避免递归模板
 *
 * 编译：g++ -std=c++17 06_fold_expressions.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include <type_traits>

// ============================================================================
// 旧写法 vs 新写法：求和
// ============================================================================

// 【旧写法】递归模板（终止条件）
template<typename T>
T sum_old(T t) {
    return t;
}

// 【旧写法】递归展开
template<typename T, typename... Args>
T sum_old(T first, Args... rest) {
    return first + sum_old(rest...);
}

// 【新写法】折叠表达式 - 一行搞定
template<typename... Args>
auto sum_new(Args... args) {
    return (args + ...);  // 一元右折叠
}

// ============================================================================
// 四种折叠形式
// ============================================================================

// 1. 一元右折叠: (pack op ...)
//    展开为: a1 op (a2 op (a3 op a4))
template<typename... Args>
auto unary_right_fold(Args... args) {
    return (args + ...);
}

// 2. 一元左折叠: (... op pack)
//    展开为: ((a1 op a2) op a3) op a4
template<typename... Args>
auto unary_left_fold(Args... args) {
    return (... + args);
}

// 3. 二元右折叠: (pack op ... op init)
//    展开为: a1 op (a2 op (a3 op init))
template<typename... Args>
auto binary_right_fold(Args... args) {
    return (args + ... + 0);  // 0 是初始值
}

// 4. 二元左折叠: (init op ... op pack)
//    展开为: ((init op a1) op a2) op a3
template<typename... Args>
auto binary_left_fold(Args... args) {
    return (0 + ... + args);  // 0 是初始值
}

// ============================================================================
// 实用示例
// ============================================================================

// 打印所有参数（逗号折叠）
template<typename... Args>
void print_all(Args&&... args) {
    ((std::cout << args << " "), ...);
    std::cout << "\n";
}

// 带分隔符打印
template<typename... Args>
void print_with_sep(const std::string& sep, Args&&... args) {
    size_t n = 0;
    ((std::cout << (n++ ? sep : "") << args), ...);
    std::cout << "\n";
}

// 检查所有参数是否满足条件
template<typename... Args>
bool all_positive(Args... args) {
    return ((args > 0) && ...);  // 与折叠
}

// 检查是否有任一参数满足条件
template<typename... Args>
bool any_negative(Args... args) {
    return ((args < 0) || ...);  // 或折叠
}

// 检查所有类型是否相同
template<typename T, typename... Args>
constexpr bool all_same_type() {
    return (std::is_same_v<T, Args> && ...);
}

// 求最大值
template<typename T, typename... Args>
T max_value(T first, Args... args) {
    T result = first;
    ((result = args > result ? args : result), ...);
    return result;
}

// 求最小值
template<typename T, typename... Args>
T min_value(T first, Args... args) {
    T result = first;
    ((result = args < result ? args : result), ...);
    return result;
}

// 添加多个元素到容器
template<typename Container, typename... Args>
void push_back_all(Container& c, Args&&... args) {
    (c.push_back(std::forward<Args>(args)), ...);
}

// 检查值是否在列表中
template<typename T, typename... Args>
bool is_one_of(T value, Args... args) {
    return ((value == args) || ...);
}

// 调用多个函数
template<typename... Funcs>
void call_all(Funcs... funcs) {
    (funcs(), ...);
}

// 字符串拼接
template<typename... Args>
std::string concat(Args&&... args) {
    return (std::string{} + ... + std::forward<Args>(args));
}

int main() {
    std::cout << "=== 折叠表达式 [C++17] ===\n\n";

    // =========================================================================
    // 示例1：基本求和
    // =========================================================================
    std::cout << "--- 示例1：求和 ---\n";

    std::cout << "sum_old(1,2,3,4,5) = " << sum_old(1, 2, 3, 4, 5) << "\n";
    std::cout << "sum_new(1,2,3,4,5) = " << sum_new(1, 2, 3, 4, 5) << "\n";

    // 空参数包需要二元折叠提供初始值
    std::cout << "binary_right_fold() = " << binary_right_fold() << "\n";  // 0
    std::cout << "binary_left_fold() = " << binary_left_fold() << "\n";    // 0

    // =========================================================================
    // 示例2：四种折叠对比
    // =========================================================================
    std::cout << "\n--- 示例2：折叠顺序 ---\n";

    // 对于加法和乘法，顺序无影响
    std::cout << "unary_right: " << unary_right_fold(1, 2, 3, 4) << "\n";
    std::cout << "unary_left:  " << unary_left_fold(1, 2, 3, 4) << "\n";

    // 对于减法，顺序有影响
    // 右折叠: 1 - (2 - (3 - 4)) = 1 - (2 - (-1)) = 1 - 3 = -2
    // 左折叠: ((1 - 2) - 3) - 4 = ((-1) - 3) - 4 = -8
    auto sub_right = [](auto... args) { return (args - ...); };
    auto sub_left = [](auto... args) { return (... - args); };
    std::cout << "减法右折叠(1,2,3,4): " << sub_right(1, 2, 3, 4) << "\n";
    std::cout << "减法左折叠(1,2,3,4): " << sub_left(1, 2, 3, 4) << "\n";

    // =========================================================================
    // 示例3：打印
    // =========================================================================
    std::cout << "\n--- 示例3：打印 ---\n";

    std::cout << "print_all: ";
    print_all("Hello", 42, 3.14, "World");

    std::cout << "print_with_sep(', '): ";
    print_with_sep(", ", "apple", "banana", "cherry");

    // =========================================================================
    // 示例4：逻辑运算
    // =========================================================================
    std::cout << "\n--- 示例4：逻辑运算 ---\n";

    std::cout << std::boolalpha;
    std::cout << "all_positive(1, 2, 3): " << all_positive(1, 2, 3) << "\n";
    std::cout << "all_positive(1, -2, 3): " << all_positive(1, -2, 3) << "\n";
    std::cout << "any_negative(1, 2, 3): " << any_negative(1, 2, 3) << "\n";
    std::cout << "any_negative(1, -2, 3): " << any_negative(1, -2, 3) << "\n";

    // =========================================================================
    // 示例5：类型检查
    // =========================================================================
    std::cout << "\n--- 示例5：类型检查 ---\n";

    std::cout << "all_same_type<int, int, int>: "
              << all_same_type<int, int, int>() << "\n";
    std::cout << "all_same_type<int, int, double>: "
              << all_same_type<int, int, double>() << "\n";

    // =========================================================================
    // 示例6：最大最小值
    // =========================================================================
    std::cout << "\n--- 示例6：最大最小值 ---\n";

    std::cout << "max_value(3, 1, 4, 1, 5, 9): " << max_value(3, 1, 4, 1, 5, 9) << "\n";
    std::cout << "min_value(3, 1, 4, 1, 5, 9): " << min_value(3, 1, 4, 1, 5, 9) << "\n";

    // =========================================================================
    // 示例7：容器操作
    // =========================================================================
    std::cout << "\n--- 示例7：容器操作 ---\n";

    std::vector<int> vec;
    push_back_all(vec, 1, 2, 3, 4, 5);

    std::cout << "push_back_all 结果: ";
    for (int x : vec) std::cout << x << " ";
    std::cout << "\n";

    // =========================================================================
    // 示例8：值检查
    // =========================================================================
    std::cout << "\n--- 示例8：值检查 ---\n";

    int x = 3;
    std::cout << "is_one_of(3, 1,2,3,4,5): " << is_one_of(x, 1, 2, 3, 4, 5) << "\n";
    std::cout << "is_one_of(9, 1,2,3,4,5): " << is_one_of(9, 1, 2, 3, 4, 5) << "\n";

    // =========================================================================
    // 示例9：调用多个函数
    // =========================================================================
    std::cout << "\n--- 示例9：调用多个函数 ---\n";

    auto f1 = []() { std::cout << "f1 "; };
    auto f2 = []() { std::cout << "f2 "; };
    auto f3 = []() { std::cout << "f3 "; };

    std::cout << "call_all: ";
    call_all(f1, f2, f3);
    std::cout << "\n";

    // =========================================================================
    // 示例10：字符串拼接
    // =========================================================================
    std::cout << "\n--- 示例10：字符串拼接 ---\n";

    using namespace std::string_literals;
    auto result = concat("Hello"s, " ", "World"s, "!");
    std::cout << "concat 结果: " << result << "\n";

    return 0;
}

/*
 * 总结：
 *
 * 1. 四种折叠形式：
 *    (pack op ...)      一元右折叠: a op (b op c)
 *    (... op pack)      一元左折叠: (a op b) op c
 *    (pack op ... op init)  二元右折叠: a op (b op init)
 *    (init op ... op pack)  二元左折叠: (init op a) op b
 *
 * 2. 常用运算符：
 *    +  -  *  /  %      算术
 *    && ||              逻辑
 *    ,                  逗号（常用于打印、调用）
 *    == != < > <= >=    比较
 *    & | ^              位运算
 *
 * 3. 空参数包：
 *    && 折叠空包 = true
 *    || 折叠空包 = false
 *    ,  折叠空包 = void()
 *    其他需要二元折叠提供初始值
 *
 * 4. 使用场景：
 *    - 求和、求积
 *    - 打印所有参数
 *    - 逻辑判断（全部/任一满足）
 *    - 批量调用函数
 *    - 批量操作容器
 */
