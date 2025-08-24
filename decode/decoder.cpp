
#include "decoder.h"
#include "internal_log.h"

decoder::Decoder::Decoder(decoder::Decoder::DecodeConfig config)
        : config_(std::move(config)),
          compression_(std::make_unique<logger::compress::ZstdCompress>()),
          decode_formatter_(std::make_unique<decoder::DecodeFormatter>()) {
}

void decoder::Decoder::SetPattern(const std::string& pattern) {
    decode_formatter_->SetPattern(pattern);
}

void decoder::Decoder::FormatMessage(const EffectiveMsg& msg, std::string& output) {
    decode_formatter_->Format(msg, output);
}

std::vector<char> decoder::Decoder::ReadFile_(const std::filesystem::path& file_path) {
    std::ifstream ifs(file_path, std::ios::binary | std::ios::ate);
    if (!ifs.is_open()) {
        LOG_ERROR("Failed to open file {}.", file_path.string());
        throw std::runtime_error("ReadFile_: open file failed.");
    }
    //通过当前读指针位置得到文件大小
    auto size = ifs.tellg();

    //将读指针移动到文件头
    ifs.seekg(0, std::ios::beg);

    std::vector<char> buffer(size);
    if (!ifs.read(buffer.data(), size)) {
        LOG_ERROR("Failed to read file.");
        throw std::runtime_error("ReadFile_: read file failed.");
    }

    return buffer;

}

void decoder::Decoder::DecodeItemData_(const void* input, size_t input_size, std::string& output) {
    if (input_size < sizeof(ItemHeader)) {
        LOG_ERROR("Unable to Decode because of uncorrected file size.");
        throw std::runtime_error("DecodeItemData_: missing header.");
    }
    auto header = reinterpret_cast<const ItemHeader*>(input);
    if (header->magic != ItemHeader::kItemMagic) {
        LOG_ERROR("Unable to Decode because of uncorrected magic number.");
        throw std::runtime_error("DecodeItemData_: wrong magic number");
    }
    LOG_INFO("magic={}, header_size={}, item_size={}, input_size={}",
             header->magic, sizeof(ItemHeader), header->item_size, input_size);


    const char* data = static_cast<const char*>(input);
    std::string decrypted_str;

    crypto_->Decrypt(data + sizeof(ItemHeader), header->item_size, decrypted_str);
    LOG_INFO("compressed_size:{}", header->compressed_size);
    LOG_INFO("before decompress:{}", logger::crypto::BinaryKeyToHex(decrypted_str));
    std::string decompressed_str = compression_->Decompress(decrypted_str.data(), header->compressed_size);
    LOG_INFO("after decompress:{}", logger::crypto::BinaryKeyToHex(decompressed_str));
    LOG_INFO("decompress_str_.size:{}", decompressed_str.size());
    EffectiveMsg msg;
    msg.ParseFromString(decompressed_str);
    FormatMessage(msg, output);
    output += '\n';

}

void decoder::Decoder::DecodeChunkData_(const void* input, size_t input_size, std::string& output) {
    if (input_size < sizeof(ChunkHeader)) {
        LOG_ERROR("Unable to decode because of uncorrected header.");
        throw std::runtime_error("DecodeChunkData: missing header.");
    }
    auto header = reinterpret_cast<const ChunkHeader*>(input);
    if (header->magic != ChunkHeader::kChunkMagic) {
        LOG_ERROR("Unable to decode because of uncorrected magic number.");
        throw std::runtime_error("DecodeChunkData: wrong magic number.");
    }
    auto public_key = header->client_public_key;
    std::string shared_key = logger::crypto::GenerateEcdhSharedSecret(config_.private_key,
                                                                      std::string(public_key.begin(),
                                                                                  public_key.end()));
    crypto_ = std::make_unique<logger::crypto::AesCrypto>(shared_key);
    const char* cur = static_cast<const char*>(input) + sizeof(ChunkHeader);
    const char* end = static_cast<const char*>(input) + input_size;
    while (cur + sizeof(ItemHeader) <= end) {
        auto item_header = reinterpret_cast<const ItemHeader*>(cur);
        size_t item_size = item_header->item_size;
        if (cur + sizeof(ItemHeader) + item_size > end) {
            LOG_ERROR("Unable to decode because item size out of range.");
            throw std::runtime_error("DecodeChunkData_: item_size out of range");
        }
        DecodeItemData_(cur, sizeof(ItemHeader) + item_size, output);
        cur += sizeof(ItemHeader) + item_size;
    }
}

void decoder::Decoder::DecodeFile() {
    SetPattern(config_.pattern);
    auto file_data = ReadFile_(config_.file_path);
    const char* cur = file_data.data();
    const char* end = file_data.data() + file_data.size();
    std::ofstream ofs(config_.output_file_path, std::ios::out | std::ios::trunc);
    if (!ofs.is_open()) {
        LOG_ERROR("Unable to create or open the output file in {}.", config_.output_file_path.string());
        throw std::runtime_error("DecodeFile: cannot open file.");
    }
    while (cur + sizeof(ChunkHeader) <= end) {
        auto chunk_header = reinterpret_cast<const ChunkHeader*>(cur);
        size_t chunk_size = chunk_header->chunk_size;
        if (cur + sizeof(ChunkHeader) + chunk_size > end) {
            LOG_ERROR("Unable to decode because chunk size out of range.");
            throw std::runtime_error("DecodeFile: chunk_size out of range.");
        }
        std::string chunk_output;
        DecodeChunkData_(cur, sizeof(ChunkHeader) + chunk_size, chunk_output);

        ofs << chunk_output;

        cur += sizeof(ChunkHeader) + chunk_size;
    }

}