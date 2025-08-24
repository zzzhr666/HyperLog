#pragma once

#include <unordered_map>
#include <functional>
#include <memory>


/*
 * ================= FormatterFactory 简明说明 =================
 *
 * 功能：
 *   - 管理日志 pattern 中的占位符 (%X) 与对应的 Formatter。
 *   - 可通过 Register(char flag, Creator creator) 注册自定义占位符。
 *     示例：Register('x', [] { return std::make_unique<MyFormatter>(); });
 *
 * 默认占位符：
 *   %l → LogLevelFormatter          日志等级
 *   %D → TimestampDateFormatter     日期时间
 *   %S → TimestampSecondsFormatter  Unix 时间戳 (秒)
 *   %M → TimestampMillisecondsFormatter Unix 时间戳 (毫秒)
 *   %p → ProcessIdFormatter         进程 ID
 *   %t → ThreadIdFormatter          线程 ID
 *   %# → LineFormatter              行号
 *   %F → FileNameFormatter          文件名
 *   %f → FuncNameFormatter          函数名
 *   %v → LogInfoFormatter           日志正文
 *
 * 未注册占位符会使用 AggregateFormatter 输出原始 %X。
 *
 * 示例 pattern：
 *   "[%l][%D:%S][%p:%t][%F:%f:%#]%v"
 * 输出示例：
 *   [INFO][2025-08-23 12:26:58][53127:12345][log_example.cpp:void log_example():86]Test message
 *
 * =============================================================
 */




class BaseFormatter;
/**
 * @brief FormatterFactory 是日志格式化器的工厂类
 *
 * 使用单例模式管理所有 BaseFormatter 派生类的创建，
 * 根据 pattern 中的占位符字符创建对应的 Formatter 实例。
 *
 * 用法示例：
 *
 * // 获取单例工厂
 * auto& factory = FormatterFactory::GetInstance();
 *
 * // 创建一个 LogLevelFormatter
 * std::unique_ptr<BaseFormatter> fmt = factory.CreateFormatter('l');
 */
class FormatterFactory {
public:
    /// 工厂方法类型，返回一个 BaseFormatter 的唯一指针
    using Creator = std::function<std::unique_ptr<BaseFormatter>()>;

    /**
     * @brief 获取单例实例
     * @return FormatterFactory& 单例引用
     */
    static FormatterFactory& GetInstance();

    /**
     * @brief 注册一个 flag 对应的 Formatter 创建方法
     * @param flag pattern 中的占位符字符，如 'l'、'D' 等
     * @param creator 创建该 Formatter 的函数
     */
    void Register(char flag, Creator creator);

    /**
     * @brief 根据 flag 创建对应的 Formatter 实例
     * @param flag pattern 中的占位符字符
     * @return std::unique_ptr<BaseFormatter> 创建好的 Formatter 实例
     *
     * 如果 flag 未注册，默认返回一个 AggregateFormatter，用于存储原字符
     */
    std::unique_ptr<BaseFormatter> CreateFormatter(char flag);

    // 禁用拷贝构造与赋值
    FormatterFactory(const FormatterFactory&) = delete;
    FormatterFactory& operator=(const FormatterFactory&) = delete;

private:
    /// 构造函数为私有，单例模式使用
    FormatterFactory();

private:
    /// 存储 flag -> Formatter 创建方法的映射表
    std::unordered_map<char, std::function<std::unique_ptr<BaseFormatter>()>> map_;
};
