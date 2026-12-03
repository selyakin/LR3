#pragma once

#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>

enum class BinaryKind : unsigned char {
    Array = 1,
    SinglyLinkedList = 2,
    DoublyLinkedList = 3,
    Stack = 4,
    Queue = 5,
    CompleteBinaryTree = 6,
    HashTable = 7
};

class BinaryFormat {
public:
    static void writeHeader(std::ostream& out, BinaryKind kind, std::size_t count,
                            unsigned char version);
    static std::uint32_t readHeader(std::istream& in, BinaryKind kind, unsigned char version);
    static void writeInt32(std::ostream& out, int value);
    static int readInt32(std::istream& in);

    template<class... Types>
    static void writeRecordHeader(std::ostream& out, BinaryKind kind, std::size_t count) {
        if constexpr ((std::is_same_v<Types, std::string> && ...)) {
            writeHeader(out, kind, count, 1);
        } else {
            writeHeader(out, kind, count, 2);
            (writeByte(out, valueTag<Types>()), ...);
        }
    }

    template<class... Types>
    static std::uint32_t readRecordHeader(std::istream& in, BinaryKind kind) {
        if constexpr ((std::is_same_v<Types, std::string> && ...)) {
            return readHeader(in, kind, 1);
        } else {
            const auto count = readHeader(in, kind, 2);
            (checkValueTag(in, valueTag<Types>()), ...);
            return count;
        }
    }

    template<class T>
    static void writeValue(std::ostream& out, const T& value) {
        if constexpr (std::is_same_v<T, std::string>) {
            writeString(out, value);
        } else if constexpr (std::is_same_v<T, bool>) {
            writeByte(out, value ? 1 : 0);
        } else {
            static_assert(std::is_integral_v<T> && sizeof(T) <= sizeof(std::uint64_t),
                          "Binary serialization supports std::string and integral types up to 64 bits");
            writeU64(out, static_cast<std::uint64_t>(value));
        }
    }

    template<class T>
    static T readValue(std::istream& in) {
        if constexpr (std::is_same_v<T, std::string>) {
            return readString(in);
        } else if constexpr (std::is_same_v<T, bool>) {
            const auto value = readByte(in);
            if (value > 1) throw std::runtime_error("Invalid binary bool value");
            return value != 0;
        } else {
            static_assert(std::is_integral_v<T> && sizeof(T) <= sizeof(std::uint64_t),
                          "Binary serialization supports std::string and integral types up to 64 bits");
            const auto bits = readU64(in);
            if constexpr (std::is_signed_v<T>) {
                const auto maxSigned = static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max());
                const auto value = bits <= maxSigned
                    ? static_cast<std::int64_t>(bits)
                    : -1 - static_cast<std::int64_t>(std::numeric_limits<std::uint64_t>::max() - bits);
                if (value < std::numeric_limits<T>::min() || value > std::numeric_limits<T>::max()) {
                    throw std::runtime_error("Binary integer is outside the destination type range");
                }
                return static_cast<T>(value);
            } else {
                if (bits > std::numeric_limits<T>::max()) {
                    throw std::runtime_error("Binary integer is outside the destination type range");
                }
                return static_cast<T>(bits);
            }
        }
    }

private:
    template<class T>
    static constexpr unsigned char valueTag() {
        if constexpr (std::is_same_v<T, std::string>) return 1;
        if constexpr (std::is_same_v<T, bool>) return 2;
        if constexpr (std::is_signed_v<T>) return 3;
        return 4;
    }

    static void writeByte(std::ostream& out, unsigned char value);
    static unsigned char readByte(std::istream& in);
    static void checkValueTag(std::istream& in, unsigned char tag);
    static void writeU64(std::ostream& out, std::uint64_t value);
    static std::uint64_t readU64(std::istream& in);
    static void writeString(std::ostream& out, const std::string& value);
    static std::string readString(std::istream& in);
};

