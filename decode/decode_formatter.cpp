#include "decode_formatter.h"
#include "formatter_factory.h"

void decoder::DecodeFormatter::SetPattern(const std::string& pattern) {
    formatters_.clear();
    std::unique_ptr<AggregateFormatter> user_chars;
    for (auto it = pattern.begin(); it != pattern.end(); ++it) {
        if (*it == '%') {
            if (user_chars) {
                formatters_.push_back(std::move(user_chars));
                user_chars.reset();
            }
            ++it;
            if (it == pattern.end()) {
                break;
            }
            formatters_.push_back(FormatterFactory::GetInstance().CreateFormatter(*it));
        } else {
            if (!user_chars) {
                user_chars = std::make_unique<AggregateFormatter>();
            }
            user_chars->AddCh(*it);
        }

    }
    if (user_chars) {
        formatters_.push_back(std::move(user_chars));
    }
}

void decoder::DecodeFormatter::Format(const EffectiveMsg& msg, std::string& dest) {
    for (auto& formatter: formatters_) {
        formatter->Format(msg, dest);
    }
}
