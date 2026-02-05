/**
 * ============================================================================
 * C++ 现代特性速查指南 (C++17/20/23)
 * ============================================================================
 *
 * 本文件通过【旧写法】vs【新写法】对比，帮助快速掌握现代C++特性
 * 每个特性都标注了：
 *   - 引入版本
 *   - 使用场景
 *   - 优势说明
 *
 * 编译命令：
 *   C++17: g++ -std=c++17 modern_cpp_features.cpp -o demo
 *   C++20: g++ -std=c++20 modern_cpp_features.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <optional>
#include <variant>
#include <any>
#include <tuple>
#include <algorithm>
#include <numeric>
#include <filesystem>
#include <string_view>
#include <array>
#include <memory>
#include <functional>
#include <type_traits>
#include <iomanip>
#include <sstream>

// C++20 headers (部分编译器可能不支持)
#if __cplusplus >= 202002L
#include <ranges>
#include <span>
#include <concepts>
#include <numbers>
#include <bit>
#include <source_location>
#endif

// C++20 format (部分编译器可能不支持)
#if __has_include(<format>)
#include <format>
#define HAS_FORMAT 1
#else
#define HAS_FORMAT 0
#endif

namespace fs = std::filesystem;
using namespace std::string_literals;  // 启用 "xxx"s 字符串字面量

/**
 * ============================================================================
 * 第一章：结构化绑定 (Structured Bindings) [C++17]
 * ============================================================================
 * 使用场景：解构 tuple、pair、数组、结构体
 * 优势：代码更简洁，意图更清晰
 */
namespace structured_bindings {

// 辅助函数：返回 tuple
std::tuple<int, std::string, int> get_user() {
    return std::make_tuple(1, "张三", 25);
}

void demo() {
    std::cout << "\n=== 结构化绑定 [C++17] ===\n";

    // ----- 示例1：解构 pair -----
    std::map<std::string, int> scores{{"Alice", 95}, {"Bob", 87}};

    // 【旧写法】
    std::cout << "旧写法:\n";
    for (std::map<std::string, int>::iterator it = scores.begin();
         it != scores.end(); ++it) {
        std::cout << "  " << it->first << ": " << it->second << "\n";
    }

    // 【新写法】直接解构为 name 和 score
    std::cout << "新写法:\n";
    for (const auto& [name, score] : scores) {
        std::cout << "  " << name << ": " << score << "\n";
    }

    // ----- 示例2：解构 tuple -----
    // 【旧写法】
    auto user_old = get_user();
    int id_old = std::get<0>(user_old);
    std::string name_old = std::get<1>(user_old);
    int age_old = std::get<2>(user_old);
    std::cout << "旧写法: ID=" << id_old << ", 姓名=" << name_old
              << ", 年龄=" << age_old << "\n";

    // 【新写法】
    auto [id, name, age] = get_user();
    std::cout << "新写法: ID=" << id << ", 姓名=" << name
              << ", 年龄=" << age << "\n";

    // ----- 示例3：解构数组 -----
    int arr[] = {1, 2, 3};
    auto [a, b, c] = arr;  // a=1, b=2, c=3
    std::cout << "数组解构: " << a << ", " << b << ", " << c << "\n";

    // ----- 示例4：解构自定义结构体 -----
    struct Point { double x, y, z; };
    Point p{1.0, 2.0, 3.0};
    auto [x, y, z] = p;  // 自动解构公有成员
    std::cout << "结构体解构: (" << x << ", " << y << ", " << z << ")\n";
}

} // namespace structured_bindings


/**
 * ============================================================================
 * 第二章：if/switch 初始化语句 [C++17]
 * ============================================================================
 * 使用场景：在条件判断前初始化变量，限制变量作用域
 * 优势：变量作用域更小，代码更紧凑
 */
namespace init_statements {

void demo() {
    std::cout << "\n=== if/switch 初始化语句 [C++17] ===\n";

    std::map<std::string, int> config{{"timeout", 30}, {"retries", 3}};

    // ----- 示例1：if 初始化 -----
    // 【旧写法】变量在外部作用域
    {
        auto it = config.find("timeout");
        if (it != config.end()) {
            std::cout << "旧写法 - 找到: " << it->second << "\n";
        }
        // it 在这里仍然可见，污染作用域
    }

    // 【新写法】变量只在 if 块内可见
    if (auto it = config.find("timeout"); it != config.end()) {
        std::cout << "新写法 - 找到: " << it->second << "\n";
    }
    // it 在这里不可见，作用域更干净

    // ----- 示例2：配合结构化绑定 -----
    if (auto [iter, success] = config.insert({"max_conn", 100}); success) {
        std::cout << "插入成功: " << iter->first << " = " << iter->second << "\n";
    } else {
        std::cout << "键已存在\n";
    }

    // ----- 示例3：switch 初始化 -----
    enum class Status { OK, Error, Pending };
    auto get_status = []() { return Status::OK; };

    switch (Status s = get_status(); s) {
        case Status::OK:      std::cout << "状态: 正常\n"; break;
        case Status::Error:   std::cout << "状态: 错误\n"; break;
        case Status::Pending: std::cout << "状态: 等待中\n"; break;
    }
}

} // namespace init_statements


/**
 * ============================================================================
 * 第三章：std::optional [C++17]
 * ============================================================================
 * 使用场景：函数可能返回空值，替代指针/特殊值表示"无"
 * 优势：类型安全，语义清晰，避免空指针
 */
namespace optional_demo {

// 【旧写法】使用指针表示"无结果"
int* find_old(std::vector<int>& v, int target) {
    for (auto& x : v) {
        if (x == target) return &x;
    }
    return nullptr;  // 返回空指针表示未找到
}

// 【新写法】使用 optional
std::optional<int> find_new(const std::vector<int>& v, int target) {
    for (auto x : v) {
        if (x == target) return x;  // 隐式构造 optional
    }
    return std::nullopt;  // 明确表示"无值"
}

void demo() {
    std::cout << "\n=== std::optional [C++17] ===\n";

    std::vector<int> nums{1, 2, 3, 4, 5};

    // 使用 optional
    if (auto result = find_new(nums, 3); result) {
        std::cout << "找到: " << *result << "\n";  // 用 * 解引用
    }

    if (auto result = find_new(nums, 99); !result) {
        std::cout << "未找到 99\n";
    }

    // value_or：提供默认值
    auto val = find_new(nums, 99).value_or(-1);
    std::cout << "未找到时的默认值: " << val << "\n";

    // 链式操作
    std::optional<std::string> name = "Hello";
    if (name.has_value()) {
        std::cout << "长度: " << name->length() << "\n";
    }

    // emplace 和 reset
    std::optional<int> opt;
    std::cout << "初始状态 has_value: " << std::boolalpha << opt.has_value() << "\n";
    opt.emplace(42);
    std::cout << "emplace 后: " << *opt << "\n";
    opt.reset();
    std::cout << "reset 后 has_value: " << opt.has_value() << "\n";
}

} // namespace optional_demo


/**
 * ============================================================================
 * 第四章：std::variant [C++17]
 * ============================================================================
 * 使用场景：类型安全的联合体，替代 union 和多态
 * 优势：编译期类型检查，无需虚函数开销
 */
namespace variant_demo {

// 定义 Result 类型：可以存储 int、double 或 string
using Result = std::variant<int, double, std::string>;

void demo() {
    std::cout << "\n=== std::variant [C++17] ===\n";

    Result r = 42;          // 存储 int
    std::cout << "存储 int: " << std::get<int>(r) << "\n";

    r = 3.14;               // 现在存储 double
    std::cout << "存储 double: " << std::get<double>(r) << "\n";

    r = "hello"s;           // 现在存储 string
    std::cout << "存储 string: " << std::get<std::string>(r) << "\n";

    // 方式1：std::get（需要知道确切类型，否则抛异常）
    try {
        std::cout << std::get<int>(r) << "\n";  // 会抛异常
    } catch (const std::bad_variant_access& e) {
        std::cout << "类型不匹配，捕获异常\n";
    }

    // 方式2：std::get_if（返回指针，更安全）
    if (auto* s = std::get_if<std::string>(&r)) {
        std::cout << "get_if 成功，是字符串: " << *s << "\n";
    }

    // 方式3：std::visit（最强大，模式匹配）
    r = 100;
    std::visit([](auto&& arg) {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, int>) {
            std::cout << "visit: int = " << arg << "\n";
        } else if constexpr (std::is_same_v<T, double>) {
            std::cout << "visit: double = " << arg << "\n";
        } else {
            std::cout << "visit: string = " << arg << "\n";
        }
    }, r);

    // index() 获取当前类型索引
    std::cout << "当前类型索引: " << r.index() << "\n";  // 0=int, 1=double, 2=string
}

} // namespace variant_demo


/**
 * ============================================================================
 * 第五章：std::string_view [C++17]
 * ============================================================================
 * 使用场景：只读字符串引用，避免不必要的拷贝
 * 优势：零拷贝，高性能，可处理各种字符串类型
 */
namespace string_view_demo {

// 【旧写法】接受 const string&，如果传 char* 会构造临时对象
void print_old(const std::string& s) {
    std::cout << "旧写法: " << s << "\n";
}

// 【新写法】使用 string_view，零拷贝
void print_new(std::string_view sv) {
    std::cout << "新写法: " << sv << "\n";
}

void demo() {
    std::cout << "\n=== std::string_view [C++17] ===\n";

    std::string str = "Hello, World!";
    const char* cstr = "Hello, C-String!";

    // string_view 可以接受任何字符串类型，无需拷贝
    print_new(str);         // 从 std::string
    print_new(cstr);        // 从 const char*
    print_new("literal");   // 从字符串字面量

    // 子串操作（零拷贝！）
    std::string_view sv = str;
    auto sub = sv.substr(0, 5);  // 不会分配内存！
    std::cout << "子串 (零拷贝): " << sub << "\n";

    // 常用方法
    std::cout << "长度: " << sv.length() << "\n";
    std::cout << "首字符: " << sv.front() << "\n";
    std::cout << "是否为空: " << std::boolalpha << sv.empty() << "\n";

    // remove_prefix / remove_suffix
    std::string_view sv2 = "<<<content>>>";
    sv2.remove_prefix(3);  // 移除前3个字符
    sv2.remove_suffix(3);  // 移除后3个字符
    std::cout << "去除前后缀: " << sv2 << "\n";

    // ⚠️ 注意：string_view 不拥有数据，注意悬空引用
    // std::string_view bad = std::string("temp");  // 危险！临时对象被销毁
}

} // namespace string_view_demo


/**
 * ============================================================================
 * 第六章：折叠表达式 (Fold Expressions) [C++17]
 * ============================================================================
 * 使用场景：可变参数模板中的参数展开
 * 优势：代码更简洁，避免递归模板
 */
namespace fold_expressions {

// 【旧写法】递归模板终止条件
template<typename T>
T sum_old(T t) { return t; }

// 【旧写法】递归展开
template<typename T, typename... Args>
T sum_old(T first, Args... rest) {
    return first + sum_old(rest...);
}

// 【新写法】折叠表达式 - 一行搞定
template<typename... Args>
auto sum_new(Args... args) {
    return (args + ...);  // 一元右折叠: a + (b + (c + d))
}

// 打印所有参数
template<typename... Args>
void print_all(Args&&... args) {
    ((std::cout << args << " "), ...);  // 逗号折叠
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

void demo() {
    std::cout << "\n=== 折叠表达式 [C++17] ===\n";

    std::cout << "sum_old(1,2,3,4,5) = " << sum_old(1, 2, 3, 4, 5) << "\n";
    std::cout << "sum_new(1,2,3,4,5) = " << sum_new(1, 2, 3, 4, 5) << "\n";

    std::cout << "print_all: ";
    print_all("Hello", 42, 3.14, "World");

    std::cout << "all_positive(1,2,3): " << std::boolalpha
              << all_positive(1, 2, 3) << "\n";
    std::cout << "all_positive(1,-2,3): " << all_positive(1, -2, 3) << "\n";
    std::cout << "any_negative(1,2,-3): " << any_negative(1, 2, -3) << "\n";
}

} // namespace fold_expressions


/**
 * ============================================================================
 * 第七章：if constexpr (编译期 if) [C++17]
 * ============================================================================
 * 使用场景：模板中根据类型条件编译不同代码
 * 优势：替代 SFINAE，代码更直观
 */
namespace if_constexpr_demo {

// 【旧写法】使用 SFINAE (复杂难懂)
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

// 【新写法】使用 if constexpr (简洁清晰)
template<typename T>
auto process_new(T value) {
    if constexpr (std::is_integral_v<T>) {
        return value * 2;  // 整数：乘2
    } else if constexpr (std::is_floating_point_v<T>) {
        return value / 2;  // 浮点：除2
    } else if constexpr (std::is_same_v<T, std::string>) {
        return value + value;  // 字符串：拼接
    } else {
        return value;      // 其他：原样返回
    }
}

// 实用示例：根据类型选择不同的输出方式
template<typename T>
void smart_print(const T& value) {
    std::cout << "smart_print: ";
    if constexpr (std::is_pointer_v<T>) {
        if (value) std::cout << "*ptr = " << *value;
        else std::cout << "nullptr";
    } else if constexpr (std::is_arithmetic_v<T>) {
        std::cout << "数值 = " << value;
    } else {
        std::cout << "其他 = " << value;
    }
    std::cout << "\n";
}

void demo() {
    std::cout << "\n=== if constexpr [C++17] ===\n";

    std::cout << "process_new(10): " << process_new(10) << "\n";      // 20
    std::cout << "process_new(10.0): " << process_new(10.0) << "\n";  // 5.0
    std::cout << "process_new(\"Hi\"s): " << process_new("Hi"s) << "\n"; // HiHi

    int x = 42;
    smart_print(x);
    smart_print(&x);
    smart_print("hello");
}

} // namespace if_constexpr_demo


/**
 * ============================================================================
 * 第八章：类模板参数推导 (CTAD) [C++17]
 * ============================================================================
 * 使用场景：创建模板对象时自动推导类型
 * 优势：代码更简洁，无需指定模板参数
 */
namespace ctad_demo {

// 自定义模板类
template<typename T>
struct Wrapper {
    T value;
    explicit Wrapper(T v) : value(std::move(v)) {}
};

// C++17 推导指引（可选，简单情况编译器能自动推导）
template<typename T>
Wrapper(T) -> Wrapper<T>;

void demo() {
    std::cout << "\n=== 类模板参数推导 (CTAD) [C++17] ===\n";

    // ----- 标准库示例 -----
    // 【旧写法】必须指定类型
    std::pair<int, std::string> p1_old(1, "hello");
    std::vector<int> v1_old{1, 2, 3};
    std::tuple<int, double, std::string> t1_old(1, 2.0, "three");

    // 【新写法】自动推导
    std::pair p1(1, "hello"s);           // pair<int, string>
    std::vector v1{1, 2, 3};             // vector<int>
    std::tuple t1(1, 2.0, "three"s);     // tuple<int, double, string>
    std::array arr{1, 2, 3, 4, 5};       // array<int, 5>

    std::cout << "pair: " << p1.first << ", " << p1.second << "\n";
    std::cout << "vector size: " << v1.size() << "\n";
    std::cout << "tuple: " << std::get<0>(t1) << ", " << std::get<1>(t1)
              << ", " << std::get<2>(t1) << "\n";
    std::cout << "array size: " << arr.size() << "\n";

    // ----- 自定义类的 CTAD -----
    Wrapper w1(42);           // Wrapper<int>
    Wrapper w2("hello"s);     // Wrapper<string>
    std::cout << "Wrapper<int>: " << w1.value << "\n";
    std::cout << "Wrapper<string>: " << w2.value << "\n";
}

} // namespace ctad_demo


/**
 * ============================================================================
 * 第九章：std::filesystem [C++17]
 * ============================================================================
 * 使用场景：文件系统操作
 * 优势：跨平台，类型安全，功能完整
 */
namespace filesystem_demo {

void demo() {
    std::cout << "\n=== std::filesystem [C++17] ===\n";

    // 【旧写法】使用 POSIX API 或 Boost.Filesystem
    // stat(), opendir(), readdir() 等...

    // 【新写法】使用 std::filesystem
    fs::path current = fs::current_path();
    std::cout << "当前路径: " << current << "\n";

    // 路径操作
    fs::path file = current / "test" / "file.txt";  // 用 / 拼接路径
    std::cout << "完整路径: " << file << "\n";
    std::cout << "文件名: " << file.filename() << "\n";
    std::cout << "扩展名: " << file.extension() << "\n";
    std::cout << "父目录: " << file.parent_path() << "\n";
    std::cout << "stem(无扩展名): " << file.stem() << "\n";

    // 文件检查
    std::cout << "\n--- 文件检查 ---\n";
    if (fs::exists(current)) {
        std::cout << "路径存在: " << current << "\n";
        if (fs::is_directory(current)) {
            std::cout << "是目录\n";
        }
    }

    // 遍历目录（仅显示前5个）
    std::cout << "\n--- 目录内容 (前5个) ---\n";
    int count = 0;
    for (const auto& entry : fs::directory_iterator(current)) {
        if (++count > 5) break;
        std::cout << "  ";
        if (entry.is_directory()) std::cout << "[DIR] ";
        else std::cout << "[FILE] ";
        std::cout << entry.path().filename();
        if (entry.is_regular_file()) {
            std::cout << " (" << entry.file_size() << " bytes)";
        }
        std::cout << "\n";
    }

    // 其他常用操作（仅展示API，不实际执行）
    std::cout << "\n--- 其他常用API ---\n";
    std::cout << "fs::create_directory(path)   // 创建目录\n";
    std::cout << "fs::create_directories(path) // 递归创建\n";
    std::cout << "fs::copy(src, dst)           // 复制\n";
    std::cout << "fs::remove(path)             // 删除\n";
    std::cout << "fs::rename(old, new)         // 重命名\n";
    std::cout << "fs::file_size(path)          // 获取大小\n";
    std::cout << "fs::space(path)              // 磁盘空间\n";
}

} // namespace filesystem_demo


/**
 * ============================================================================
 * 第十章：std::any [C++17]
 * ============================================================================
 * 使用场景：存储任意类型的值
 * 优势：类型安全的 void*，支持值语义
 */
namespace any_demo {

void demo() {
    std::cout << "\n=== std::any [C++17] ===\n";

    std::any a;
    std::cout << "初始状态 has_value: " << std::boolalpha << a.has_value() << "\n";

    a = 42;
    std::cout << "存储 int: " << std::any_cast<int>(a) << "\n";
    std::cout << "type name: " << a.type().name() << "\n";

    a = 3.14;
    std::cout << "存储 double: " << std::any_cast<double>(a) << "\n";

    a = "hello"s;
    std::cout << "存储 string: " << std::any_cast<std::string>(a) << "\n";

    // 安全转换
    try {
        std::cout << std::any_cast<int>(a) << "\n";  // 会抛异常
    } catch (const std::bad_any_cast& e) {
        std::cout << "类型不匹配，捕获 bad_any_cast\n";
    }

    // 使用指针形式（不抛异常）
    if (auto* p = std::any_cast<std::string>(&a)) {
        std::cout << "指针形式转换成功: " << *p << "\n";
    }

    // reset
    a.reset();
    std::cout << "reset 后 has_value: " << a.has_value() << "\n";
}

} // namespace any_demo


#if __cplusplus >= 202002L
/**
 * ============================================================================
 * 第十一章：Ranges 库 [C++20]
 * ============================================================================
 * 使用场景：数据处理管道，替代 STL 算法链
 * 优势：惰性求值，可组合，代码更清晰
 */
namespace ranges_demo {

void demo() {
    std::cout << "\n=== Ranges [C++20] ===\n";

    std::vector<int> nums{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // 【旧写法】STL 算法链（需要中间容器）
    {
        std::vector<int> filtered;
        std::copy_if(nums.begin(), nums.end(),
                     std::back_inserter(filtered),
                     [](int x) { return x % 2 == 0; });

        std::vector<int> transformed;
        std::transform(filtered.begin(), filtered.end(),
                       std::back_inserter(transformed),
                       [](int x) { return x * x; });

        int sum = std::accumulate(transformed.begin(), transformed.end(), 0);
        std::cout << "旧写法 - 偶数平方和: " << sum << "\n";
    }

    // 【新写法】Ranges 管道（惰性，无中间容器）
    {
        namespace rv = std::ranges::views;

        auto result = nums
            | rv::filter([](int x) { return x % 2 == 0; })  // 筛选偶数
            | rv::transform([](int x) { return x * x; });   // 平方

        int sum = 0;
        for (int x : result) sum += x;
        std::cout << "新写法 - 偶数平方和: " << sum << "\n";
    }

    // 更多 views 示例
    namespace rv = std::ranges::views;
    std::cout << "\n--- 常用 views ---\n";

    // take: 取前 N 个
    std::cout << "take(3): ";
    for (int x : nums | rv::take(3)) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // drop: 跳过前 N 个
    std::cout << "drop(7): ";
    for (int x : nums | rv::drop(7)) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // reverse: 反转
    std::cout << "reverse | take(3): ";
    for (int x : nums | rv::reverse | rv::take(3)) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // iota: 生成序列
    std::cout << "iota(1,6): ";
    for (int x : rv::iota(1, 6)) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // keys/values: 提取 map 的键/值
    std::map<std::string, int> scores{{"Alice", 95}, {"Bob", 87}, {"Charlie", 92}};
    std::cout << "map keys: ";
    for (const auto& name : scores | rv::keys) {
        std::cout << name << " ";
    }
    std::cout << "\n";

    std::cout << "map values: ";
    for (int score : scores | rv::values) {
        std::cout << score << " ";
    }
    std::cout << "\n";

    // 组合示例
    std::cout << "filter+transform+take: ";
    for (int x : rv::iota(1, 100)
                 | rv::filter([](int x) { return x % 3 == 0; })
                 | rv::transform([](int x) { return x * 2; })
                 | rv::take(5)) {
        std::cout << x << " ";  // 6 12 18 24 30
    }
    std::cout << "\n";
}

} // namespace ranges_demo


/**
 * ============================================================================
 * 第十二章：Concepts (概念) [C++20]
 * ============================================================================
 * 使用场景：约束模板参数，提供更好的错误信息
 * 优势：替代 SFINAE，代码更清晰，编译错误更友好
 */
namespace concepts_demo {

// 【新写法1】requires 子句
template<typename T>
requires std::integral<T> || std::floating_point<T>
T add_v1(T a, T b) {
    return a + b;
}

// 【新写法2】概念作为类型约束
template<std::integral T>
T double_it(T x) {
    return x * 2;
}

// 【新写法3】auto 简写（最简洁）
auto triple_it(std::integral auto x) {
    return x * 3;
}

// 自定义概念：可打印
template<typename T>
concept Printable = requires(T t) {
    { std::cout << t } -> std::same_as<std::ostream&>;
};

// 自定义概念：容器
template<typename T>
concept Container = requires(T c) {
    { c.begin() };
    { c.end() };
    { c.size() } -> std::convertible_to<std::size_t>;
};

// 使用自定义概念
void print_value(Printable auto const& value) {
    std::cout << "Printable: " << value << "\n";
}

template<Container C>
void print_container(const C& c) {
    std::cout << "Container [" << c.size() << "]: ";
    for (const auto& item : c) {
        std::cout << item << " ";
    }
    std::cout << "\n";
}

void demo() {
    std::cout << "\n=== Concepts [C++20] ===\n";

    std::cout << "add_v1(1, 2): " << add_v1(1, 2) << "\n";
    std::cout << "add_v1(1.5, 2.5): " << add_v1(1.5, 2.5) << "\n";
    std::cout << "double_it(21): " << double_it(21) << "\n";
    std::cout << "triple_it(14): " << triple_it(14) << "\n";

    print_value(42);
    print_value("Hello Concepts");
    print_value(3.14);

    print_container(std::vector{1, 2, 3, 4, 5});
    print_container(std::array{10, 20, 30});

    // 编译错误会更清晰（取消注释会报错）：
    // add_v1("hello", "world");  // 错误：不满足 integral 或 floating_point
}

} // namespace concepts_demo


/**
 * ============================================================================
 * 第十三章：三路比较运算符 (<=>) [C++20]
 * ============================================================================
 * 使用场景：自定义类型的比较操作
 * 优势：一行代码生成所有比较运算符
 */
namespace spaceship_demo {

// 【旧写法】手动实现所有比较运算符
struct PointOld {
    int x, y;

    bool operator==(const PointOld& other) const {
        return x == other.x && y == other.y;
    }
    bool operator!=(const PointOld& other) const {
        return !(*this == other);
    }
    bool operator<(const PointOld& other) const {
        return std::tie(x, y) < std::tie(other.x, other.y);
    }
    bool operator<=(const PointOld& other) const {
        return !(other < *this);
    }
    bool operator>(const PointOld& other) const {
        return other < *this;
    }
    bool operator>=(const PointOld& other) const {
        return !(*this < other);
    }
};

// 【新写法】使用 <=> 运算符
struct Point {
    int x, y;

    // 一行搞定所有 6 个比较运算符！
    auto operator<=>(const Point&) const = default;
};

// 自定义比较逻辑
struct Version {
    int major, minor, patch;

    // 自定义三路比较
    std::strong_ordering operator<=>(const Version& other) const {
        if (auto cmp = major <=> other.major; cmp != 0) return cmp;
        if (auto cmp = minor <=> other.minor; cmp != 0) return cmp;
        return patch <=> other.patch;
    }

    // == 需要单独声明（或使用 default）
    bool operator==(const Version&) const = default;
};

void demo() {
    std::cout << "\n=== 三路比较 <=> [C++20] ===\n";

    Point p1{1, 2}, p2{1, 3}, p3{1, 2};
    std::cout << std::boolalpha;
    std::cout << "p1{1,2} == p2{1,3}: " << (p1 == p2) << "\n";
    std::cout << "p1{1,2} == p3{1,2}: " << (p1 == p3) << "\n";
    std::cout << "p1{1,2} < p2{1,3}: " << (p1 < p2) << "\n";
    std::cout << "p1{1,2} >= p2{1,3}: " << (p1 >= p2) << "\n";

    Version v1{1, 2, 3}, v2{1, 2, 4}, v3{2, 0, 0};
    std::cout << "\nVersion 比较:\n";
    std::cout << "v1{1.2.3} < v2{1.2.4}: " << (v1 < v2) << "\n";
    std::cout << "v1{1.2.3} < v3{2.0.0}: " << (v1 < v3) << "\n";
    std::cout << "v2{1.2.4} == v2: " << (v2 == v2) << "\n";
}

} // namespace spaceship_demo


/**
 * ============================================================================
 * 第十四章：std::span [C++20]
 * ============================================================================
 * 使用场景：引用连续内存区域，统一处理数组和向量
 * 优势：零拷贝，可处理任意连续容器
 */
namespace span_demo {

// 【旧写法】需要传指针和长度
void print_old(const int* arr, size_t len) {
    std::cout << "旧写法: ";
    for (size_t i = 0; i < len; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}

// 【新写法】使用 span
void print_new(std::span<const int> data) {
    std::cout << "新写法: ";
    for (int x : data) {
        std::cout << x << " ";
    }
    std::cout << "\n";
}

// 固定大小的 span（编译期检查）
void print_three(std::span<const int, 3> data) {
    std::cout << "固定3个: ";
    for (int x : data) {
        std::cout << x << " ";
    }
    std::cout << "\n";
}

void demo() {
    std::cout << "\n=== std::span [C++20] ===\n";

    int c_array[] = {1, 2, 3, 4, 5};
    std::vector<int> vec{6, 7, 8, 9, 10};
    std::array<int, 5> std_arr{11, 12, 13, 14, 15};

    // 旧写法
    print_old(c_array, 5);
    print_old(vec.data(), vec.size());

    // 新写法：同一个函数可以处理所有类型
    std::cout << "\n同一函数处理不同容器:\n";
    print_new(c_array);
    print_new(vec);
    print_new(std_arr);

    // 子视图（零拷贝）
    std::cout << "\n子视图操作:\n";
    std::span full(vec);
    std::cout << "subspan(1,3): ";
    for (int x : full.subspan(1, 3)) std::cout << x << " ";
    std::cout << "\n";

    std::cout << "first(2): ";
    for (int x : full.first(2)) std::cout << x << " ";
    std::cout << "\n";

    std::cout << "last(2): ";
    for (int x : full.last(2)) std::cout << x << " ";
    std::cout << "\n";

    // 固定大小
    print_three(std::span<const int, 3>(c_array, 3));
}

} // namespace span_demo


/**
 * ============================================================================
 * 第十五章：数学常量 (std::numbers) [C++20]
 * ============================================================================
 */
namespace math_constants {

void demo() {
    std::cout << "\n=== 数学常量 [C++20] ===\n";

    // 【旧写法】自定义常量
    constexpr double PI_OLD = 3.14159265358979323846;
    constexpr double E_OLD = 2.71828182845904523536;
    std::cout << "旧写法 PI: " << PI_OLD << "\n";

    // 【新写法】标准库常量
    std::cout << std::setprecision(15);
    std::cout << "std::numbers::pi = " << std::numbers::pi << "\n";
    std::cout << "std::numbers::e = " << std::numbers::e << "\n";
    std::cout << "std::numbers::sqrt2 = " << std::numbers::sqrt2 << "\n";
    std::cout << "std::numbers::sqrt3 = " << std::numbers::sqrt3 << "\n";
    std::cout << "std::numbers::ln2 = " << std::numbers::ln2 << "\n";
    std::cout << "std::numbers::ln10 = " << std::numbers::ln10 << "\n";
    std::cout << "std::numbers::phi (黄金比例) = " << std::numbers::phi << "\n";

    // 不同精度
    std::cout << "\n不同精度:\n";
    std::cout << "pi (float): " << std::numbers::pi_v<float> << "\n";
    std::cout << "pi (double): " << std::numbers::pi_v<double> << "\n";
    std::cout << "pi (long double): " << std::numbers::pi_v<long double> << "\n";
}

} // namespace math_constants


/**
 * ============================================================================
 * 第十六章：位操作 [C++20]
 * ============================================================================
 */
namespace bit_operations {

void demo() {
    std::cout << "\n=== 位操作 [C++20] ===\n";

    unsigned int n = 0b10110100;  // 180
    std::cout << "n = 0b10110100 (180)\n";
    std::cout << "popcount (1的个数): " << std::popcount(n) << "\n";
    std::cout << "countl_zero (前导0): " << std::countl_zero(n) << "\n";
    std::cout << "countr_zero (尾部0): " << std::countr_zero(n) << "\n";
    std::cout << "countl_one (前导1): " << std::countl_one(n) << "\n";

    std::cout << "\n2的幂相关:\n";
    std::cout << "has_single_bit(8): " << std::boolalpha << std::has_single_bit(8u) << "\n";
    std::cout << "has_single_bit(7): " << std::has_single_bit(7u) << "\n";
    std::cout << "bit_ceil(5): " << std::bit_ceil(5u) << "\n";   // 8
    std::cout << "bit_floor(5): " << std::bit_floor(5u) << "\n"; // 4
    std::cout << "bit_width(5): " << std::bit_width(5u) << "\n"; // 3

    // 旋转
    unsigned char byte = 0b10110001;
    std::cout << "\n位旋转 (0b10110001):\n";
    std::cout << "rotl(byte, 2): " << static_cast<int>(std::rotl(byte, 2)) << "\n";
    std::cout << "rotr(byte, 2): " << static_cast<int>(std::rotr(byte, 2)) << "\n";
}

} // namespace bit_operations


/**
 * ============================================================================
 * 第十七章：source_location [C++20]
 * ============================================================================
 * 使用场景：日志、调试、断言
 * 优势：替代 __FILE__, __LINE__ 宏
 */
namespace source_location_demo {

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
    std::cout << "\n=== source_location [C++20] ===\n";

    LOG_OLD("旧写法日志");
    log_new("新写法日志");

    // 获取当前位置信息
    auto loc = std::source_location::current();
    std::cout << "\n当前位置信息:\n";
    std::cout << "  文件: " << loc.file_name() << "\n";
    std::cout << "  行号: " << loc.line() << "\n";
    std::cout << "  列号: " << loc.column() << "\n";
    std::cout << "  函数: " << loc.function_name() << "\n";
}

} // namespace source_location_demo
#endif // C++20


/**
 * ============================================================================
 * 第十八章：Lambda 表达式增强 [C++14/17/20]
 * ============================================================================
 */
namespace lambda_demo {

void demo() {
    std::cout << "\n=== Lambda 增强 [C++14/17/20] ===\n";

    // ----- C++11: 基础 lambda -----
    auto add_11 = [](int a, int b) { return a + b; };
    std::cout << "C++11 lambda: " << add_11(1, 2) << "\n";

    // ----- C++14: 泛型 lambda -----
    auto add_14 = [](auto a, auto b) { return a + b; };
    std::cout << "C++14 泛型 lambda (int): " << add_14(1, 2) << "\n";
    std::cout << "C++14 泛型 lambda (double): " << add_14(1.5, 2.5) << "\n";
    std::cout << "C++14 泛型 lambda (string): " << add_14("Hello"s, " World"s) << "\n";

    // ----- C++14: 初始化捕获 -----
    auto ptr = std::make_unique<int>(42);
    auto use_ptr = [p = std::move(ptr)]() {
        return *p;
    };
    std::cout << "C++14 初始化捕获: " << use_ptr() << "\n";

    // ----- C++17: constexpr lambda -----
    auto square = [](int x) constexpr { return x * x; };
    constexpr int sq = square(5);  // 编译期计算
    std::cout << "C++17 constexpr lambda: " << sq << "\n";

    // ----- C++17: *this 捕获 -----
    // [*this] 可以拷贝捕获对象本身，避免悬空引用

#if __cplusplus >= 202002L
    // ----- C++20: 模板 lambda -----
    auto print_type = []<typename T>(T value) {
        if constexpr (std::is_integral_v<T>) {
            std::cout << "C++20 模板 lambda: 整数 " << value << "\n";
        } else {
            std::cout << "C++20 模板 lambda: 其他 " << value << "\n";
        }
    };
    print_type(42);
    print_type(3.14);

    // ----- C++20: 无捕获 lambda 可默认构造 -----
    auto f1 = [](int x) { return x * 2; };
    decltype(f1) f2;  // C++20 允许！C++17 会报错
    f2 = f1;
    std::cout << "C++20 默认构造 lambda: " << f2(21) << "\n";
#endif
}

} // namespace lambda_demo


/**
 * ============================================================================
 * 第十九章：指定初始化 (Designated Initializers) [C++20]
 * ============================================================================
 */
#if __cplusplus >= 202002L
namespace designated_init {

struct Config {
    int timeout = 30;
    int retries = 3;
    bool verbose = false;
    std::string host = "localhost";
    int port = 8080;
};

struct Point3D {
    double x = 0;
    double y = 0;
    double z = 0;
};

void demo() {
    std::cout << "\n=== 指定初始化 [C++20] ===\n";

    // 【旧写法】必须按顺序初始化（容易出错）
    Config c1_old{60, 5, true, "example.com", 443};

    // 【新写法】指定成员名（清晰明了）
    Config c1{
        .timeout = 60,
        .retries = 5,
        .verbose = true,
        .host = "example.com",
        .port = 443
    };

    std::cout << "c1.timeout: " << c1.timeout << "\n";
    std::cout << "c1.host: " << c1.host << "\n";

    // 只初始化部分成员，其他使用默认值
    Config c2{
        .timeout = 120,
        .verbose = true
    };

    std::cout << "\n部分初始化:\n";
    std::cout << "c2.timeout: " << c2.timeout << "\n";
    std::cout << "c2.retries (default): " << c2.retries << "\n";
    std::cout << "c2.verbose: " << std::boolalpha << c2.verbose << "\n";
    std::cout << "c2.host (default): " << c2.host << "\n";
    std::cout << "c2.port (default): " << c2.port << "\n";

    // 更清晰的点初始化
    Point3D origin{};  // 全部默认值
    Point3D p{.x = 1.0, .y = 2.0};  // z 使用默认值
    std::cout << "\nPoint3D: (" << p.x << ", " << p.y << ", " << p.z << ")\n";
}

} // namespace designated_init
#endif


/**
 * ============================================================================
 * 第二十章：constexpr 增强 [C++17/20]
 * ============================================================================
 */
namespace constexpr_demo {

// C++11: 只能有 return 语句
constexpr int factorial_11(int n) {
    return n <= 1 ? 1 : n * factorial_11(n - 1);
}

// C++14: 可以有循环和局部变量
constexpr int factorial_14(int n) {
    int result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}

// C++17: constexpr if
template<typename T>
constexpr auto type_size() {
    if constexpr (std::is_pointer_v<T>) {
        return sizeof(void*);
    } else {
        return sizeof(T);
    }
}

// C++20: constexpr std::vector 和 std::string
#if __cplusplus >= 202002L
constexpr int sum_array() {
    std::array arr{1, 2, 3, 4, 5};
    int sum = 0;
    for (int x : arr) sum += x;
    return sum;
}

// consteval: 强制编译期执行
consteval int must_be_constexpr(int n) {
    return n * n;
}
#endif

void demo() {
    std::cout << "\n=== constexpr 增强 [C++17/20] ===\n";

    constexpr int f5_11 = factorial_11(5);
    constexpr int f5_14 = factorial_14(5);
    std::cout << "5! (C++11 style) = " << f5_11 << "\n";
    std::cout << "5! (C++14 style) = " << f5_14 << "\n";

    constexpr auto int_size = type_size<int>();
    constexpr auto ptr_size = type_size<int*>();
    std::cout << "type_size<int>() = " << int_size << "\n";
    std::cout << "type_size<int*>() = " << ptr_size << "\n";

#if __cplusplus >= 202002L
    constexpr int sum = sum_array();
    std::cout << "constexpr array sum = " << sum << "\n";

    constexpr int sq = must_be_constexpr(7);
    std::cout << "consteval 7^2 = " << sq << "\n";

    // 以下会编译错误（取消注释测试）：
    // int x = 5;
    // int y = must_be_constexpr(x);  // 错误：x 不是编译期常量
#endif
}

} // namespace constexpr_demo


/**
 * ============================================================================
 * 第二十一章：实用小特性汇总
 * ============================================================================
 */
namespace misc_features {

// [[nodiscard]] 示例
[[nodiscard]] int important_calculation() {
    return 42;
}

// [[nodiscard]] 带消息 (C++20)
#if __cplusplus >= 202002L
[[nodiscard("Error code must be handled")]]
int operation_with_error() {
    return 0;  // 0 = success
}
#endif

void demo() {
    std::cout << "\n=== 其他实用特性 ===\n";

    // ----- [[nodiscard]] [C++17] -----
    // 提醒调用者不要忽略返回值
    // important_calculation();  // 编译警告：忽略了返回值
    [[maybe_unused]] auto result = important_calculation();  // OK
    std::cout << "[[nodiscard]] result: " << result << "\n";

    // ----- [[maybe_unused]] [C++17] -----
    [[maybe_unused]] int debug_only = 123;  // 不会警告未使用

#if __cplusplus >= 202002L
    // ----- [[likely]] / [[unlikely]] [C++20] -----
    int x = 42;
    if (x > 0) [[likely]] {
        std::cout << "[[likely]] 分支\n";
    } else [[unlikely]] {
        std::cout << "[[unlikely]] 分支\n";
    }

    // ----- std::to_array [C++20] -----
    auto arr = std::to_array({1, 2, 3, 4, 5});
    static_assert(arr.size() == 5);
    std::cout << "std::to_array size: " << arr.size() << "\n";

    // ----- contains() 方法 [C++20] -----
    std::map<std::string, int> m{{"one", 1}, {"two", 2}};
    // 【旧写法】
    if (m.find("one") != m.end()) { /* ... */ }
    // 【新写法】
    if (m.contains("one")) {
        std::cout << "map.contains(\"one\"): true\n";
    }

    // ----- starts_with / ends_with / contains [C++20] -----
    std::string s = "Hello, World!";
    std::cout << "\"" << s << "\"\n";
    std::cout << "  starts_with(\"Hello\"): " << std::boolalpha
              << s.starts_with("Hello") << "\n";
    std::cout << "  ends_with(\"!\"): " << s.ends_with("!") << "\n";
    std::cout << "  contains(\"World\"): " << s.contains("World") << "\n";

    // ----- std::erase / std::erase_if [C++20] -----
    std::vector<int> v{1, 2, 3, 2, 4, 2, 5};
    std::cout << "\n原始 vector: ";
    for (int n : v) std::cout << n << " ";
    std::cout << "\n";

    // 【旧写法】erase-remove idiom
    // v.erase(std::remove(v.begin(), v.end(), 2), v.end());

    // 【新写法】
    std::erase(v, 2);  // 直接删除所有 2
    std::cout << "erase(v, 2): ";
    for (int n : v) std::cout << n << " ";
    std::cout << "\n";

    std::erase_if(v, [](int x) { return x > 3; });
    std::cout << "erase_if(>3): ";
    for (int n : v) std::cout << n << " ";
    std::cout << "\n";

    // ----- std::ssize [C++20] -----
    std::vector<int> vec{1, 2, 3};
    // 【旧写法】可能有符号/无符号比较警告
    // for (int i = 0; i < vec.size(); ++i) { ... }
    // 【新写法】
    for (std::ptrdiff_t i = 0; i < std::ssize(vec); ++i) {
        std::cout << "vec[" << i << "] = " << vec[i] << "\n";
    }

    // ----- std::midpoint / std::lerp [C++20] -----
    std::cout << "\nstd::midpoint(10, 20) = " << std::midpoint(10, 20) << "\n";
    std::cout << "std::lerp(0, 10, 0.3) = " << std::lerp(0.0, 10.0, 0.3) << "\n";
    std::cout << "std::lerp(0, 10, 0.5) = " << std::lerp(0.0, 10.0, 0.5) << "\n";
#endif
}

} // namespace misc_features


/**
 * ============================================================================
 * 第二十二章：常用编程范式对比
 * ============================================================================
 */
namespace patterns_comparison {

void demo() {
    std::cout << "\n=== 常用编程范式对比 ===\n";

    std::vector<int> nums{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    std::cout << "原始数据: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << "\n\n";

    // ----- 求和 -----
    std::cout << "--- 求和 ---\n";

    // 方式1：手动循环
    int sum1 = 0;
    for (size_t i = 0; i < nums.size(); ++i) {
        sum1 += nums[i];
    }
    std::cout << "手动循环: " << sum1 << "\n";

    // 方式2：range-for
    int sum2 = 0;
    for (int x : nums) {
        sum2 += x;
    }
    std::cout << "range-for: " << sum2 << "\n";

    // 方式3：算法
    int sum3 = std::accumulate(nums.begin(), nums.end(), 0);
    std::cout << "std::accumulate: " << sum3 << "\n";

    // ----- 查找 -----
    std::cout << "\n--- 查找 5 ---\n";

    // 方式1：手动循环
    bool found1 = false;
    for (int x : nums) {
        if (x == 5) { found1 = true; break; }
    }
    std::cout << "手动循环: " << std::boolalpha << found1 << "\n";

    // 方式2：算法
    bool found2 = std::find(nums.begin(), nums.end(), 5) != nums.end();
    std::cout << "std::find: " << found2 << "\n";

#if __cplusplus >= 202002L
    // 方式3：ranges
    bool found3 = std::ranges::find(nums, 5) != nums.end();
    std::cout << "std::ranges::find: " << found3 << "\n";
#endif

    // ----- 过滤+转换 -----
    std::cout << "\n--- 筛选偶数并平方 ---\n";

    // 方式1：手动循环
    std::vector<int> result1;
    for (int x : nums) {
        if (x % 2 == 0) {
            result1.push_back(x * x);
        }
    }
    std::cout << "手动循环: ";
    for (int n : result1) std::cout << n << " ";
    std::cout << "\n";

    // 方式2：算法（需要中间容器）
    std::vector<int> filtered;
    std::copy_if(nums.begin(), nums.end(), std::back_inserter(filtered),
                 [](int x) { return x % 2 == 0; });
    std::vector<int> result2;
    std::transform(filtered.begin(), filtered.end(), std::back_inserter(result2),
                   [](int x) { return x * x; });
    std::cout << "STL 算法: ";
    for (int n : result2) std::cout << n << " ";
    std::cout << "\n";

#if __cplusplus >= 202002L
    // 方式3：Ranges（惰性，无中间容器）
    std::cout << "Ranges:   ";
    for (int x : nums
                 | std::views::filter([](int x) { return x % 2 == 0; })
                 | std::views::transform([](int x) { return x * x; })) {
        std::cout << x << " ";
    }
    std::cout << "\n";
#endif
}

} // namespace patterns_comparison


/**
 * ============================================================================
 * 第二十三章：std::format [C++20]
 * ============================================================================
 */
#if HAS_FORMAT
namespace format_demo {

void demo() {
    std::cout << "\n=== std::format [C++20] ===\n";

    int age = 25;
    double pi = 3.14159265358979;
    std::string name = "张三";

    // 【旧写法1】printf
    printf("printf: 姓名=%s, 年龄=%d, PI=%.2f\n", name.c_str(), age, pi);

    // 【旧写法2】stringstream
    std::ostringstream oss;
    oss << "stringstream: 姓名=" << name << ", 年龄=" << age
        << ", PI=" << std::fixed << std::setprecision(2) << pi;
    std::cout << oss.str() << "\n";

    // 【新写法】std::format
    auto str = std::format("std::format: 姓名={}, 年龄={}, PI={:.2f}", name, age, pi);
    std::cout << str << "\n";

    // 位置参数
    std::cout << std::format("位置参数: {1} {0} {1}\n", "A", "B");

    // 对齐和填充
    std::cout << std::format("左对齐:   |{:<10}|\n", "left");
    std::cout << std::format("右对齐:   |{:>10}|\n", "right");
    std::cout << std::format("居中:     |{:^10}|\n", "center");
    std::cout << std::format("填充:     |{:*^10}|\n", "fill");

    // 数字格式化
    int num = 42;
    std::cout << std::format("数字格式: 十进制={}, 十六进制={:x}, 八进制={:o}, 二进制={:b}\n",
                             num, num, num, num);
}

} // namespace format_demo
#endif


/**
 * ============================================================================
 * 主函数：运行所有示例
 * ============================================================================
 */
int main() {
    std::cout << "╔════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║           C++ 现代特性速查指南 (C++17/20/23)                     ║\n";
    std::cout << "║                                                                ║\n";
    std::cout << "║  编译: g++ -std=c++20 modern_cpp_features.cpp -o demo          ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════════╝\n";

    std::cout << "\n========== C++17 特性 ==========\n";
    structured_bindings::demo();
    init_statements::demo();
    optional_demo::demo();
    variant_demo::demo();
    string_view_demo::demo();
    fold_expressions::demo();
    if_constexpr_demo::demo();
    ctad_demo::demo();
    filesystem_demo::demo();
    any_demo::demo();

#if __cplusplus >= 202002L
    std::cout << "\n\n========== C++20 特性 ==========\n";
    ranges_demo::demo();
    concepts_demo::demo();
    spaceship_demo::demo();
    span_demo::demo();
    math_constants::demo();
    bit_operations::demo();
    source_location_demo::demo();
    designated_init::demo();
#if HAS_FORMAT
    format_demo::demo();
#endif
#endif

    std::cout << "\n\n========== 通用特性 ==========\n";
    lambda_demo::demo();
    constexpr_demo::demo();
    misc_features::demo();
    patterns_comparison::demo();

    std::cout << "\n========== 演示结束 ==========\n";

    return 0;
}
