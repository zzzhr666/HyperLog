#pragma once


#include "logger/log_defs.h"
#include "logger/protobuf/effective_message.pb.h"

/**
 * @brief BaseFormatter 是日志格式化器的基类
 *
 * 每个子类对应日志 pattern 中的一个占位符（如 %l、%D、%S 等），
 * 用于将 EffectiveMsg 对象中的内容格式化为字符串。
 */
class BaseFormatter {
public:
    BaseFormatter() = default;
    virtual ~BaseFormatter() = default;

    /**
     * @brief 格式化日志消息
     * @param msg 输入的日志消息
     * @param buffer 输出字符串，格式化后的内容追加到 buffer
     */
    virtual void Format(const EffectiveMsg& msg, std::string& buffer) = 0;
};

/**
 * @brief 日志等级格式化器，对应 pattern 中的 %l
 */
class LogLevelFormatter final : public BaseFormatter {
public:
    LogLevelFormatter() = default;
    ~LogLevelFormatter() override = default;

    void Format(const EffectiveMsg& msg, std::string& buffer) override;
};

/**
 * @brief 聚合字符格式化器，用于存储普通文本（非 % 开头的占位符）
 *
 * 例如 pattern 中的中括号、冒号等字符会被聚合到此类中。
 */
class AggregateFormatter final : public BaseFormatter {
public:
    AggregateFormatter() : str_() {}
    ~AggregateFormatter() override = default;

    /**
     * @brief 添加字符到聚合字符串
     */
    void AddCh(char ch);

    void Format(const EffectiveMsg &msg, std::string &buffer) override;

private:
    std::string str_; ///< 存储普通字符
};

/**
 * @brief 日期格式化器，对应 pattern 中的 %D
 * 输出形如 YYYY-MM-DD HH:MM:SS
 */
class TimestampDateFormatter final: public BaseFormatter {
public:
    TimestampDateFormatter() = default;
    ~TimestampDateFormatter() override = default;

    void Format(const EffectiveMsg &msg, std::string &buffer) override;
};

/**
 * @brief 秒级时间戳格式化器，对应 pattern 中的 %S
 * 输出 Unix 时间戳（秒）
 */
class TimestampSecondsFormatter final: public BaseFormatter {
public:
    TimestampSecondsFormatter()  = default;
    ~TimestampSecondsFormatter() override = default;

    void Format(const EffectiveMsg &msg, std::string &buffer) override;
};

/**
 * @brief 毫秒级时间戳格式化器，对应 pattern 中的 %M
 * 输出 Unix 时间戳（毫秒）
 */
class TimestampMillisecondsFormatter final : public BaseFormatter {
public:
    TimestampMillisecondsFormatter() = default;
    ~TimestampMillisecondsFormatter() override = default;

    void Format(const EffectiveMsg &msg, std::string &buffer) override;
};

/**
 * @brief 进程 ID 格式化器，对应 pattern 中的 %p
 */
class ProcessIdFormatter final : public BaseFormatter {
public:
    ProcessIdFormatter() = default;
    ~ProcessIdFormatter() override = default;

    void Format(const EffectiveMsg &msg, std::string &buffer) override;
};

/**
 * @brief 线程 ID 格式化器，对应 pattern 中的 %t
 */
class ThreadIdFormatter final : public BaseFormatter {
public:
    ThreadIdFormatter() = default;
    ~ThreadIdFormatter() override = default;

    void Format(const EffectiveMsg &msg, std::string &buffer) override;
};

/**
 * @brief 行号格式化器，对应 pattern 中的 %#
 */
class LineFormatter final : public BaseFormatter {
public:
    LineFormatter() = default;
    ~LineFormatter() override = default;

    void Format(const EffectiveMsg &msg, std::string &buffer) override;
};

/**
 * @brief 函数名格式化器，对应 pattern 中的 %f
 */
class FuncNameFormatter final : public BaseFormatter {
public:
    FuncNameFormatter() = default;
    ~FuncNameFormatter() override = default;

    void Format(const EffectiveMsg &msg, std::string &buffer) override;
};

/**
 * @brief 文件名格式化器，对应 pattern 中的 %F
 */
class FileNameFormatter final : public BaseFormatter {
public:
    FileNameFormatter() = default;
    ~FileNameFormatter() override = default;

    void Format(const EffectiveMsg &msg, std::string &buffer) override;
};

/**
 * @brief 日志内容格式化器，对应 pattern 中的 %v
 * 输出日志正文
 */
class LogInfoFormatter final  : public BaseFormatter {
public:
    LogInfoFormatter() = default;
    ~LogInfoFormatter() override = default;

    void Format(const EffectiveMsg &msg, std::string &buffer) override;
};
