#pragma once
#include <string>
#include <vector>
#include <memory>

#include "base_formatter.h"
#include "logger/protobuf/effective_message.pb.h"


namespace decoder {

/**
 * @brief DecodeFormatter 负责根据用户自定义的日志 pattern
 *        将 EffectiveMsg 对象格式化为字符串
 *
 * 功能：
 * 1. 解析日志 pattern（例如 "[%l][%D:%S][%p:%t][%F:%f:%#]%v"），
 *    将其中的占位符转换为对应的 BaseFormatter 实例。
 * 2. 按顺序调用各个 BaseFormatter，将 EffectiveMsg 中的数据格式化
 *    并拼接为最终输出字符串。
 */
    class DecodeFormatter {
    public:
        /**
         * @brief 设置日志格式 pattern
         * @param pattern 日志格式字符串，例如 "[%l][%D:%S][%p:%t][%F:%f:%#]%v"
         *
         * 解析 pattern 并生成 formatters_ 列表，每个占位符对应一个 BaseFormatter。
         */
        void SetPattern(const std::string& pattern);

        /**
         * @brief 将单条 EffectiveMsg 按格式化器格式化为字符串
         * @param msg 输入日志消息
         * @param dest 输出字符串，格式化后的内容追加到 dest
         */
        void Format(const EffectiveMsg& msg, std::string& dest);

    private:
        /// 存储解析后的 BaseFormatter 列表，每个 formatter 对应 pattern 中的一个占位符或普通字符
        std::vector<std::unique_ptr<BaseFormatter>> formatters_;
    };

} // namespace decoder
