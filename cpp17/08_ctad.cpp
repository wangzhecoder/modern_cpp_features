/**
 * ============================================================================
 * 类模板参数推导 (CTAD - Class Template Argument Deduction) [C++17]
 * ============================================================================
 * 使用场景：创建模板对象时自动推导类型
 * 优势：代码更简洁，无需指定模板参数
 *
 * 编译：g++ -std=c++17 08_ctad.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <vector>
#include <map>
#include <array>
#include <tuple>
#include <utility>
#include <string>
#include <memory>
#include <mutex>
#include <optional>
#include <functional>

using namespace std::string_literals;

// ============================================================================
// 自定义模板类的 CTAD
// ============================================================================

// 简单容器
template<typename T>
struct Box {
    T value;

    explicit Box(T v) : value(std::move(v)) {}

    void print() const {
        std::cout << "Box<" << typeid(T).name() << ">: " << value << "\n";
    }
};

// C++17 推导指引（可选，简单情况编译器能自动推导）
template<typename T>
Box(T) -> Box<T>;

// 带有多个参数的模板
template<typename T, typename U>
struct Pair {
    T first;
    U second;

    Pair(T f, U s) : first(std::move(f)), second(std::move(s)) {}
};

// 推导指引
template<typename T, typename U>
Pair(T, U) -> Pair<T, U>;

// 从迭代器推导容器元素类型
template<typename T>
struct SimpleVector {
    std::vector<T> data;

    SimpleVector(std::initializer_list<T> init) : data(init) {}

    // 从迭代器构造
    template<typename Iter>
    SimpleVector(Iter begin, Iter end) : data(begin, end) {}
};

// 推导指引：从初始化列表推导
template<typename T>
SimpleVector(std::initializer_list<T>) -> SimpleVector<T>;

// 推导指引：从迭代器推导
template<typename Iter>
SimpleVector(Iter, Iter) -> SimpleVector<typename std::iterator_traits<Iter>::value_type>;

int main() {
    std::cout << "=== 类模板参数推导 (CTAD) [C++17] ===\n\n";

    // =========================================================================
    // 示例1：标准库类型
    // =========================================================================
    std::cout << "--- 示例1：标准库 CTAD ---\n";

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
    std::cout << "tuple: " << std::get<0>(t1) << ", "
              << std::get<1>(t1) << ", " << std::get<2>(t1) << "\n";
    std::cout << "array size: " << arr.size() << "\n";

    // =========================================================================
    // 示例2：更多标准库示例
    // =========================================================================
    std::cout << "\n--- 示例2：更多标准库 ---\n";

    // optional
    std::optional opt = 42;  // optional<int>
    std::cout << "optional: " << *opt << "\n";

    // map 不能直接 CTAD（需要初始化列表）
    std::map m = {std::pair{"one"s, 1}, {"two"s, 2}};  // map<string, int>
    std::cout << "map[\"one\"]: " << m["one"] << "\n";

    // lock_guard
    std::mutex mtx;
    {
        std::lock_guard lock(mtx);  // lock_guard<std::mutex>
        std::cout << "在锁内\n";
    }

    // unique_ptr（需要 make_unique，不能直接 CTAD）
    auto ptr = std::make_unique<int>(42);
    std::cout << "unique_ptr: " << *ptr << "\n";

    // function
    std::function func = [](int x) { return x * 2; };  // function<int(int)>
    std::cout << "function(21): " << func(21) << "\n";

    // =========================================================================
    // 示例3：自定义类型
    // =========================================================================
    std::cout << "\n--- 示例3：自定义类型 ---\n";

    Box b1(42);           // Box<int>
    Box b2(3.14);         // Box<double>
    Box b3("hello"s);     // Box<string>

    b1.print();
    b2.print();
    b3.print();

    Pair pair1(1, "one"s);  // Pair<int, string>
    std::cout << "Pair: " << pair1.first << ", " << pair1.second << "\n";

    // =========================================================================
    // 示例4：从迭代器推导
    // =========================================================================
    std::cout << "\n--- 示例4：从迭代器推导 ---\n";

    std::vector<double> source{1.1, 2.2, 3.3, 4.4, 5.5};

    SimpleVector sv1{1, 2, 3, 4, 5};  // SimpleVector<int>
    SimpleVector sv2(source.begin(), source.end());  // SimpleVector<double>

    std::cout << "sv1 (from init list): ";
    for (auto x : sv1.data) std::cout << x << " ";
    std::cout << "\n";

    std::cout << "sv2 (from iterators): ";
    for (auto x : sv2.data) std::cout << x << " ";
    std::cout << "\n";

    // =========================================================================
    // 示例5：聚合类型
    // =========================================================================
    std::cout << "\n--- 示例5：聚合类型 ---\n";

    // C++17: 聚合类型可以使用 CTAD（C++20 改进）
    struct Point {
        double x, y;
    };

    // C++17 需要显式指定
    // C++20 可以: Point p{1.0, 2.0};  自动推导

    // =========================================================================
    // 示例6：make_* 函数对比
    // =========================================================================
    std::cout << "\n--- 示例6：make_* vs CTAD ---\n";

    // 【旧写法】使用 make_* 函数
    auto p2_old = std::make_pair(1, "hello"s);
    auto t2_old = std::make_tuple(1, 2.0, "three"s);

    // 【新写法】直接构造
    std::pair p2(1, "hello"s);
    std::tuple t2(1, 2.0, "three"s);

    // make_* 仍然有用的场景：
    // - make_unique / make_shared（智能指针）
    // - 需要完美转发时

    // =========================================================================
    // 示例7：CTAD 的限制
    // =========================================================================
    std::cout << "\n--- 示例7：限制和注意事项 ---\n";

    // 1. 不能部分指定类型
    // std::pair<int> p3(1, "hello");  // 错误！

    // 2. 不能用于 new 表达式（C++17）
    // auto* ptr2 = new std::vector{1, 2, 3};  // C++17 不行

    // 3. 空初始化可能有歧义
    // std::vector v{};  // 错误，无法推导类型

    // 4. 数组衰退问题
    const char* cstr = "hello";
    std::pair p3(cstr, 1);  // pair<const char*, int>，不是 string
    std::cout << "注意：const char* 不会自动转为 string\n";

    // 解决方案：显式转换
    std::pair p4("hello"s, 1);  // pair<string, int>

    return 0;
}

/*
 * 总结：
 *
 * 1. CTAD 允许省略类模板参数：
 *    std::vector v{1, 2, 3};      // 推导为 vector<int>
 *    std::pair p(1, "hello"s);    // 推导为 pair<int, string>
 *
 * 2. 自定义推导指引：
 *    template<typename T>
 *    MyClass(T) -> MyClass<T>;
 *
 * 3. 标准库支持 CTAD 的类型：
 *    - pair, tuple
 *    - vector, array, deque, list
 *    - optional, variant
 *    - function
 *    - lock_guard, unique_lock, scoped_lock
 *    - basic_string, basic_string_view
 *
 * 4. 限制：
 *    - 不能部分指定模板参数
 *    - 空初始化需要有默认参数
 *    - 有歧义时需要显式指定
 *
 * 5. 最佳实践：
 *    - 当类型明显时使用 CTAD
 *    - 当需要明确类型时显式指定
 *    - 使用 string 字面量后缀 "..."s 避免 char* 问题
 */
