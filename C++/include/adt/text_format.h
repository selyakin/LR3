#pragma once

#include "binary_format.h"

#include <charconv>
#include <iomanip>
#include <istream>
#include <ostream>
#include <system_error>

class TextFormat {
public:
    template<class... Types>
    static void writeRecordHeader(std::ostream& out, BinaryKind kind, std::size_t count) {
        if (count > std::numeric_limits<std::uint32_t>::max()) {
            throw std::length_error("Text ADT count exceeds 32 bits");
        }
        out << "LR3T 1 " << std::to_string(static_cast<unsigned int>(kind))
            << ' ' << std::to_string(count) << '\n';
        if (!out) throw std::runtime_error("Cannot write text ADT header");
    }

    template<class... Types>
    static std::uint32_t readRecordHeader(std::istream& in, BinaryKind kind) {
        std::string magic;
        if (!(in >> magic) || magic != "LR3T" || readValue<unsigned int>(in) != 1) {
            throw std::runtime_error("Invalid text ADT header");
        }
        if (readValue<unsigned int>(in) != static_cast<unsigned int>(kind)) {
            throw std::runtime_error("Text data describes a different ADT");
        }
        return readValue<std::uint32_t>(in);
    }

    template<class T>
    static void writeValue(std::ostream& out, const T& value) {
        if constexpr (std::is_same_v<T, std::string>) {
            out << std::quoted(value);
        } else {
            static_assert(std::is_integral_v<T>, "Text serialization supports strings and integers");
            using Number = std::conditional_t<std::is_signed_v<T>, std::intmax_t, std::uintmax_t>;
            out << std::to_string(static_cast<Number>(value));
        }
        if (!(out << '\n')) throw std::runtime_error("Cannot write text ADT value");
    }

    template<class T>
    static T readValue(std::istream& in) {
        if constexpr (std::is_same_v<T, std::string>) {
            std::string value;
            in >> std::ws;
            if (in.peek() != '"' || !(in >> std::quoted(value))) {
                throw std::runtime_error("Invalid text ADT string");
            }
            return value;
        } else {
            static_assert(std::is_integral_v<T>, "Text serialization supports strings and integers");
            using Number = std::conditional_t<std::is_signed_v<T>, std::intmax_t, std::uintmax_t>;
            std::string token;
            if (!(in >> token)) throw std::runtime_error("Cannot read text ADT integer");
            Number value = 0;
            const auto* end = token.data() + token.size();
            const auto result = std::from_chars(token.data(), end, value);
            if (result.ec != std::errc{} || result.ptr != end ||
                value < static_cast<Number>(std::numeric_limits<T>::min()) ||
                value > static_cast<Number>(std::numeric_limits<T>::max())) {
                throw std::runtime_error("Invalid text ADT integer");
            }
            return static_cast<T>(value);
        }
    }
};

