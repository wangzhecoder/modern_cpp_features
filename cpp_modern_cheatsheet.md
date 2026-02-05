# C++ 现代特性速查表 (C++17/20/23)

## 快速选择指南

| 你想要做什么 | 使用什么特性 | 版本 |
|-------------|------------|------|
| 函数可能返回空 | `std::optional<T>` | C++17 |
| 返回值或错误 | `std::expected<T,E>` | C++23 |
| 存储多种类型之一 | `std::variant<T...>` | C++17 |
| 存储任意类型 | `std::any` | C++17 |
| 只读字符串引用 | `std::string_view` | C++17 |
| 引用连续内存 | `std::span<T>` | C++20 |
| 数据处理管道 | `std::ranges` + views | C++20 |
| 约束模板参数 | `concepts` | C++20 |
| 字符串格式化 | `std::format` | C++20 |
| 文件系统操作 | `std::filesystem` | C++17 |
| 生成器/异步 | 协程 `co_yield` | C++20 |

---

## 1. 变量声明与初始化

```cpp
// ❌ 旧写法
std::pair<int, std::string> p(1, "hello");
std::map<std::string, int>::iterator it = m.begin();

// ✅ C++17: 类模板参数推导 (CTAD)
std::pair p(1, "hello"s);    // 自动推导类型
std::vector v{1, 2, 3};      // vector<int>
std::array arr{1, 2, 3, 4};  // array<int, 4>
```

```cpp
// ❌ 旧写法
int id = std::get<0>(tuple);
std::string name = std::get<1>(tuple);

// ✅ C++17: 结构化绑定
auto [id, name, age] = std::make_tuple(1, "张三", 25);
for (auto& [key, value] : map) { ... }
```

```cpp
// ❌ 旧写法
Config c{60, 5, true, "host", 8080}; // 顺序易错

// ✅ C++20: 指定初始化
Config c{
    .timeout = 60,
    .verbose = true
};
```

---

## 2. 条件语句

```cpp
// ❌ 旧写法：变量污染外部作用域
auto it = m.find(key);
if (it != m.end()) { ... }
// it 仍然可见

// ✅ C++17: if 初始化语句
if (auto it = m.find(key); it != m.end()) {
    // 使用 it
}
// it 不可见

// 配合结构化绑定
if (auto [iter, ok] = m.insert({k, v}); ok) { ... }
```

```cpp
// ❌ 旧写法：SFINAE (难懂)
template<typename T>
typename std::enable_if<std::is_integral<T>::value>::type
process(T t) { ... }

// ✅ C++17: if constexpr (编译期分支)
template<typename T>
void process(T t) {
    if constexpr (std::is_integral_v<T>) {
        // 整数处理
    } else {
        // 其他处理
    }
}
```

---

## 3. 函数返回值

```cpp
// ❌ 旧写法：指针或特殊值
int* find(vector<int>& v, int x) {
    ... return nullptr;  // 表示未找到
}

// ✅ C++17: std::optional
std::optional<int> find(const vector<int>& v, int x) {
    if (found) return x;
    return std::nullopt;
}

// 使用
if (auto val = find(v, 5)) {
    std::cout << *val;
}
auto result = find(v, 5).value_or(-1);
```

```cpp
// ✅ C++23: std::expected (值或错误)
std::expected<int, Error> parse(string_view s) {
    if (invalid) return std::unexpected(Error::Invalid);
    return value;
}
```

---

## 4. 字符串处理

```cpp
// ❌ 旧写法
void process(const std::string& s) { ... }
process("literal");  // 创建临时 string 对象！

// ✅ C++17: string_view (零拷贝)
void process(std::string_view sv) { ... }
process("literal");  // 无拷贝
process(stdString);  // 无拷贝
```

```cpp
// ❌ 旧写法
printf("Name: %s, Age: %d", name.c_str(), age);
std::ostringstream oss;
oss << "Name: " << name << ", Age: " << age;

// ✅ C++20: std::format
auto s = std::format("Name: {}, Age: {}", name, age);
std::format("{:.2f}", 3.14159);  // "3.14"
std::format("{:>10}", "hi");     // "        hi"
```

```cpp
// ✅ C++20: 字符串成员函数
if (s.starts_with("http://")) { ... }
if (s.ends_with(".txt")) { ... }
if (s.contains("error")) { ... }
```

---

## 5. 容器操作

```cpp
// ❌ 旧写法：erase-remove idiom
v.erase(std::remove(v.begin(), v.end(), 2), v.end());

// ✅ C++20: std::erase
std::erase(v, 2);
std::erase_if(v, [](int x) { return x < 0; });
```

```cpp
// ❌ 旧写法
if (m.find(key) != m.end()) { ... }

// ✅ C++20: contains
if (m.contains(key)) { ... }
```

```cpp
// ❌ 旧写法：需要 begin/end
std::sort(v.begin(), v.end());
auto it = std::find(v.begin(), v.end(), x);

// ✅ C++20: ranges 版本
std::ranges::sort(v);
auto it = std::ranges::find(v, x);
```

---

## 6. 数据处理管道 (Ranges)

```cpp
// ❌ 旧写法：需要中间容器
std::vector<int> filtered;
std::copy_if(v.begin(), v.end(), back_inserter(filtered),
             [](int x) { return x > 0; });
std::vector<int> result;
std::transform(filtered.begin(), filtered.end(),
               back_inserter(result), [](int x) { return x*x; });

// ✅ C++20: 管道操作 (惰性，无中间容器)
auto result = v
    | views::filter([](int x) { return x > 0; })
    | views::transform([](int x) { return x * x; });
```

### 常用 Views

| View | 作用 | 示例 |
|------|-----|------|
| `filter` | 过滤 | `v \| views::filter(pred)` |
| `transform` | 转换 | `v \| views::transform(fn)` |
| `take(n)` | 取前 n 个 | `v \| views::take(5)` |
| `drop(n)` | 跳过前 n 个 | `v \| views::drop(3)` |
| `reverse` | 反转 | `v \| views::reverse` |
| `keys` | map 的键 | `m \| views::keys` |
| `values` | map 的值 | `m \| views::values` |
| `iota(a,b)` | 生成 [a,b) | `views::iota(1, 10)` |
| `zip` | 并行迭代 | `views::zip(v1, v2)` (C++23) |

---

## 7. 类型约束 (Concepts)

```cpp
// ❌ 旧写法：SFINAE (难读)
template<typename T,
         typename = std::enable_if_t<std::is_integral_v<T>>>
void foo(T t) { ... }

// ✅ C++20: Concepts (清晰)
template<std::integral T>
void foo(T t) { ... }

// 或用 requires
template<typename T>
requires std::integral<T>
void foo(T t) { ... }

// 或 auto 简写
void foo(std::integral auto t) { ... }
```

### 常用标准概念

| 概念 | 含义 |
|-----|------|
| `std::integral` | 整数类型 |
| `std::floating_point` | 浮点类型 |
| `std::same_as<T, U>` | 类型相同 |
| `std::convertible_to<From, To>` | 可转换 |
| `std::derived_from<D, B>` | 派生关系 |
| `std::invocable<F, Args...>` | 可调用 |
| `std::ranges::range` | 是范围 |

---

## 8. 自动生成比较运算符

```cpp
// ❌ 旧写法：6 个运算符全写
bool operator==(const T&) const;
bool operator!=(const T&) const;
bool operator<(const T&) const;
bool operator<=(const T&) const;
bool operator>(const T&) const;
bool operator>=(const T&) const;

// ✅ C++20: 一行搞定
auto operator<=>(const T&) const = default;
```

---

## 9. Lambda 增强

```cpp
// C++14: 泛型 lambda
auto f = [](auto x) { return x * 2; };

// C++20: 模板 lambda
auto f = []<typename T>(T x) { return x * 2; };

// C++20: 带约束
auto f = []<typename T>(T x) requires std::integral<T> { ... };

// C++20: consteval lambda
auto f = [](int x) consteval { return x * x; };
```

---

## 10. 其他实用特性

### 属性

```cpp
[[nodiscard]]        // 返回值不能忽略
[[maybe_unused]]     // 可能未使用
[[likely]]           // 分支预测：可能执行
[[unlikely]]         // 分支预测：不太可能
[[deprecated("msg")]] // 已废弃
```

### 数学

```cpp
std::numbers::pi       // π
std::numbers::e        // e
std::numbers::sqrt2    // √2
std::midpoint(a, b)    // 安全的中点
std::lerp(a, b, t)     // 线性插值
```

### 位操作 (C++20)

```cpp
std::popcount(x)       // 位中 1 的个数
std::countl_zero(x)    // 前导 0 个数
std::countr_zero(x)    // 尾部 0 个数
std::has_single_bit(x) // 是否是 2 的幂
std::bit_ceil(x)       // 向上取到 2 的幂
std::bit_floor(x)      // 向下取到 2 的幂
```

### 日志/调试 (C++20)

```cpp
// 替代 __FILE__, __LINE__
void log(string_view msg,
         source_location loc = source_location::current()) {
    cout << loc.file_name() << ":" << loc.line()
         << " " << msg << "\n";
}
```

---

## 11. 编译期计算

```cpp
// constexpr: 可以编译期，也可以运行时
constexpr int factorial(int n) {
    int r = 1;
    for (int i = 2; i <= n; ++i) r *= i;
    return r;
}

// consteval: 强制编译期
consteval int square(int n) { return n * n; }

// constinit: 强制静态初始化
constinit int global = 42;
```

---

## 12. 版本特性速查

### C++17 核心
- 结构化绑定 `auto [a, b] = ...`
- if/switch 初始化 `if (auto x = ...; cond)`
- if constexpr
- 折叠表达式 `(args + ...)`
- CTAD (类模板参数推导)
- `[[nodiscard]]` `[[maybe_unused]]`

### C++17 库
- `std::optional`
- `std::variant`
- `std::any`
- `std::string_view`
- `std::filesystem`

### C++20 核心
- Concepts
- Ranges
- 协程
- 三路比较 `<=>`
- 模块
- `consteval` `constinit`
- `[[likely]]` `[[unlikely]]`

### C++20 库
- `std::format`
- `std::span`
- `std::source_location`
- `std::numbers`
- `std::bit_*`
- `.contains()` `.starts_with()` `.ends_with()`
- `std::erase()` `std::erase_if()`

### C++23 预览
- `std::expected`
- `std::print`
- `views::zip`
- `ranges::to<Container>()`
- `std::flat_map` `std::flat_set`

---

## 快速记忆口诀

```
optional 表可空，variant 存多型
string_view 省拷贝，span 引用连续行
ranges 管道连，concepts 约束明
format 格式化，三路比较一行定
if constexpr 编译选，协程异步不费心
```
