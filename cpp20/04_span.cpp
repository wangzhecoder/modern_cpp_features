/**
 * ============================================================================
 * std::span [C++20]
 * ============================================================================
 * 使用场景：引用连续内存区域，统一处理数组和向量
 * 优势：零拷贝，可处理任意连续容器
 *
 * 编译：g++ -std=c++20 04_span.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <span>
#include <vector>
#include <array>
#include <string>
#include <algorithm>
#include <numeric>

// ============================================================================
// 旧写法 vs 新写法
// ============================================================================

// 【旧写法1】需要传指针和长度
void print_old_ptr(const int* arr, size_t len) {
    std::cout << "旧写法(ptr+len): ";
    for (size_t i = 0; i < len; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}

// 【旧写法2】模板函数（代码膨胀）
template<typename Container>
void print_old_template(const Container& c) {
    std::cout << "旧写法(template): ";
    for (const auto& x : c) {
        std::cout << x << " ";
    }
    std::cout << "\n";
}

// 【新写法】使用 span（零拷贝，无模板膨胀）
void print_new(std::span<const int> data) {
    std::cout << "新写法(span): ";
    for (int x : data) {
        std::cout << x << " ";
    }
    std::cout << "\n";
}

// ============================================================================
// span 的各种用法
// ============================================================================

// 可变 span（可以修改元素）
void double_elements(std::span<int> data) {
    for (int& x : data) {
        x *= 2;
    }
}

// 固定大小的 span（编译期检查）
void print_three(std::span<const int, 3> data) {
    std::cout << "固定3个元素: ";
    for (int x : data) {
        std::cout << x << " ";
    }
    std::cout << "\n";
}

// 返回 span（注意：被引用的数据必须有效）
std::span<const int> get_middle(std::span<const int> data) {
    if (data.size() < 3) return data;
    return data.subspan(1, data.size() - 2);
}

// 处理二维数组的一行
void print_row(std::span<const int> row, int row_num) {
    std::cout << "行 " << row_num << ": ";
    for (int x : row) {
        std::cout << x << " ";
    }
    std::cout << "\n";
}

int main() {
    std::cout << "=== std::span [C++20] ===\n\n";

    // =========================================================================
    // 示例1：创建 span
    // =========================================================================
    std::cout << "--- 示例1：创建 span ---\n";

    // 从 C 数组
    int c_array[] = {1, 2, 3, 4, 5};
    std::span<int> sp1(c_array);
    std::cout << "从 C 数组: size = " << sp1.size() << "\n";

    // 从 std::array
    std::array<int, 5> std_arr{10, 20, 30, 40, 50};
    std::span sp2(std_arr);  // CTAD
    std::cout << "从 std::array: size = " << sp2.size() << "\n";

    // 从 vector
    std::vector<int> vec{100, 200, 300, 400, 500};
    std::span sp3(vec);
    std::cout << "从 vector: size = " << sp3.size() << "\n";

    // 从指针和长度
    std::span sp4(c_array, 3);  // 只取前3个
    std::cout << "从 ptr+len(3): size = " << sp4.size() << "\n";

    // 从迭代器范围
    std::span sp5(vec.begin(), vec.begin() + 2);
    std::cout << "从迭代器范围: size = " << sp5.size() << "\n";

    // =========================================================================
    // 示例2：统一接口
    // =========================================================================
    std::cout << "\n--- 示例2：统一接口 ---\n";

    // 同一个函数可以处理所有连续容器
    print_new(c_array);
    print_new(std_arr);
    print_new(vec);

    // =========================================================================
    // 示例3：子视图（subspan）
    // =========================================================================
    std::cout << "\n--- 示例3：子视图 ---\n";

    std::span<int> full(vec);

    // subspan(offset, count)
    std::cout << "subspan(1, 3): ";
    for (int x : full.subspan(1, 3)) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // subspan(offset) - 从 offset 到结尾
    std::cout << "subspan(3): ";
    for (int x : full.subspan(3)) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // first(n) - 前 n 个
    std::cout << "first(2): ";
    for (int x : full.first(2)) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // last(n) - 后 n 个
    std::cout << "last(2): ";
    for (int x : full.last(2)) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // =========================================================================
    // 示例4：修改元素
    // =========================================================================
    std::cout << "\n--- 示例4：修改元素 ---\n";

    std::vector<int> modify_vec{1, 2, 3, 4, 5};
    std::cout << "修改前: ";
    for (int x : modify_vec) std::cout << x << " ";
    std::cout << "\n";

    double_elements(modify_vec);  // 通过 span 修改
    std::cout << "修改后: ";
    for (int x : modify_vec) std::cout << x << " ";
    std::cout << "\n";

    // =========================================================================
    // 示例5：固定大小 span
    // =========================================================================
    std::cout << "\n--- 示例5：固定大小 ---\n";

    int arr3[] = {10, 20, 30};
    print_three(arr3);  // 隐式转换

    // 从动态 span 转换需要显式指定
    std::span<const int, 3> fixed_span(vec.data(), 3);
    print_three(fixed_span);

    // 编译期检查
    // print_three(vec);  // 错误：动态大小不能隐式转换为固定大小

    // =========================================================================
    // 示例6：访问元素
    // =========================================================================
    std::cout << "\n--- 示例6：访问元素 ---\n";

    std::span<int> sp(vec);

    std::cout << "size(): " << sp.size() << "\n";
    std::cout << "size_bytes(): " << sp.size_bytes() << "\n";
    std::cout << "empty(): " << std::boolalpha << sp.empty() << "\n";
    std::cout << "front(): " << sp.front() << "\n";
    std::cout << "back(): " << sp.back() << "\n";
    std::cout << "operator[2]: " << sp[2] << "\n";
    std::cout << "data(): " << sp.data() << "\n";

    // 迭代器
    std::cout << "begin/end: ";
    for (auto it = sp.begin(); it != sp.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";

    // 反向迭代器
    std::cout << "rbegin/rend: ";
    for (auto it = sp.rbegin(); it != sp.rend(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";

    // =========================================================================
    // 示例7：与算法配合
    // =========================================================================
    std::cout << "\n--- 示例7：与算法配合 ---\n";

    std::vector<int> algo_vec{3, 1, 4, 1, 5, 9, 2, 6};
    std::span<int> algo_span(algo_vec);

    // 排序
    std::sort(algo_span.begin(), algo_span.end());
    std::cout << "sort: ";
    for (int x : algo_span) std::cout << x << " ";
    std::cout << "\n";

    // 求和
    int sum = std::accumulate(algo_span.begin(), algo_span.end(), 0);
    std::cout << "sum: " << sum << "\n";

    // 查找
    auto it = std::find(algo_span.begin(), algo_span.end(), 5);
    if (it != algo_span.end()) {
        std::cout << "find(5): 位置 " << (it - algo_span.begin()) << "\n";
    }

    // =========================================================================
    // 示例8：二维数组
    // =========================================================================
    std::cout << "\n--- 示例8：二维数组 ---\n";

    int matrix[3][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12}
    };

    for (int i = 0; i < 3; ++i) {
        print_row(matrix[i], i);
    }

    // =========================================================================
    // 示例9：类型转换（as_bytes / as_writable_bytes）
    // =========================================================================
    std::cout << "\n--- 示例9：字节视图 ---\n";

    int values[] = {0x12345678, 0xABCDEF00};
    std::span<int> int_span(values);

    // 转换为字节视图
    std::span<const std::byte> byte_span = std::as_bytes(int_span);
    std::cout << "int 数组的字节大小: " << byte_span.size() << "\n";

    // 可写字节视图
    std::span<std::byte> writable_bytes = std::as_writable_bytes(int_span);
    std::cout << "可写字节视图大小: " << writable_bytes.size() << "\n";

    return 0;
}

/*
 * 总结：
 *
 * 1. 什么是 span：
 *    - 连续内存的非拥有视图（指针 + 长度）
 *    - 类似 string_view，但用于任意类型
 *    - 动态大小：std::span<T>
 *    - 固定大小：std::span<T, N>
 *
 * 2. 创建方式：
 *    span<T> sp(array);          // 从 C 数组
 *    span<T> sp(std_array);      // 从 std::array
 *    span<T> sp(vector);         // 从 vector
 *    span<T> sp(ptr, count);     // 从指针和长度
 *    span<T> sp(begin, end);     // 从迭代器范围
 *
 * 3. 子视图：
 *    sp.subspan(offset, count)
 *    sp.subspan(offset)
 *    sp.first(n)
 *    sp.last(n)
 *
 * 4. 成员函数：
 *    size(), size_bytes(), empty()
 *    front(), back(), operator[], data()
 *    begin(), end(), rbegin(), rend()
 *
 * 5. 类型转换：
 *    std::as_bytes(sp)           // span<const byte>
 *    std::as_writable_bytes(sp)  // span<byte>
 *
 * 6. 使用场景：
 *    - 统一处理各种连续容器
 *    - 传递数组/子数组给函数
 *    - 替代 (指针, 长度) 参数对
 *
 * 7. 注意事项：
 *    - span 不拥有数据，注意生命周期
 *    - 动态 span 不能隐式转为固定大小 span
 *    - 修改 span 元素会影响原始数据
 */
