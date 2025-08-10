#pragma once

#include <string>
#include <type_traits>
#include <fmt/format.h>
#include <source_location>
#include <string_view>
#include <array>

namespace logger {
constexpr int LEVEL_TRACE = 0;
constexpr int LEVEL_DEBUG = 1;
constexpr int LEVEL_INFO = 2;
constexpr int LEVEL_WARN = 3;
constexpr int LEVEL_ERROR = 4;
constexpr int LEVEL_CRITICAL = 5;
constexpr int LEVEL_OFF = 6;

using MemoryBuffer = std::string;

template <typename... Args>
using FormatString = fmt::format_string<Args...>;

/**
 * 判断类型 T 是否可作为 fmt 的基本格式化字符串类型。
 * 条件是 T 可转换为 fmt::basic_string_view<Char>，或等于 fmt::runtime_format_string<Char>。
 * @tparam T 待检测类型
 * @tparam Char 字符类型，默认为 char
 */
template <typename T, typename Char = char>
struct is_convertible_to_basic_string
    : std::integral_constant<bool,
                             std::is_convertible_v<T, fmt::basic_string_view<Char>> ||
                             std::is_same_v<std::remove_cvref_t<T>, fmt::runtime_format_string<Char>>> {
};


/**
 * 判断类型 T 是否可作为 fmt 的任意字符类型格式化字符串（char 或 wchar_t）。
 * @tparam T 待检测类型
 */
template <typename T>
struct is_convertible_to_any_format_string
    : std::integral_constant<bool,
                             is_convertible_to_basic_string<T, char>::value ||
                             is_convertible_to_basic_string<T, wchar_t>::value> {
};


enum class LogLevel {
    kTrace = LEVEL_TRACE,
    kDebug = LEVEL_DEBUG,
    kInfo = LEVEL_INFO,
    kWarn = LEVEL_WARN,
    kError = LEVEL_ERROR,
    kCritical = LEVEL_CRITICAL,
    kOff = LEVEL_OFF
};


constexpr std::array<std::string_view,6>LevelStrings{"TRACE","DEBUG","INFO","WARN","ERROR","CRITICAL"};

constexpr int LOGGER_ACTIVE_LEVEL = LEVEL_TRACE;

class SourceLocation {
public:
    // 构造函数，默认获取当前调用位置的 source_location
    explicit SourceLocation(const std::source_location& loc = std::source_location::current())
        : src_location_(loc) {
    }

    // 返回简化后的文件名（只含文件名，不含路径）
    [[nodiscard]] constexpr std::string_view file_name() const noexcept {
        return extract_file_name(src_location_.file_name());
    }

    // 返回完整的文件路径
    [[nodiscard]] constexpr std::string_view absolute_file_name() const noexcept {
        return src_location_.file_name();
    }

    // 返回代码行号
    [[nodiscard]] constexpr unsigned int line() const noexcept {
        return src_location_.line();
    }

    // 返回函数名
    [[nodiscard]] constexpr std::string_view function_name() const noexcept {
        return src_location_.function_name();
    }

private:
    // 从绝对路径中提取文件名，支持 '/' 和 '\' 分隔符
    static constexpr std::string_view extract_file_name(const std::string_view& abs_path) {
        size_t pos = abs_path.find_last_of("/\\");
        if (pos == std::string_view::npos) {
            return abs_path;
        }
        return abs_path.substr(pos + 1);
    }

private:
    std::source_location src_location_;
};
}