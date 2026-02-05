/**
 * ============================================================================
 * if/switch 初始化语句 [C++17]
 * ============================================================================
 * 使用场景：在条件判断前初始化变量，限制变量作用域
 * 优势：变量作用域更小，代码更紧凑，避免变量污染外部
 *
 * 编译：g++ -std=c++17 02_if_init_statement.cpp -o demo
 * ============================================================================
 */

#include <iostream>
#include <map>
#include <string>
#include <mutex>
#include <optional>

int main() {
    std::cout << "=== if/switch 初始化语句 [C++17] ===\n\n";

    // =========================================================================
    // 示例1：基本的 if 初始化
    // =========================================================================
    std::cout << "--- 示例1：基本用法 ---\n";

    std::map<std::string, int> config{
        {"timeout", 30},
        {"retries", 3},
        {"port", 8080}
    };

    // 【旧写法】变量在外部作用域
    {
        auto it = config.find("timeout");
        if (it != config.end()) {
            std::cout << "旧写法 - 找到 timeout: " << it->second << "\n";
        }
        // 问题：it 在这里仍然可见，污染作用域
        // 可能会不小心在后面的代码中误用
    }

    // 【新写法】变量只在 if 块内可见
    if (auto it = config.find("timeout"); it != config.end()) {
        std::cout << "新写法 - 找到 timeout: " << it->second << "\n";
    }
    // it 在这里不可见，作用域更干净

    // =========================================================================
    // 示例2：配合结构化绑定
    // =========================================================================
    std::cout << "\n--- 示例2：配合结构化绑定 ---\n";

    // insert 返回 pair<iterator, bool>
    if (auto [iter, success] = config.insert({"max_conn", 100}); success) {
        std::cout << "插入成功: " << iter->first << " = " << iter->second << "\n";
    } else {
        std::cout << "键已存在，当前值: " << iter->second << "\n";
    }

    // 再次插入相同的键
    if (auto [iter, success] = config.insert({"max_conn", 200}); success) {
        std::cout << "插入成功\n";
    } else {
        std::cout << "键 '" << iter->first << "' 已存在，值: " << iter->second << "\n";
    }

    // =========================================================================
    // 示例3：switch 初始化
    // =========================================================================
    std::cout << "\n--- 示例3：switch 初始化 ---\n";

    enum class Status { OK, Error, Pending, Unknown };

    auto get_status = []() { return Status::OK; };

    // 【旧写法】
    {
        Status s = get_status();
        switch (s) {
            case Status::OK:      std::cout << "旧写法: OK\n"; break;
            case Status::Error:   std::cout << "旧写法: Error\n"; break;
            case Status::Pending: std::cout << "旧写法: Pending\n"; break;
            case Status::Unknown: std::cout << "旧写法: Unknown\n"; break;
        }
        // s 仍然可见
    }

    // 【新写法】
    switch (Status s = get_status(); s) {
        case Status::OK:      std::cout << "新写法: OK\n"; break;
        case Status::Error:   std::cout << "新写法: Error\n"; break;
        case Status::Pending: std::cout << "新写法: Pending\n"; break;
        case Status::Unknown: std::cout << "新写法: Unknown\n"; break;
    }
    // s 不可见

    // =========================================================================
    // 示例4：配合指针检查
    // =========================================================================
    std::cout << "\n--- 示例4：指针检查 ---\n";

    auto find_value = [](int key) -> int* {
        static std::map<int, int> data{{1, 100}, {2, 200}};
        auto it = data.find(key);
        return it != data.end() ? &it->second : nullptr;
    };

    // 【新写法】更紧凑
    if (int* p = find_value(1); p != nullptr) {
        std::cout << "找到值: " << *p << "\n";
    }

    if (auto* p = find_value(999); p) {  // 可以省略 != nullptr
        std::cout << "找到值: " << *p << "\n";
    } else {
        std::cout << "未找到 key=999\n";
    }

    // =========================================================================
    // 示例5：配合锁（实际应用场景）
    // =========================================================================
    std::cout << "\n--- 示例5：配合锁 ---\n";

    std::mutex mtx;
    int shared_data = 42;

    // 【新写法】锁的作用域被限制在 if 块内
    if (std::lock_guard<std::mutex> lock(mtx); shared_data > 0) {
        std::cout << "在锁保护下读取: " << shared_data << "\n";
        // lock 在这里有效
    }
    // lock 已释放

    // =========================================================================
    // 示例6：配合 optional
    // =========================================================================
    std::cout << "\n--- 示例6：配合 optional ---\n";

    auto parse_int = [](const std::string& s) -> std::optional<int> {
        try {
            return std::stoi(s);
        } catch (...) {
            return std::nullopt;
        }
    };

    if (auto result = parse_int("42"); result.has_value()) {
        std::cout << "解析成功: " << *result << "\n";
    }

    if (auto result = parse_int("abc"); result) {  // optional 可隐式转 bool
        std::cout << "解析成功: " << *result << "\n";
    } else {
        std::cout << "解析失败\n";
    }

    // =========================================================================
    // 示例7：多变量初始化
    // =========================================================================
    std::cout << "\n--- 示例7：多变量初始化 ---\n";

    // 可以在初始化语句中声明多个变量
    if (int x = 10, y = 20; x < y) {
        std::cout << "x=" << x << " < y=" << y << "\n";
    }

    return 0;
}

/*
 * 总结：
 *
 * 1. 语法：
 *    if (init; condition) { ... }
 *    switch (init; value) { ... }
 *
 * 2. 优点：
 *    - 限制变量作用域，避免污染
 *    - 代码更紧凑，意图更清晰
 *    - 配合结构化绑定更强大
 *
 * 3. 常见应用场景：
 *    - map.find() 后的迭代器检查
 *    - map.insert() 返回值检查
 *    - 指针/optional 的空值检查
 *    - 锁的作用域控制
 *
 * 4. 注意事项：
 *    - 初始化的变量在整个 if-else 链中可见
 *    - 不仅在 if 块中，else 块中也能访问
 */
