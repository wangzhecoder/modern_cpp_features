/**
 * ============================================================================
 * 结构化绑定 (Structured Bindings) [C++17]
 * ============================================================================
 * 使用场景：解构 tuple、pair、数组、结构体
 * 优势：代码更简洁，意图更清晰
 *
 * 编译：g++ -std=c++17 01_structured_bindings.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <map>
#include <tuple>
#include <string>
#include <array>

using namespace std::string_literals;

// 辅助函数：返回 tuple
std::tuple<int, std::string, int> get_user() {
    return std::make_tuple(1, "张三", 25);
}

int main() {
    std::cout << "=== 结构化绑定 [C++17] ===\n\n";

    // =========================================================================
    // 示例1：解构 map 的 pair
    // =========================================================================
    std::cout << "--- 示例1：遍历 map ---\n";
    std::map<std::string, int> scores{{"Alice", 95}, {"Bob", 87}, {"Charlie", 92}};

    // 【旧写法】使用迭代器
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

    // =========================================================================
    // 示例2：解构 tuple
    // =========================================================================
    std::cout << "\n--- 示例2：解构 tuple ---\n";

    // 【旧写法】使用 std::get
    auto user_old = get_user();
    int id_old = std::get<0>(user_old);
    std::string name_old = std::get<1>(user_old);
    int age_old = std::get<2>(user_old);
    std::cout << "旧写法: ID=" << id_old << ", 姓名=" << name_old
              << ", 年龄=" << age_old << "\n";

    // 【新写法】结构化绑定
    auto [id, name, age] = get_user();
    std::cout << "新写法: ID=" << id << ", 姓名=" << name
              << ", 年龄=" << age << "\n";

    // =========================================================================
    // 示例3：解构数组
    // =========================================================================
    std::cout << "\n--- 示例3：解构数组 ---\n";

    int arr[] = {10, 20, 30};
    auto [a, b, c] = arr;  // a=10, b=20, c=30
    std::cout << "C数组解构: " << a << ", " << b << ", " << c << "\n";

    std::array<double, 3> std_arr{1.1, 2.2, 3.3};
    auto [x, y, z] = std_arr;
    std::cout << "std::array解构: " << x << ", " << y << ", " << z << "\n";

    // =========================================================================
    // 示例4：解构自定义结构体
    // =========================================================================
    std::cout << "\n--- 示例4：解构结构体 ---\n";

    struct Point {
        double x, y, z;
    };

    Point p{1.0, 2.0, 3.0};
    auto [px, py, pz] = p;  // 自动解构公有成员
    std::cout << "Point解构: (" << px << ", " << py << ", " << pz << ")\n";

    // =========================================================================
    // 示例5：引用绑定（可修改原值）
    // =========================================================================
    std::cout << "\n--- 示例5：引用绑定 ---\n";

    std::pair<int, std::string> person{25, "李四"};
    std::cout << "修改前: " << person.first << ", " << person.second << "\n";

    auto& [ref_age, ref_name] = person;  // 注意这里是 auto&
    ref_age = 30;
    ref_name = "王五";
    std::cout << "修改后: " << person.first << ", " << person.second << "\n";

    // =========================================================================
    // 示例6：配合 insert 返回值
    // =========================================================================
    std::cout << "\n--- 示例6：配合 insert ---\n";

    std::map<std::string, int> m;

    // insert 返回 pair<iterator, bool>
    auto [iter1, success1] = m.insert({"key1", 100});
    std::cout << "第一次插入: " << (success1 ? "成功" : "失败")
              << ", 值=" << iter1->second << "\n";

    auto [iter2, success2] = m.insert({"key1", 200});  // 重复插入
    std::cout << "第二次插入: " << (success2 ? "成功" : "失败")
              << ", 值=" << iter2->second << "\n";

    return 0;
}

/*
 * 总结：
 *
 * 1. 基本语法：auto [var1, var2, ...] = expression;
 *
 * 2. 支持的类型：
 *    - std::pair
 *    - std::tuple
 *    - std::array / C数组
 *    - 结构体（公有成员）
 *
 * 3. 修饰符：
 *    - auto [a, b] = ...;       // 拷贝
 *    - auto& [a, b] = ...;      // 左值引用
 *    - const auto& [a, b] = ...; // 常量引用
 *    - auto&& [a, b] = ...;     // 转发引用
 *
 * 4. 最佳实践：
 *    - 遍历 map 时使用 const auto& [key, value]
 *    - 需要修改时使用 auto&
 *    - 变量名要有意义，提高可读性
 */
