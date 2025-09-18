# HyperDB

**HyperDB** 是一个基于 LSM 树（Log-Structured Merge Tree）设计的高性能键值存储引擎，采用 **C++20** 开发，使用 **CMake** 进行构建。它支持多级存储、层级合并、WriteAheadLog、MVCC 和布隆过滤器，适合构建现代高性能存储系统。

## 特性

- **高性能存储引擎**：基于 LSM 树结构，优化写入性能
- **现代 C++ 实现**：采用 **C++20** 标准，利用现代 C++ 特性
- **多级存储架构**：内存表 + 多级 SST 文件存储
- **高级事务支持**：
  - MVCC（多版本并发控制）
  - 支持四种隔离级别（读未提交、读已提交、可重复读、可序列化）
- **持久化保障**：
  - WriteAheadLog（预写日志）确保数据不丢失
  - 崩溃恢复机制
- **高效查询优化**：
  - 布隆过滤器减少不必要的磁盘访问
  - 块缓存提高热点数据访问速度
- **灵活查询支持**：点查询、范围查询、前缀查询
- **批量操作**：支持批量写入和删除

## 架构设计

HyperDB 采用分层架构设计，主要包括以下核心组件：

1. **HyperDB/HyperEngine**：提供高层 API 接口，管理 LSM 引擎和事务
2. **LSM 存储引擎**：实现 LSM 树的核心逻辑，管理内存表和 SST 文件
3. **事务管理**：提供事务隔离级别支持，实现 MVCC 并发控制
4. **内存表**：基于跳表实现，支持高效的插入、删除和查询
5. **SST 表**：不可变的持久化数据结构，按块组织数据
6. **WAL**：确保数据持久性和事务安全，支持系统崩溃恢复
7. **辅助组件**：布隆过滤器、块缓存、迭代器等

## 基本使用

```cpp
#include "hyper_core/hyper_engine.h"

int main() {
    // 创建数据库实例
    hyperdb::HyperDB db("./data");
    
    // 写入数据
    db.Put("key1", "value1");
    
    // 读取数据
    auto value = db.Get("key1");
    if (value) {
        std::cout << "Value: " << *value << std::endl;
    }
    
    // 事务示例
    auto trx = db.BeginTransaction(hyperdb::IsolationLevel::Repeatable_Read);
    trx->Put("user:1", "张三");
    trx->Commit();
    
    return 0;
}
```

## 构建与安装

### 依赖

构建本项目前请确保已经下载安装以下依赖:

- **CMake 3.30+**: 本项目使用 CMake 构建
- **C++20 编译器**: GCC 11+ / Clang 12+ / MSVC 2019+
- **Gtest**: 用于单元测试
- **muduo**: server 部分使用 muduo 网络库
- **fmt**: 用作字符串格式化（已包含在 third_party）
- **spdlog**: 用作日志记录（已包含在 third_party）

### 构建步骤

```bash
# 创建构建目录
mkdir build && cd build

# 配置
cmake ..

# 构建
make -j$(nproc)  # Linux/macOS
# 或
cmake --build . --config Release  # Windows

# 运行测试
make test  # Linux/macOS
# 或
ctest -C Release  # Windows
```

## 核心 API

```cpp
// 创建/打开数据库
explicit HyperDB(const std::filesystem::path& path);

// 基本操作
std::optional<std::string> Get(const std::string& key);
void Put(const std::string& key, const std::string& value);
void Remove(const std::string& key);

// 批量操作
void PutBatch(const std::vector<std::pair<std::string, std::string>>& keys_and_values);
void RemoveBatch(const std::vector<std::string>& keys);

// 事务支持
std::shared_ptr<TrxContext> BeginTransaction(enum IsolationLevel level = IsolationLevel::Repeatable_Read);