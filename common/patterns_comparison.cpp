/**
 * ============================================================================
 * 常用编程范式对比
 * ============================================================================
 * 展示同一任务的多种实现方式，从传统到现代
 *
 * 编译：g++ -std=c++20 patterns_comparison.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <string>
#include <map>

#if __cplusplus >= 202002L
#include <ranges>
namespace rv = std::ranges::views;
#endif

int main() {
    std::cout << "=== 常用编程范式对比 ===\n\n";

    std::vector<int> nums{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    std::cout << "原始数据: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << "\n\n";

    // =========================================================================
    // 任务1：求和
    // =========================================================================
    std::cout << "--- 任务1：求和 ---\n";

    // 方式1：索引循环
    {
        int sum = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            sum += nums[i];
        }
        std::cout << "索引循环:      " << sum << "\n";
    }

    // 方式2：迭代器循环
    {
        int sum = 0;
        for (auto it = nums.begin(); it != nums.end(); ++it) {
            sum += *it;
        }
        std::cout << "迭代器循环:    " << sum << "\n";
    }

    // 方式3：range-for (C++11)
    {
        int sum = 0;
        for (int x : nums) {
            sum += x;
        }
        std::cout << "range-for:     " << sum << "\n";
    }

    // 方式4：std::accumulate
    {
        int sum = std::accumulate(nums.begin(), nums.end(), 0);
        std::cout << "accumulate:    " << sum << "\n";
    }

#if __cplusplus >= 202002L
    // 方式5：ranges::fold_left (C++23) 或手动
    {
        int sum = 0;
        for (int x : nums | rv::all) sum += x;
        std::cout << "ranges:        " << sum << "\n";
    }
#endif

    // =========================================================================
    // 任务2：查找元素
    // =========================================================================
    std::cout << "\n--- 任务2：查找元素 5 ---\n";

    // 方式1：手动循环
    {
        bool found = false;
        for (int x : nums) {
            if (x == 5) { found = true; break; }
        }
        std::cout << "手动循环:      " << std::boolalpha << found << "\n";
    }

    // 方式2：std::find
    {
        bool found = std::find(nums.begin(), nums.end(), 5) != nums.end();
        std::cout << "std::find:     " << found << "\n";
    }

    // 方式3：std::any_of
    {
        bool found = std::any_of(nums.begin(), nums.end(),
                                  [](int x) { return x == 5; });
        std::cout << "any_of:        " << found << "\n";
    }

#if __cplusplus >= 202002L
    // 方式4：ranges::find
    {
        bool found = std::ranges::find(nums, 5) != nums.end();
        std::cout << "ranges::find:  " << found << "\n";
    }

    // 方式5：ranges::contains (C++23)
    // {
    //     bool found = std::ranges::contains(nums, 5);
    //     std::cout << "contains:      " << found << "\n";
    // }
#endif

    // =========================================================================
    // 任务3：过滤元素（筛选偶数）
    // =========================================================================
    std::cout << "\n--- 任务3：筛选偶数 ---\n";

    // 方式1：手动循环
    {
        std::vector<int> result;
        for (int x : nums) {
            if (x % 2 == 0) result.push_back(x);
        }
        std::cout << "手动循环:      ";
        for (int x : result) std::cout << x << " ";
        std::cout << "\n";
    }

    // 方式2：std::copy_if
    {
        std::vector<int> result;
        std::copy_if(nums.begin(), nums.end(), std::back_inserter(result),
                     [](int x) { return x % 2 == 0; });
        std::cout << "copy_if:       ";
        for (int x : result) std::cout << x << " ";
        std::cout << "\n";
    }

#if __cplusplus >= 202002L
    // 方式3：ranges::filter
    {
        std::cout << "ranges filter: ";
        for (int x : nums | rv::filter([](int x) { return x % 2 == 0; })) {
            std::cout << x << " ";
        }
        std::cout << "\n";
    }
#endif

    // =========================================================================
    // 任务4：转换元素（平方）
    // =========================================================================
    std::cout << "\n--- 任务4：求平方 ---\n";

    // 方式1：手动循环
    {
        std::vector<int> result;
        for (int x : nums) {
            result.push_back(x * x);
        }
        std::cout << "手动循环:      ";
        for (int x : result) std::cout << x << " ";
        std::cout << "\n";
    }

    // 方式2：std::transform
    {
        std::vector<int> result(nums.size());
        std::transform(nums.begin(), nums.end(), result.begin(),
                       [](int x) { return x * x; });
        std::cout << "transform:     ";
        for (int x : result) std::cout << x << " ";
        std::cout << "\n";
    }

#if __cplusplus >= 202002L
    // 方式3：ranges::transform (view)
    {
        std::cout << "ranges trans:  ";
        for (int x : nums | rv::transform([](int x) { return x * x; })) {
            std::cout << x << " ";
        }
        std::cout << "\n";
    }
#endif

    // =========================================================================
    // 任务5：组合操作（偶数平方）
    // =========================================================================
    std::cout << "\n--- 任务5：偶数的平方 ---\n";

    // 方式1：手动循环
    {
        std::vector<int> result;
        for (int x : nums) {
            if (x % 2 == 0) {
                result.push_back(x * x);
            }
        }
        std::cout << "手动循环:      ";
        for (int x : result) std::cout << x << " ";
        std::cout << "\n";
    }

    // 方式2：STL 算法链（需要中间容器）
    {
        std::vector<int> filtered;
        std::copy_if(nums.begin(), nums.end(), std::back_inserter(filtered),
                     [](int x) { return x % 2 == 0; });
        std::vector<int> result(filtered.size());
        std::transform(filtered.begin(), filtered.end(), result.begin(),
                       [](int x) { return x * x; });
        std::cout << "STL 算法链:    ";
        for (int x : result) std::cout << x << " ";
        std::cout << "\n";
    }

#if __cplusplus >= 202002L
    // 方式3：Ranges 管道（无中间容器）
    {
        std::cout << "Ranges 管道:   ";
        for (int x : nums
                     | rv::filter([](int x) { return x % 2 == 0; })
                     | rv::transform([](int x) { return x * x; })) {
            std::cout << x << " ";
        }
        std::cout << "\n";
    }
#endif

    // =========================================================================
    // 任务6：排序
    // =========================================================================
    std::cout << "\n--- 任务6：排序 ---\n";

    std::vector<int> unsorted{3, 1, 4, 1, 5, 9, 2, 6};

    // 方式1：std::sort
    {
        std::vector<int> v = unsorted;
        std::sort(v.begin(), v.end());
        std::cout << "std::sort:     ";
        for (int x : v) std::cout << x << " ";
        std::cout << "\n";
    }

#if __cplusplus >= 202002L
    // 方式2：ranges::sort
    {
        std::vector<int> v = unsorted;
        std::ranges::sort(v);
        std::cout << "ranges::sort:  ";
        for (int x : v) std::cout << x << " ";
        std::cout << "\n";
    }
#endif

    // =========================================================================
    // 任务7：去重
    // =========================================================================
    std::cout << "\n--- 任务7：删除特定元素 ---\n";

    std::vector<int> with_dups{1, 2, 3, 2, 4, 2, 5};
    std::cout << "原始:          ";
    for (int x : with_dups) std::cout << x << " ";
    std::cout << "\n";

    // 方式1：erase-remove idiom
    {
        std::vector<int> v = with_dups;
        v.erase(std::remove(v.begin(), v.end(), 2), v.end());
        std::cout << "erase-remove:  ";
        for (int x : v) std::cout << x << " ";
        std::cout << "\n";
    }

#if __cplusplus >= 202002L
    // 方式2：std::erase (C++20)
    {
        std::vector<int> v = with_dups;
        std::erase(v, 2);
        std::cout << "std::erase:    ";
        for (int x : v) std::cout << x << " ";
        std::cout << "\n";
    }

    // 方式3：std::erase_if
    {
        std::vector<int> v = with_dups;
        std::erase_if(v, [](int x) { return x == 2; });
        std::cout << "erase_if:      ";
        for (int x : v) std::cout << x << " ";
        std::cout << "\n";
    }
#endif

    // =========================================================================
    // 对比总结
    // =========================================================================
    std::cout << "\n=== 推荐使用方式 ===\n";
    std::cout << "1. 简单遍历:      range-for\n";
    std::cout << "2. 需要索引:      range-for + 手动计数 或 enumerate(C++23)\n";
    std::cout << "3. 单一操作:      STL 算法 或 ranges 算法\n";
    std::cout << "4. 组合操作:      Ranges 管道 (C++20)\n";
    std::cout << "5. 性能关键:      根据实际测试选择\n";

    return 0;
}

/*
 * 总结：
 *
 * 演进路线：
 * C++98: 索引循环、迭代器循环
 * C++11: range-for、lambda、auto
 * C++17: 结构化绑定、if constexpr
 * C++20: Ranges、Concepts
 * C++23: zip、enumerate、to<Container>
 *
 * 选择原则：
 * - 可读性优先
 * - 避免过早优化
 * - 利用类型推导
 * - 优先使用标准库
 * - Ranges 让组合操作更简洁
 */
