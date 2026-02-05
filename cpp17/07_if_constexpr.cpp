/**
 * ============================================================================
 * if constexpr (编译期 if) [C++17]
 * ============================================================================
 * 使用场景：模板中根据类型条件编译不同代码
 * 优势：替代 SFINAE，代码更直观，编译错误更友好
 *
 * 编译：g++ -std=c++17 07_if_constexpr.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include <type_traits>
#include <array>

using namespace std::string_literals;

// ============================================================================
// 旧写法 vs 新写法
// ============================================================================

// 【旧写法】使用 SFINAE（复杂难懂）
template<typename T>
typename std::enable_if<std::is_integral<T>::value, T>::type
process_old(T value) {
    return value * 2;
}

template<typename T>
typename std::enable_if<std::is_floating_point<T>::value, T>::type
process_old(T value) {
    return value / 2;
}

// 如果要处理更多类型，需要更多重载，非常繁琐

// 【新写法】使用 if constexpr（简洁清晰）
template<typename T>
auto process_new(T value) {
    if constexpr (std::is_integral_v<T>) {
        // 这个分支只对整数类型编译
        return value * 2;
    } else if constexpr (std::is_floating_point_v<T>) {
        // 这个分支只对浮点类型编译
        return value / 2;
    } else if constexpr (std::is_same_v<T, std::string>) {
        // 这个分支只对 string 类型编译
        return value + value;
    } else {
        // 其他类型
        return value;
    }
}

// ============================================================================
// 实用示例
// ============================================================================

// 智能打印：根据类型选择输出方式
template<typename T>
void smart_print(const T& value) {
    if constexpr (std::is_pointer_v<T>) {
        if (value) {
            std::cout << "指针 -> " << *value;
        } else {
            std::cout << "nullptr";
        }
    } else if constexpr (std::is_array_v<T>) {
        std::cout << "数组 [";
        for (size_t i = 0; i < std::extent_v<T>; ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << value[i];
        }
        std::cout << "]";
    } else if constexpr (std::is_arithmetic_v<T>) {
        std::cout << "数值: " << value;
    } else if constexpr (std::is_same_v<T, std::string>) {
        std::cout << "字符串: \"" << value << "\"";
    } else {
        std::cout << "其他类型";
    }
    std::cout << "\n";
}

// 获取容器大小（统一接口）
template<typename T>
auto get_size(const T& container) {
    if constexpr (std::is_array_v<T>) {
        return std::extent_v<T>;
    } else if constexpr (requires { container.size(); }) {
        return container.size();
    } else if constexpr (requires { container.length(); }) {
        return container.length();
    } else {
        return 1;  // 单个值
    }
}

// 安全转换
template<typename To, typename From>
auto safe_cast(From value) {
    if constexpr (std::is_same_v<To, From>) {
        return value;  // 同类型，直接返回
    } else if constexpr (std::is_convertible_v<From, To>) {
        return static_cast<To>(value);
    } else {
        static_assert(std::is_convertible_v<From, To>,
                      "Cannot convert between these types");
    }
}

// 序列化为字符串
template<typename T>
std::string to_string_impl(const T& value) {
    if constexpr (std::is_same_v<T, bool>) {
        return value ? "true" : "false";
    } else if constexpr (std::is_arithmetic_v<T>) {
        return std::to_string(value);
    } else if constexpr (std::is_same_v<T, std::string>) {
        return "\"" + value + "\"";
    } else if constexpr (std::is_same_v<T, const char*>) {
        return "\"" + std::string(value) + "\"";
    } else {
        return "[object]";
    }
}

// 检查类型特征
template<typename T>
void print_type_info() {
    std::cout << "类型信息：\n";

    if constexpr (std::is_integral_v<T>) {
        std::cout << "  - 是整数类型\n";
        if constexpr (std::is_signed_v<T>) {
            std::cout << "  - 有符号\n";
        } else {
            std::cout << "  - 无符号\n";
        }
    }

    if constexpr (std::is_floating_point_v<T>) {
        std::cout << "  - 是浮点类型\n";
    }

    if constexpr (std::is_class_v<T>) {
        std::cout << "  - 是类类型\n";
    }

    if constexpr (std::is_pointer_v<T>) {
        std::cout << "  - 是指针类型\n";
    }

    std::cout << "  - 大小: " << sizeof(T) << " 字节\n";
}

// 编译期选择实现
template<bool Debug>
void log_message(const std::string& msg) {
    if constexpr (Debug) {
        std::cout << "[DEBUG] " << msg << "\n";
    }
    // 非 Debug 模式下，这个函数体为空，可能被优化掉
}

int main() {
    std::cout << "=== if constexpr [C++17] ===\n\n";

    // =========================================================================
    // 示例1：基本用法
    // =========================================================================
    std::cout << "--- 示例1：基本用法 ---\n";

    std::cout << "process_new(10):     " << process_new(10) << "\n";      // 20
    std::cout << "process_new(10.0):   " << process_new(10.0) << "\n";    // 5.0
    std::cout << "process_new(\"Hi\"): " << process_new("Hi"s) << "\n";   // HiHi

    // =========================================================================
    // 示例2：智能打印
    // =========================================================================
    std::cout << "\n--- 示例2：智能打印 ---\n";

    int x = 42;
    double d = 3.14;
    int* p = &x;
    int arr[] = {1, 2, 3, 4, 5};
    std::string s = "Hello";

    smart_print(x);
    smart_print(d);
    smart_print(p);
    smart_print(arr);
    smart_print(s);
    smart_print(nullptr);

    // =========================================================================
    // 示例3：统一接口
    // =========================================================================
    std::cout << "\n--- 示例3：统一获取大小 ---\n";

    std::vector<int> vec{1, 2, 3, 4, 5};
    std::string str = "Hello";
    int c_arr[] = {1, 2, 3};
    int single = 42;

    std::cout << "vector size: " << get_size(vec) << "\n";
    std::cout << "string size: " << get_size(str) << "\n";
    std::cout << "C array size: " << get_size(c_arr) << "\n";
    std::cout << "single value size: " << get_size(single) << "\n";

    // =========================================================================
    // 示例4：序列化
    // =========================================================================
    std::cout << "\n--- 示例4：序列化 ---\n";

    std::cout << "bool: " << to_string_impl(true) << "\n";
    std::cout << "int: " << to_string_impl(42) << "\n";
    std::cout << "double: " << to_string_impl(3.14) << "\n";
    std::cout << "string: " << to_string_impl("hello"s) << "\n";
    std::cout << "char*: " << to_string_impl("world") << "\n";

    // =========================================================================
    // 示例5：类型信息
    // =========================================================================
    std::cout << "\n--- 示例5：类型信息 ---\n";

    std::cout << "int:\n";
    print_type_info<int>();

    std::cout << "\nunsigned long:\n";
    print_type_info<unsigned long>();

    std::cout << "\ndouble:\n";
    print_type_info<double>();

    std::cout << "\nstd::string:\n";
    print_type_info<std::string>();

    // =========================================================================
    // 示例6：编译期开关
    // =========================================================================
    std::cout << "\n--- 示例6：编译期开关 ---\n";

    log_message<true>("This is a debug message");
    log_message<false>("This won't be printed");

    // =========================================================================
    // 示例7：与普通 if 的区别
    // =========================================================================
    std::cout << "\n--- 示例7：与普通 if 的区别 ---\n";

    /*
     * 普通 if：两个分支都会被编译，只是运行时选择
     * if constexpr：只有满足条件的分支会被编译
     *
     * 这意味着：
     * 1. 未选择的分支中的代码不需要对当前类型有效
     * 2. 可以在分支中使用只对特定类型有效的操作
     */

    auto demo = []<typename T>(T value) {
        if constexpr (std::is_integral_v<T>) {
            // 只有整数类型才编译这行
            // 如果 T 是 string，这行不会导致编译错误
            return value % 2;
        } else {
            return value;
        }
    };

    std::cout << "demo(10): " << demo(10) << "\n";
    std::cout << "demo(3.14): " << demo(3.14) << "\n";

    return 0;
}

/*
 * 总结：
 *
 * 1. 语法：
 *    if constexpr (condition) {
 *        // 只有 condition 为 true 时才编译
 *    } else if constexpr (condition2) {
 *        // 只有 condition2 为 true 时才编译
 *    } else {
 *        // 其他情况
 *    }
 *
 * 2. 与普通 if 的区别：
 *    - 普通 if：运行时判断，所有分支都编译
 *    - if constexpr：编译期判断，只编译选中的分支
 *
 * 3. 常用的 type_traits：
 *    std::is_integral_v<T>        是否整数
 *    std::is_floating_point_v<T>  是否浮点
 *    std::is_arithmetic_v<T>      是否算术类型
 *    std::is_pointer_v<T>         是否指针
 *    std::is_array_v<T>           是否数组
 *    std::is_class_v<T>           是否类
 *    std::is_same_v<T, U>         类型是否相同
 *    std::is_convertible_v<T, U>  是否可转换
 *
 * 4. 使用场景：
 *    - 根据类型选择不同实现
 *    - 替代 SFINAE
 *    - 模板特化的替代方案
 *    - 编译期开关
 *
 * 5. 注意事项：
 *    - condition 必须是编译期常量
 *    - 未选中的分支不会被实例化
 *    - 不能用于非模板上下文中的类型判断
 */
