/**
 * ============================================================================
 * 三路比较运算符 (<=>) [C++20]
 * ============================================================================
 * 使用场景：自定义类型的比较操作
 * 优势：一行代码生成所有比较运算符
 *
 * 编译：g++ -std=c++20 03_spaceship.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <compare>
#include <string>
#include <vector>
#include <set>
#include <algorithm>

// ============================================================================
// 旧写法 vs 新写法
// ============================================================================

// 【旧写法】手动实现所有比较运算符
struct PointOld {
    int x, y;

    bool operator==(const PointOld& o) const { return x == o.x && y == o.y; }
    bool operator!=(const PointOld& o) const { return !(*this == o); }
    bool operator<(const PointOld& o) const {
        return x < o.x || (x == o.x && y < o.y);
    }
    bool operator<=(const PointOld& o) const { return !(o < *this); }
    bool operator>(const PointOld& o) const { return o < *this; }
    bool operator>=(const PointOld& o) const { return !(*this < o); }
};

// 【新写法】一行搞定
struct Point {
    int x, y;

    // 默认的三路比较，自动生成所有 6 个运算符
    auto operator<=>(const Point&) const = default;
};

// ============================================================================
// 三种比较类型
// ============================================================================

// 1. strong_ordering（强排序）
//    - 等价的元素是不可区分的
//    - 如：整数比较
struct StrongExample {
    int value;
    std::strong_ordering operator<=>(const StrongExample&) const = default;
};

// 2. weak_ordering（弱排序）
//    - 等价的元素可能不完全相同
//    - 如：不区分大小写的字符串比较
struct CaseInsensitiveString {
    std::string str;

    std::weak_ordering operator<=>(const CaseInsensitiveString& other) const {
        // 忽略大小写比较
        auto to_lower = [](char c) { return std::tolower(c); };

        auto it1 = str.begin();
        auto it2 = other.str.begin();

        while (it1 != str.end() && it2 != other.str.end()) {
            char c1 = to_lower(*it1++);
            char c2 = to_lower(*it2++);
            if (c1 < c2) return std::weak_ordering::less;
            if (c1 > c2) return std::weak_ordering::greater;
        }

        if (str.size() < other.str.size()) return std::weak_ordering::less;
        if (str.size() > other.str.size()) return std::weak_ordering::greater;
        return std::weak_ordering::equivalent;
    }

    bool operator==(const CaseInsensitiveString& other) const {
        return (*this <=> other) == 0;
    }
};

// 3. partial_ordering（偏序）
//    - 某些元素可能无法比较
//    - 如：浮点数（NaN 与任何值都不可比）
struct OptionalInt {
    int value;
    bool has_value;

    std::partial_ordering operator<=>(const OptionalInt& other) const {
        if (!has_value && !other.has_value) return std::partial_ordering::equivalent;
        if (!has_value || !other.has_value) return std::partial_ordering::unordered;
        if (value < other.value) return std::partial_ordering::less;
        if (value > other.value) return std::partial_ordering::greater;
        return std::partial_ordering::equivalent;
    }

    bool operator==(const OptionalInt& other) const {
        if (!has_value && !other.has_value) return true;
        if (!has_value || !other.has_value) return false;
        return value == other.value;
    }
};

// ============================================================================
// 自定义比较逻辑
// ============================================================================

struct Version {
    int major, minor, patch;

    // 自定义三路比较
    std::strong_ordering operator<=>(const Version& other) const {
        // 先比较 major
        if (auto cmp = major <=> other.major; cmp != 0) return cmp;
        // 再比较 minor
        if (auto cmp = minor <=> other.minor; cmp != 0) return cmp;
        // 最后比较 patch
        return patch <=> other.patch;
    }

    // == 默认生成
    bool operator==(const Version&) const = default;
};

// 有多个成员，只比较部分
struct Person {
    std::string name;
    int age;
    std::string address;  // 不参与比较

    // 只比较 name 和 age
    auto operator<=>(const Person& other) const {
        if (auto cmp = name <=> other.name; cmp != 0) return cmp;
        return age <=> other.age;
    }

    bool operator==(const Person& other) const {
        return name == other.name && age == other.age;
    }
};

// 继承情况
struct Base {
    int base_value;
    auto operator<=>(const Base&) const = default;
};

struct Derived : Base {
    int derived_value;

    auto operator<=>(const Derived& other) const {
        // 先比较基类
        if (auto cmp = Base::operator<=>(other); cmp != 0) return cmp;
        // 再比较派生类成员
        return derived_value <=> other.derived_value;
    }

    bool operator==(const Derived&) const = default;
};

// ============================================================================
// 与不同类型比较
// ============================================================================

struct Meters {
    double value;

    // 与自己比较
    auto operator<=>(const Meters&) const = default;

    // 与 double 比较
    std::partial_ordering operator<=>(double other) const {
        return value <=> other;
    }

    bool operator==(double other) const {
        return value == other;
    }
};

int main() {
    std::cout << "=== 三路比较 <=> [C++20] ===\n\n";
    std::cout << std::boolalpha;

    // =========================================================================
    // 示例1：默认比较
    // =========================================================================
    std::cout << "--- 示例1：默认比较 ---\n";

    Point p1{1, 2}, p2{1, 3}, p3{1, 2};

    std::cout << "p1{1,2}, p2{1,3}, p3{1,2}\n";
    std::cout << "p1 == p3: " << (p1 == p3) << "\n";
    std::cout << "p1 != p2: " << (p1 != p2) << "\n";
    std::cout << "p1 < p2: " << (p1 < p2) << "\n";
    std::cout << "p1 <= p3: " << (p1 <= p3) << "\n";
    std::cout << "p2 > p1: " << (p2 > p1) << "\n";
    std::cout << "p1 >= p2: " << (p1 >= p2) << "\n";

    // =========================================================================
    // 示例2：三路比较结果
    // =========================================================================
    std::cout << "\n--- 示例2：三路比较结果 ---\n";

    auto cmp = p1 <=> p2;
    std::cout << "p1 <=> p2:\n";
    std::cout << "  == 0: " << (cmp == 0) << "\n";
    std::cout << "  < 0: " << (cmp < 0) << "\n";
    std::cout << "  > 0: " << (cmp > 0) << "\n";

    // 使用命名常量
    if (cmp == std::strong_ordering::less) {
        std::cout << "  p1 < p2\n";
    } else if (cmp == std::strong_ordering::greater) {
        std::cout << "  p1 > p2\n";
    } else {
        std::cout << "  p1 == p2\n";
    }

    // =========================================================================
    // 示例3：Version 比较
    // =========================================================================
    std::cout << "\n--- 示例3：Version 比较 ---\n";

    Version v1{1, 2, 3}, v2{1, 2, 4}, v3{2, 0, 0}, v4{1, 2, 3};

    std::cout << "v1{1.2.3}, v2{1.2.4}, v3{2.0.0}, v4{1.2.3}\n";
    std::cout << "v1 < v2: " << (v1 < v2) << "\n";
    std::cout << "v1 < v3: " << (v1 < v3) << "\n";
    std::cout << "v2 < v3: " << (v2 < v3) << "\n";
    std::cout << "v1 == v4: " << (v1 == v4) << "\n";

    // =========================================================================
    // 示例4：weak_ordering（不区分大小写）
    // =========================================================================
    std::cout << "\n--- 示例4：weak_ordering ---\n";

    CaseInsensitiveString s1{"Hello"}, s2{"HELLO"}, s3{"World"};

    std::cout << "s1{\"Hello\"}, s2{\"HELLO\"}, s3{\"World\"}\n";
    std::cout << "s1 == s2: " << (s1 == s2) << "\n";  // true（忽略大小写）
    std::cout << "s1 < s3: " << (s1 < s3) << "\n";

    // =========================================================================
    // 示例5：partial_ordering
    // =========================================================================
    std::cout << "\n--- 示例5：partial_ordering ---\n";

    OptionalInt o1{10, true}, o2{20, true}, o3{0, false}, o4{0, false};

    std::cout << "o1{10, true}, o2{20, true}, o3{empty}, o4{empty}\n";
    std::cout << "o1 < o2: " << (o1 < o2) << "\n";
    std::cout << "o3 == o4: " << (o3 == o4) << "\n";

    // unordered 情况
    auto cmp_unordered = o1 <=> o3;
    if (cmp_unordered == std::partial_ordering::unordered) {
        std::cout << "o1 和 o3 无法比较 (unordered)\n";
    }

    // =========================================================================
    // 示例6：在标准库中使用
    // =========================================================================
    std::cout << "\n--- 示例6：标准库使用 ---\n";

    std::vector<Point> points{{3, 1}, {1, 2}, {2, 3}, {1, 1}};

    // 排序
    std::sort(points.begin(), points.end());
    std::cout << "排序后: ";
    for (const auto& p : points) {
        std::cout << "(" << p.x << "," << p.y << ") ";
    }
    std::cout << "\n";

    // 在 set 中使用
    std::set<Point> point_set{{3, 1}, {1, 2}, {2, 3}, {1, 1}, {1, 2}};
    std::cout << "set 中: ";
    for (const auto& p : point_set) {
        std::cout << "(" << p.x << "," << p.y << ") ";
    }
    std::cout << "\n";

    // =========================================================================
    // 示例7：与不同类型比较
    // =========================================================================
    std::cout << "\n--- 示例7：异类比较 ---\n";

    Meters m{5.0};

    std::cout << "m{5.0}\n";
    std::cout << "m == 5.0: " << (m == 5.0) << "\n";
    std::cout << "m < 10.0: " << (m < 10.0) << "\n";
    std::cout << "3.0 < m: " << (3.0 < m) << "\n";  // 自动反转

    return 0;
}

/*
 * 总结：
 *
 * 1. 默认实现：
 *    auto operator<=>(const T&) const = default;
 *    // 自动生成 ==, !=, <, <=, >, >=
 *
 * 2. 三种比较类型：
 *    - strong_ordering: 强排序（不可区分）
 *      - less, equal, greater
 *    - weak_ordering: 弱排序（可区分但等价）
 *      - less, equivalent, greater
 *    - partial_ordering: 偏序（可能无法比较）
 *      - less, equivalent, greater, unordered
 *
 * 3. 比较结果使用：
 *    auto cmp = a <=> b;
 *    cmp == 0   // 相等/等价
 *    cmp < 0    // a < b
 *    cmp > 0    // a > b
 *
 * 4. == 运算符：
 *    - 如果只声明 <=>，== 不会自动生成
 *    - 需要显式声明：bool operator==(const T&) const = default;
 *    - 或者手动实现（如果 == 的逻辑与 <=> 不同）
 *
 * 5. 自定义比较：
 *    - 可以只比较部分成员
 *    - 可以定义与其他类型的比较
 *    - 继承时需要手动调用基类的 <=>
 *
 * 6. 自动反转：
 *    - 定义 a <=> b 后，b <=> a 自动可用
 *    - 编译器会自动处理操作数顺序
 */
