#include "formatter_factory.h"

#include <utility>

#include"base_formatter.h"


void FormatterFactory::Register(char flag, FormatterFactory::Creator creator) {
    map_[flag] = std::move(creator);
}

FormatterFactory::FormatterFactory() {
    Register('l', [] {
        return std::make_unique<LogLevelFormatter>();
    });

    Register('D', [] {
        return std::make_unique<TimestampDateFormatter>();
    });

    Register('S', [] {
        return std::make_unique<TimestampSecondsFormatter>();
    });

    Register('M', [] {
        return std::make_unique<TimestampMillisecondsFormatter>();
    });

    Register('p', [] {
        return std::make_unique<ProcessIdFormatter>();
    });

    Register('t', [] {
        return std::make_unique<ThreadIdFormatter>();
    });

    Register('#', [] {
        return std::make_unique<LineFormatter>();
    });

    Register('F', [] {
        return std::make_unique<FileNameFormatter>();
    });

    Register('f', [] {
        return std::make_unique<FuncNameFormatter>();
    });

    Register('v', [] {
        return std::make_unique<LogInfoFormatter>();
    });

}

FormatterFactory& FormatterFactory::GetInstance() {
    static FormatterFactory factory;
    return factory;
}

std::unique_ptr<BaseFormatter> FormatterFactory::CreateFormatter(char flag) {
    if (auto it = map_.find(flag);it != map_.end()) {
        return it->second();
    }

    auto formatter = std::make_unique<AggregateFormatter>();
    formatter->AddCh('%');
    formatter->AddCh(flag);
    return formatter;
}