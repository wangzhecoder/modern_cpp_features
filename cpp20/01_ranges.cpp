/**
 * ============================================================================
 * Ranges 库 [C++20]
 * ============================================================================
 * 使用场景：数据处理管道，替代 STL 算法链
 * 优势：惰性求值，可组合，代码更清晰
 *
 * 编译：g++ -std=c++20 01_ranges.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <vector>
#include <ranges>
#include <algorithm>
#include <numeric>
#include <string>
#include <map>

namespace rv = std::ranges::views;

int main() {
    std::cout << "=== Ranges [C++20] ===\n\n";

    std::vector<int> nums{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // =========================================================================
    // 示例1：旧写法 vs 新写法
    // =========================================================================
    std::cout << "--- 示例1：基本对比 ---\n";

    // 任务：筛选偶数，平方，求和

    // 【旧写法】需要中间容器
    {
        std::vector<int> filtered;
        std::copy_if(nums.begin(), nums.end(), std::back_inserter(filtered),
                     [](int x) { return x % 2 == 0; });

        std::vector<int> transformed;
        std::transform(filtered.begin(), filtered.end(),
                       std::back_inserter(transformed),
                       [](int x) { return x * x; });

        int sum = std::accumulate(transformed.begin(), transformed.end(), 0);
        std::cout << "旧写法结果: " << sum << "\n";
    }

    // 【新写法】Ranges 管道
    {
        auto result = nums
            | rv::filter([](int x) { return x % 2 == 0; })
            | rv::transform([](int x) { return x * x; });

        int sum = 0;
        for (int x : result) sum += x;
        std::cout << "新写法结果: " << sum << "\n";
    }

    // =========================================================================
    // 示例2：常用 views
    // =========================================================================
    std::cout << "\n--- 示例2：常用 views ---\n";

    // filter: 过滤
    std::cout << "filter(偶数): ";
    for (int x : nums | rv::filter([](int x) { return x % 2 == 0; })) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // transform: 转换
    std::cout << "transform(*2): ";
    for (int x : nums | rv::transform([](int x) { return x * 2; })) {
        std::cout << x << " ";
    }
    std::cout << "\n";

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

    // take_while: 取满足条件的元素
    std::cout << "take_while(<5): ";
    for (int x : nums | rv::take_while([](int x) { return x < 5; })) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // drop_while: 跳过满足条件的元素
    std::cout << "drop_while(<5): ";
    for (int x : nums | rv::drop_while([](int x) { return x < 5; })) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // reverse: 反转
    std::cout << "reverse: ";
    for (int x : nums | rv::reverse) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // =========================================================================
    // 示例3：生成 views
    // =========================================================================
    std::cout << "\n--- 示例3：生成 views ---\n";

    // iota: 生成序列
    std::cout << "iota(1, 6): ";
    for (int x : rv::iota(1, 6)) {
        std::cout << x << " ";  // 1 2 3 4 5
    }
    std::cout << "\n";

    // iota 无界（配合 take）
    std::cout << "iota(100) | take(5): ";
    for (int x : rv::iota(100) | rv::take(5)) {
        std::cout << x << " ";  // 100 101 102 103 104
    }
    std::cout << "\n";

    // repeat（C++23 才有，这里用替代方案）
    // std::cout << "repeat(42) | take(3): ";
    // for (int x : rv::repeat(42) | rv::take(3)) {
    //     std::cout << x << " ";
    // }

    // =========================================================================
    // 示例4：组合使用
    // =========================================================================
    std::cout << "\n--- 示例4：组合 views ---\n";

    // 生成斐波那契数列（惰性）
    std::cout << "前10个正整数的平方中的偶数: ";
    for (int x : rv::iota(1, 11)
                 | rv::transform([](int x) { return x * x; })
                 | rv::filter([](int x) { return x % 2 == 0; })) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // 3的倍数，乘以2，取前5个
    std::cout << "3的倍数*2 (前5个): ";
    for (int x : rv::iota(1, 100)
                 | rv::filter([](int x) { return x % 3 == 0; })
                 | rv::transform([](int x) { return x * 2; })
                 | rv::take(5)) {
        std::cout << x << " ";  // 6 12 18 24 30
    }
    std::cout << "\n";

    // =========================================================================
    // 示例5：处理 map
    // =========================================================================
    std::cout << "\n--- 示例5：处理 map ---\n";

    std::map<std::string, int> scores{
        {"Alice", 95}, {"Bob", 87}, {"Charlie", 92}, {"David", 78}
    };

    // keys: 提取键
    std::cout << "keys: ";
    for (const auto& name : scores | rv::keys) {
        std::cout << name << " ";
    }
    std::cout << "\n";

    // values: 提取值
    std::cout << "values: ";
    for (int score : scores | rv::values) {
        std::cout << score << " ";
    }
    std::cout << "\n";

    // 筛选高分
    std::cout << "高分(>=90)学生: ";
    for (const auto& [name, score] : scores
            | rv::filter([](const auto& p) { return p.second >= 90; })) {
        std::cout << name << "(" << score << ") ";
    }
    std::cout << "\n";

    // =========================================================================
    // 示例6：enumerate（C++23）替代方案
    // =========================================================================
    std::cout << "\n--- 示例6：带索引遍历 ---\n";

    // C++20 没有 enumerate，可以配合 iota 使用
    std::vector<std::string> words{"apple", "banana", "cherry"};

    // 方式1：使用 zip（C++23）
    // for (auto [i, word] : rv::zip(rv::iota(0), words)) { ... }

    // 方式2：C++20 中的替代方案
    std::cout << "带索引遍历:\n";
    for (size_t i = 0; const auto& word : words) {
        std::cout << "  [" << i << "] " << word << "\n";
        ++i;
    }

    // =========================================================================
    // 示例7：split 和 join
    // =========================================================================
    std::cout << "\n--- 示例7：字符串处理 ---\n";

    std::string text = "hello,world,cpp,ranges";

    // split（C++20，但返回 subranges）
    std::cout << "split by ',': ";
    for (auto part : text | rv::split(',')) {
        // 需要构造字符串
        std::cout << std::string_view(part.begin(), part.end()) << " ";
    }
    std::cout << "\n";

    // =========================================================================
    // 示例8：惰性求值演示
    // =========================================================================
    std::cout << "\n--- 示例8：惰性求值 ---\n";

    int call_count = 0;

    auto expensive = [&call_count](int x) {
        call_count++;
        std::cout << "  处理 " << x << "\n";
        return x * x;
    };

    std::cout << "创建 view（不会执行 expensive）:\n";
    auto lazy_view = rv::iota(1, 10)
                    | rv::filter([](int x) { return x % 2 == 0; })
                    | rv::transform(expensive)
                    | rv::take(2);

    std::cout << "遍历时才执行:\n";
    for (int x : lazy_view) {
        std::cout << "  结果: " << x << "\n";
    }

    std::cout << "expensive 调用次数: " << call_count << "\n";

    // =========================================================================
    // 示例9：ranges 算法
    // =========================================================================
    std::cout << "\n--- 示例9：ranges 算法 ---\n";

    std::vector<int> v{3, 1, 4, 1, 5, 9, 2, 6};

    // 【旧写法】
    // std::sort(v.begin(), v.end());

    // 【新写法】直接传容器
    std::ranges::sort(v);
    std::cout << "sort: ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";

    // find
    if (auto it = std::ranges::find(v, 5); it != v.end()) {
        std::cout << "find(5): 找到，位置 " << (it - v.begin()) << "\n";
    }

    // count
    std::cout << "count(1): " << std::ranges::count(v, 1) << "\n";

    // any_of / all_of / none_of
    std::cout << "any_of(>8): " << std::boolalpha
              << std::ranges::any_of(v, [](int x) { return x > 8; }) << "\n";

    // min / max
    std::cout << "min: " << std::ranges::min(v) << "\n";
    std::cout << "max: " << std::ranges::max(v) << "\n";

    return 0;
}

/*
 * 总结：
 *
 * 1. 常用 Views：
 *    filter(pred)      过滤
 *    transform(fn)     转换
 *    take(n)           取前 n 个
 *    drop(n)           跳过前 n 个
 *    take_while(pred)  取满足条件的
 *    drop_while(pred)  跳过满足条件的
 *    reverse           反转
 *    keys              map 的键
 *    values            map 的值
 *
 * 2. 生成 Views：
 *    iota(start)       无界递增
 *    iota(start, end)  有界递增
 *    single(value)     单元素
 *    empty<T>          空 view
 *
 * 3. Ranges 算法（直接传容器）：
 *    std::ranges::sort(container)
 *    std::ranges::find(container, value)
 *    std::ranges::count(container, value)
 *    std::ranges::copy(src, dest)
 *
 * 4. 管道语法：
 *    range | view1 | view2 | view3
 *
 * 5. 惰性求值：
 *    - Views 创建时不执行操作
 *    - 遍历时才计算
 *    - 配合 take 可以处理无限序列
 *
 * 6. C++23 新增：
 *    - zip, enumerate
 *    - repeat
 *    - to<Container>() 转换为容器
 */
