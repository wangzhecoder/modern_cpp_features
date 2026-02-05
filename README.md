# C++ 现代特性学习指南

通过【旧写法】vs【新写法】对比，帮助快速掌握 C++17/20/23 现代特性。

## 目录结构

```
daydayup/
├── index.md                       # 本文件（学习指南）
├── cpp_modern_cheatsheet.md       # 快速参考卡片
├── cpp17/                         # C++17 特性
│   ├── 01_structured_bindings.cpp # 结构化绑定
│   ├── 02_if_init_statement.cpp   # if/switch 初始化
│   ├── 03_optional.cpp            # std::optional
│   ├── 04_variant.cpp             # std::variant
│   ├── 05_string_view.cpp         # std::string_view
│   ├── 06_fold_expressions.cpp    # 折叠表达式
│   ├── 07_if_constexpr.cpp        # if constexpr
│   ├── 08_ctad.cpp                # 类模板参数推导
│   ├── 09_filesystem.cpp          # std::filesystem
│   └── 10_any.cpp                 # std::any
├── cpp20/                         # C++20 特性
│   ├── 01_ranges.cpp              # Ranges 库
│   ├── 02_concepts.cpp            # Concepts
│   ├── 03_spaceship.cpp           # 三路比较 <=>
│   ├── 04_span.cpp                # std::span
│   ├── 05_format.cpp              # std::format
│   └── 06_other_features.cpp      # 其他特性汇总
└── common/                        # 通用示例
    └── patterns_comparison.cpp    # 编程范式对比
```

## 编译方法

```bash
# C++17
g++ -std=c++17 文件名.cpp -o demo

# C++20
g++ -std=c++20 文件名.cpp -o demo

# macOS (使用 clang++)
clang++ -std=c++20 文件名.cpp -o demo

# 运行
./demo
```

## 学习顺序建议

### 入门（C++17 核心）
1. `01_structured_bindings.cpp` - 解构赋值，让代码更简洁
2. `02_if_init_statement.cpp` - 限制变量作用域
3. `03_optional.cpp` - 安全处理可空值
4. `05_string_view.cpp` - 零拷贝字符串

### 进阶（C++17 模板）
5. `06_fold_expressions.cpp` - 简化可变参数模板
6. `07_if_constexpr.cpp` - 编译期分支，替代 SFINAE
7. `08_ctad.cpp` - 省略模板参数

### 实用（C++17 库）
8. `04_variant.cpp` - 类型安全的联合体
9. `09_filesystem.cpp` - 跨平台文件操作
10. `10_any.cpp` - 存储任意类型

### 现代化（C++20）
11. `cpp20/02_concepts.cpp` - 约束模板，更好的错误信息
12. `cpp20/01_ranges.cpp` - 数据处理管道
13. `cpp20/03_spaceship.cpp` - 一行实现所有比较
14. `cpp20/04_span.cpp` - 连续内存视图
15. `cpp20/05_format.cpp` - 现代字符串格式化
16. `cpp20/06_other_features.cpp` - 其他实用特性

### 综合
17. `common/patterns_comparison.cpp` - 对比各种实现方式

## 特性速查表

| 特性 | 版本 | 用途 |
|------|------|------|
| 结构化绑定 | C++17 | `auto [a, b] = pair;` |
| if 初始化 | C++17 | `if (auto x = f(); x > 0)` |
| `std::optional` | C++17 | 可空值 |
| `std::variant` | C++17 | 类型安全联合 |
| `std::string_view` | C++17 | 零拷贝字符串引用 |
| 折叠表达式 | C++17 | `(args + ...)` |
| `if constexpr` | C++17 | 编译期分支 |
| CTAD | C++17 | `vector v{1,2,3}` |
| `std::filesystem` | C++17 | 文件系统操作 |
| Concepts | C++20 | `template<integral T>` |
| Ranges | C++20 | `v \| filter \| transform` |
| `<=>` | C++20 | 三路比较 |
| `std::span` | C++20 | 连续内存视图 |
| `std::format` | C++20 | 格式化字符串 |
| 指定初始化 | C++20 | `{.x = 1, .y = 2}` |

## 快速记忆口诀

```
optional 表可空，variant 存多型
string_view 省拷贝，span 引用连续行
ranges 管道连，concepts 约束明
format 格式化，三路比较一行定
if constexpr 编译选，协程异步不费心
```

## 常见问题

### Q: 什么时候用 `optional` vs `variant` vs `any`？

| 类型 | 使用场景 |
|------|----------|
| `optional<T>` | 值可能不存在（T 或空） |
| `variant<T...>` | 值是几种类型之一（类型固定） |
| `any` | 任意类型（类型不确定） |

### Q: `string_view` vs `const string&`？

- `string_view`：只读，零拷贝，可接受任何字符串类型
- `const string&`：如果传 `char*` 会创建临时对象

### Q: Ranges 和 STL 算法哪个好？

- 单一操作：差不多
- 组合操作：Ranges 更简洁（无中间容器）
- 性能：需要实际测试

## 参考资料

- [cppreference.com](https://en.cppreference.com/)
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/)
- [Compiler Explorer](https://godbolt.org/) - 在线编译测试
