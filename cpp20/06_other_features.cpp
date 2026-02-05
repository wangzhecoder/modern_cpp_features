/**
 * ============================================================================
 * C++20 其他实用特性汇总
 * ============================================================================
 * 包含：指定初始化、source_location、数学常量、位操作、lambda增强等
 *
 * 编译：g++ -std=c++20 06_other_features.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <array>
#include <numbers>
#include <bit>
#include <source_location>
#include <cmath>
#include <numeric>
#include <type_traits>

// ============================================================================
// 1. 指定初始化 (Designated Initializers)
// ============================================================================
namespace designated_init {

struct Config {
    int timeout = 30;
    int retries = 3;
    bool verbose = false;
    std::string host = "localhost";
    int port = 8080;
};

void demo() {
    std::cout << "--- 指定初始化 ---\n";

    // 【旧写法】必须按顺序（容易出错）
    Config c1_old{60, 5, true, "example.com", 443};

    // 【新写法】指定成员名（清晰明了）
    Config c1{
        .timeout = 60,
        .retries = 5,
        .verbose = true,
        .host = "example.com",
        .port = 443
    };
    std::cout << "c1.host: " << c1.host << "\n";

    // 只初始化部分成员
    Config c2{
        .timeout = 120,
        .verbose = true
        // 其他使用默认值
    };
    std::cout << "c2.timeout: " << c2.timeout
              << ", c2.retries(default): " << c2.retries << "\n";
}

} // namespace designated_init


// ============================================================================
// 2. source_location（替代 __FILE__, __LINE__）
// ============================================================================
namespace source_loc {

// 【旧写法】使用宏
#define LOG_OLD(msg) \
    std::cout << "[OLD] " << __FILE__ << ":" << __LINE__ << " - " << msg << "\n"

// 【新写法】使用 source_location
void log_new(std::string_view msg,
             const std::source_location& loc = std::source_location::current()) {
    std::cout << "[NEW] " << loc.file_name() << ":" << loc.line()
              << " (" << loc.function_name() << ") - " << msg << "\n";
}

void demo() {
    std::cout << "\n--- source_location ---\n";

    LOG_OLD("旧写法日志");
    log_new("新写法日志");

    auto loc = std::source_location::current();
    std::cout << "当前位置:\n";
    std::cout << "  文件: " << loc.file_name() << "\n";
    std::cout << "  行号: " << loc.line() << "\n";
    std::cout << "  列号: " << loc.column() << "\n";
    std::cout << "  函数: " << loc.function_name() << "\n";
}

} // namespace source_loc


// ============================================================================
// 3. 数学常量 (std::numbers)
// ============================================================================
namespace math_consts {

void demo() {
    std::cout << "\n--- 数学常量 ---\n";

    // 【旧写法】自定义
    constexpr double PI_OLD = 3.14159265358979323846;

    // 【新写法】标准库
    std::cout << "pi:      " << std::numbers::pi << "\n";
    std::cout << "e:       " << std::numbers::e << "\n";
    std::cout << "sqrt2:   " << std::numbers::sqrt2 << "\n";
    std::cout << "sqrt3:   " << std::numbers::sqrt3 << "\n";
    std::cout << "ln2:     " << std::numbers::ln2 << "\n";
    std::cout << "ln10:    " << std::numbers::ln10 << "\n";
    std::cout << "phi:     " << std::numbers::phi << " (黄金比例)\n";

    // 不同精度
    std::cout << "\n不同精度的 pi:\n";
    std::cout << "  float:       " << std::numbers::pi_v<float> << "\n";
    std::cout << "  double:      " << std::numbers::pi_v<double> << "\n";
    std::cout << "  long double: " << std::numbers::pi_v<long double> << "\n";
}

} // namespace math_consts


// ============================================================================
// 4. 位操作函数
// ============================================================================
namespace bit_ops {

void demo() {
    std::cout << "\n--- 位操作函数 ---\n";

    unsigned int n = 0b10110100;  // 180
    std::cout << "n = 0b10110100 (180)\n";

    // 计数
    std::cout << "popcount:    " << std::popcount(n) << " (1的个数)\n";
    std::cout << "countl_zero: " << std::countl_zero(n) << " (前导0)\n";
    std::cout << "countr_zero: " << std::countr_zero(n) << " (尾部0)\n";
    std::cout << "countl_one:  " << std::countl_one(n) << " (前导1)\n";
    std::cout << "countr_one:  " << std::countr_one(n) << " (尾部1)\n";

    // 2的幂相关
    std::cout << "\n2的幂:\n";
    std::cout << "has_single_bit(8):  " << std::boolalpha
              << std::has_single_bit(8u) << "\n";
    std::cout << "has_single_bit(7):  " << std::has_single_bit(7u) << "\n";
    std::cout << "bit_ceil(5):  " << std::bit_ceil(5u) << " (向上取2的幂)\n";
    std::cout << "bit_floor(5): " << std::bit_floor(5u) << " (向下取2的幂)\n";
    std::cout << "bit_width(5): " << std::bit_width(5u) << " (表示5需要的位数)\n";

    // 旋转
    unsigned char byte = 0b10110001;
    std::cout << "\n位旋转 (byte=0b10110001):\n";
    std::cout << "rotl(2): " << static_cast<int>(std::rotl(byte, 2)) << "\n";
    std::cout << "rotr(2): " << static_cast<int>(std::rotr(byte, 2)) << "\n";

    // bit_cast（类型安全的位转换）
    float f = 3.14f;
    auto bits = std::bit_cast<uint32_t>(f);
    std::cout << "\nbit_cast:\n";
    std::cout << "float 3.14 的位表示: 0x" << std::hex << bits << std::dec << "\n";
}

} // namespace bit_ops


// ============================================================================
// 5. 容器新方法
// ============================================================================
namespace container_methods {

void demo() {
    std::cout << "\n--- 容器新方法 ---\n";

    // contains() - map/set
    std::map<std::string, int> m{{"one", 1}, {"two", 2}};

    // 【旧写法】
    if (m.find("one") != m.end()) { /* ... */ }

    // 【新写法】
    std::cout << "map.contains(\"one\"): " << std::boolalpha
              << m.contains("one") << "\n";
    std::cout << "map.contains(\"three\"): " << m.contains("three") << "\n";

    // starts_with / ends_with / contains - string
    std::string s = "Hello, World!";
    std::cout << "\nstring \"" << s << "\":\n";
    std::cout << "  starts_with(\"Hello\"): " << s.starts_with("Hello") << "\n";
    std::cout << "  ends_with(\"!\"): " << s.ends_with("!") << "\n";
    std::cout << "  contains(\"World\"): " << s.contains("World") << "\n";
    std::cout << "  contains(\"xyz\"): " << s.contains("xyz") << "\n";

    // erase / erase_if
    std::vector<int> v{1, 2, 3, 2, 4, 2, 5};
    std::cout << "\nvector 原始: ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";

    // 【旧写法】erase-remove idiom
    // v.erase(std::remove(v.begin(), v.end(), 2), v.end());

    // 【新写法】
    std::erase(v, 2);
    std::cout << "erase(2) 后: ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";

    std::erase_if(v, [](int x) { return x > 3; });
    std::cout << "erase_if(>3) 后: ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";

    // ssize - 有符号 size
    std::cout << "\n有符号 size:\n";
    std::cout << "  ssize(v): " << std::ssize(v) << "\n";
}

} // namespace container_methods


// ============================================================================
// 6. 数值工具
// ============================================================================
namespace numeric_utils {

void demo() {
    std::cout << "\n--- 数值工具 ---\n";

    // midpoint - 安全的中点计算
    std::cout << "midpoint(10, 20): " << std::midpoint(10, 20) << "\n";
    std::cout << "midpoint(1, 10000000): " << std::midpoint(1, 10000000) << "\n";

    // lerp - 线性插值
    std::cout << "\nlerp 线性插值:\n";
    std::cout << "  lerp(0, 10, 0.0): " << std::lerp(0.0, 10.0, 0.0) << "\n";
    std::cout << "  lerp(0, 10, 0.5): " << std::lerp(0.0, 10.0, 0.5) << "\n";
    std::cout << "  lerp(0, 10, 1.0): " << std::lerp(0.0, 10.0, 1.0) << "\n";
    std::cout << "  lerp(0, 10, 0.3): " << std::lerp(0.0, 10.0, 0.3) << "\n";

    // to_array
    auto arr = std::to_array({1, 2, 3, 4, 5});
    std::cout << "\nto_array 大小: " << arr.size() << "\n";
}

} // namespace numeric_utils


// ============================================================================
// 7. Lambda 增强
// ============================================================================
namespace lambda_enhancements {

void demo() {
    std::cout << "\n--- Lambda 增强 ---\n";

    // 模板 lambda
    auto print_type = []<typename T>(T value) {
        if constexpr (std::is_integral_v<T>) {
            std::cout << "模板lambda: 整数 " << value << "\n";
        } else {
            std::cout << "模板lambda: 其他 " << value << "\n";
        }
    };
    print_type(42);
    print_type(3.14);

    // 无捕获 lambda 可默认构造
    auto f1 = [](int x) { return x * 2; };
    decltype(f1) f2;  // C++20 允许！
    f2 = f1;
    std::cout << "默认构造 lambda: " << f2(21) << "\n";

    // consteval lambda（编译期）
    auto square = [](int x) consteval { return x * x; };
    constexpr int result = square(5);
    std::cout << "consteval lambda: " << result << "\n";

    // lambda 可以在 unevaluated context 中使用
    using Func = decltype([](int x) { return x * 2; });
}

} // namespace lambda_enhancements


// ============================================================================
// 8. 属性增强
// ============================================================================
namespace attributes {

[[nodiscard("重要的返回值，不要忽略")]]
int important_result() {
    return 42;
}

void demo() {
    std::cout << "\n--- 属性增强 ---\n";

    // [[likely]] / [[unlikely]]
    int x = 42;
    if (x > 0) [[likely]] {
        std::cout << "[[likely]] 分支\n";
    } else [[unlikely]] {
        std::cout << "[[unlikely]] 分支\n";
    }

    // [[nodiscard]] 带消息
    [[maybe_unused]] int result = important_result();
    std::cout << "[[nodiscard]] 结果: " << result << "\n";

    // [[no_unique_address]] - 空类优化
    struct Empty {};
    struct WithEmpty {
        [[no_unique_address]] Empty e;
        int value;
    };
    std::cout << "WithEmpty 大小: " << sizeof(WithEmpty) << "\n";
}

} // namespace attributes


// ============================================================================
// 9. constexpr 增强
// ============================================================================
namespace constexpr_enhancements {

// C++20: constexpr 可以有更多操作
constexpr int sum_array() {
    std::array arr{1, 2, 3, 4, 5};
    int sum = 0;
    for (int x : arr) sum += x;
    return sum;
}

// consteval: 强制编译期
consteval int must_be_compile_time(int n) {
    return n * n;
}

// constinit: 静态变量编译期初始化
// constinit int global_value = 42;  // 需要在全局作用域

void demo() {
    std::cout << "\n--- constexpr 增强 ---\n";

    constexpr int sum = sum_array();
    std::cout << "constexpr array sum: " << sum << "\n";

    constexpr int sq = must_be_compile_time(7);
    std::cout << "consteval 7^2: " << sq << "\n";

    // 以下会编译错误：
    // int x = 5;
    // int y = must_be_compile_time(x);  // x 不是编译期常量
}

} // namespace constexpr_enhancements


// ============================================================================
// 主函数
// ============================================================================
int main() {
    std::cout << "=== C++20 其他特性 ===\n\n";

    designated_init::demo();
    source_loc::demo();
    math_consts::demo();
    bit_ops::demo();
    container_methods::demo();
    numeric_utils::demo();
    lambda_enhancements::demo();
    attributes::demo();
    constexpr_enhancements::demo();

    return 0;
}

/*
 * 总结：
 *
 * 1. 指定初始化：
 *    Config c{.timeout = 60, .verbose = true};
 *
 * 2. source_location：
 *    替代 __FILE__, __LINE__ 宏
 *
 * 3. 数学常量 (std::numbers)：
 *    pi, e, sqrt2, ln2, phi 等
 *
 * 4. 位操作：
 *    popcount, countl_zero, has_single_bit
 *    bit_ceil, bit_floor, bit_width
 *    rotl, rotr, bit_cast
 *
 * 5. 容器新方法：
 *    map.contains(), string.starts_with()
 *    std::erase(), std::erase_if()
 *
 * 6. 数值工具：
 *    std::midpoint(), std::lerp()
 *    std::to_array()
 *
 * 7. Lambda 增强：
 *    模板 lambda []<typename T>(T x)
 *    consteval lambda
 *    默认构造无捕获 lambda
 *
 * 8. 属性：
 *    [[likely]], [[unlikely]]
 *    [[nodiscard("message")]]
 *    [[no_unique_address]]
 *
 * 9. constexpr 增强：
 *    consteval（强制编译期）
 *    constinit（静态初始化）
 */
