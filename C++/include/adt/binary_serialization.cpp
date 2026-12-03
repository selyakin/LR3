#include "binary_format.h"
#include "text_format.h"
#include "tree.h"

#include <algorithm>
#include <cstdint>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace std;

static_assert(numeric_limits<unsigned char>::digits == 8,
              "The binary format requires 8-bit bytes");

static constexpr char binaryMagic[] = {'L', 'R', '3', 'B'};

static void writeBytes(ostream& out, const char* data, streamsize count) {
    if (!out.write(data, count)) throw runtime_error("Cannot write binary ADT data");
}

static void readBytes(istream& in, char* data, streamsize count) {
    if (!in.read(data, count)) throw runtime_error("Cannot read binary ADT data");
}

static void writeU32(ostream& out, uint32_t value) {
    const unsigned char bytes[] = {
        static_cast<unsigned char>(value),
        static_cast<unsigned char>(value >> 8),
        static_cast<unsigned char>(value >> 16),
        static_cast<unsigned char>(value >> 24)
    };
    writeBytes(out, reinterpret_cast<const char*>(bytes), sizeof(bytes));
}

static uint32_t readU32(istream& in) {
    unsigned char bytes[4];
    readBytes(in, reinterpret_cast<char*>(bytes), sizeof(bytes));
    return static_cast<uint32_t>(bytes[0]) |
           (static_cast<uint32_t>(bytes[1]) << 8) |
           (static_cast<uint32_t>(bytes[2]) << 16) |
           (static_cast<uint32_t>(bytes[3]) << 24);
}

static void writeLength(ostream& out, size_t size) {
    if (size > numeric_limits<uint32_t>::max()) {
        throw length_error("Binary ADT count or string length exceeds 32 bits");
    }
    writeU32(out, static_cast<uint32_t>(size));
}

void BinaryFormat::writeHeader(ostream& out, BinaryKind kind, size_t count,
                               unsigned char version) {
    writeBytes(out, binaryMagic, sizeof(binaryMagic));
    const unsigned char metadata[] = {version, static_cast<unsigned char>(kind)};
    writeBytes(out, reinterpret_cast<const char*>(metadata), sizeof(metadata));
    writeLength(out, count);
}

uint32_t BinaryFormat::readHeader(istream& in, BinaryKind kind, unsigned char version) {
    char magic[sizeof(binaryMagic)];
    readBytes(in, magic, sizeof(magic));
    if (!std::equal(std::begin(binaryMagic), std::end(binaryMagic), magic)) {
        throw runtime_error("Invalid binary ADT signature");
    }

    unsigned char metadata[2];
    readBytes(in, reinterpret_cast<char*>(metadata), sizeof(metadata));
    if (metadata[0] != version) throw runtime_error("Unsupported binary ADT version");
    // В версии 1 тег 8 использовал тот же формат пар строк, что и тег 7.
    const bool legacyHash = version == 1 && kind == BinaryKind::HashTable && metadata[1] == 8;
    if (metadata[1] != static_cast<unsigned char>(kind) && !legacyHash) {
        throw runtime_error("Binary data describes a different ADT");
    }
    return readU32(in);
}

void BinaryFormat::writeString(ostream& out, const string& value) {
    writeLength(out, value.size());
    constexpr size_t chunkSize = 4096;
    for (size_t offset = 0; offset < value.size();) {
        const auto count = std::min(chunkSize, value.size() - offset);
        writeBytes(out, value.data() + offset, static_cast<streamsize>(count));
        offset += count;
    }
}

string BinaryFormat::readString(istream& in) {
    auto remaining = readU32(in);
    string value;
    char chunk[4096];
    while (remaining != 0) {
        const auto count = std::min(remaining, static_cast<uint32_t>(sizeof(chunk)));
        readBytes(in, chunk, static_cast<streamsize>(count));
        value.append(chunk, count);
        remaining -= count;
    }
    return value;
}

void BinaryFormat::writeInt32(ostream& out, int value) {
    const int64_t number = value;
    if (number < numeric_limits<int32_t>::min() ||
        number > numeric_limits<int32_t>::max()) {
        throw out_of_range("Tree value cannot be saved as a 32-bit integer");
    }
    writeU32(out, static_cast<uint32_t>(number));
}

int BinaryFormat::readInt32(istream& in) {
    int64_t number = readU32(in);
    if (number > numeric_limits<int32_t>::max()) {
        number -= int64_t{1} << 32;
    }
    if (number < numeric_limits<int>::min() || number > numeric_limits<int>::max()) {
        throw out_of_range("Saved tree value is outside the int range");
    }
    return static_cast<int>(number);
}

void BinaryFormat::writeByte(ostream& out, unsigned char value) {
    writeBytes(out, reinterpret_cast<const char*>(&value), 1);
}

unsigned char BinaryFormat::readByte(istream& in) {
    unsigned char value;
    readBytes(in, reinterpret_cast<char*>(&value), 1);
    return value;
}

void BinaryFormat::checkValueTag(istream& in, unsigned char tag) {
    if (readByte(in) != tag) throw runtime_error("Binary data uses a different value type");
}

void BinaryFormat::writeU64(ostream& out, uint64_t value) {
    unsigned char bytes[8];
    for (unsigned int i = 0; i < 8; ++i) {
        bytes[i] = static_cast<unsigned char>(value >> (i * 8));
    }
    writeBytes(out, reinterpret_cast<const char*>(bytes), sizeof(bytes));
}

uint64_t BinaryFormat::readU64(istream& in) {
    unsigned char bytes[8];
    readBytes(in, reinterpret_cast<char*>(bytes), sizeof(bytes));
    uint64_t value = 0;
    for (unsigned int i = 0; i < 8; ++i) {
        value |= static_cast<uint64_t>(bytes[i]) << (i * 8);
    }
    return value;
}

void CompleteBinaryTree::saveBinary(ostream& out) const {
    const auto values = getValuesBFS();
    BinaryFormat::writeHeader(out, BinaryKind::CompleteBinaryTree, values.size(), 1);
    for (int value : values) BinaryFormat::writeInt32(out, value);
}

void CompleteBinaryTree::loadBinary(istream& in) {
    const auto count = BinaryFormat::readHeader(in, BinaryKind::CompleteBinaryTree, 1);
    CompleteBinaryTree restored;
    for (uint32_t i = 0; i < count; ++i) restored.insert(BinaryFormat::readInt32(in));
    *this = std::move(restored);
}

void CompleteBinaryTree::saveText(ostream& out) const {
    const auto values = getValuesBFS();
    TextFormat::writeRecordHeader<int>(out, BinaryKind::CompleteBinaryTree, values.size());
    for (int value : values) TextFormat::writeValue(out, value);
}

void CompleteBinaryTree::loadText(istream& in) {
    const auto count = TextFormat::readRecordHeader<int>(in, BinaryKind::CompleteBinaryTree);
    CompleteBinaryTree restored;
    for (uint32_t i = 0; i < count; ++i) restored.insert(TextFormat::readValue<int>(in));
    *this = std::move(restored);
}
