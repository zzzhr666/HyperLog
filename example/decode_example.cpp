#include <fstream>
#include <string>
#include <iostream>

#include "decode/decoder.h"
#include "log_example.cpp"
/*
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
*/
void decode(){
    std::ifstream ifs("./server_private.key", std::ios::binary | std::ios::ate);

    auto size = ifs.tellg();
    ifs.seekg(0, std::ios::beg);

    std::string pri_key(size, '\0');
    ifs.read(&pri_key[0], size);

    decoder::Decoder::DecodeConfig config;
    config.file_path = "./log/log_demo_20250823125347.103977521.log";
    config.output_file_path = "./log/decode.log";
    config.private_key = pri_key;
    config.pattern = "[%l][%D][%p:%t][%F:%f:%#]%v";

    decoder::Decoder decoder(config);

    decoder.DecodeFile();
}

int main() {
//    log_example();
    decode();
}