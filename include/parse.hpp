#pragma once

#include <charconv>
#include <cinttypes>
#include <cstdlib>
#include <expected>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include "types.hpp"

namespace stdx::details {

// здесь ваш код

// Функция для парсинга значения с учетом спецификатора формата
template <typename T>
std::expected<T, scan_error> parse_value_with_format(std::string_view input, std::string_view fmt) {
    using T_clean=std::remove_cv_t<T>;
    if constexpr (std::same_as<T_clean,int8_t> || std::same_as<T_clean,int16_t> ||
                std::same_as<T_clean,int32_t> || std::same_as<T_clean,int64_t>) {
        if (fmt != "%d") return std::unexpected(scan_error{"Unsupported typename for the conversion specifier."});
    }
    else if constexpr (std::same_as<T_clean,uint8_t> || std::same_as<T_clean,uint16_t> ||
                std::same_as<T_clean,uint32_t> || std::same_as<T_clean,uint64_t>) {
        if (fmt != "%u") return std::unexpected(scan_error{"Unsupported typename for the conversion specifier."});
    }
    else if constexpr (std::same_as<T_clean,float> || std::same_as<T_clean,double>){
        if (fmt != "%f") return std::unexpected(scan_error{"Unsupported typename for the conversion specifier."});
    }
    else if constexpr(std::same_as<T_clean,std::string> || std::same_as<T_clean,std::string_view>){
        if(fmt == "%s") {
            if(std::same_as<T_clean,std::string>) return std::string(input);
            if(std::same_as<T_clean,std::string_view>) return input;
        }
        else return std::unexpected(scan_error{"Unsupported typename for the conversion specifier."});
    
    }
    return get_value<T_clean>(input);
}

template<typename T>
std::expected<T, scan_error> get_value(std::string_view input) {
    T value;
    auto [ptr, ec] = std::from_chars(input.begin(),input.end(),value);
    if(ec==std::errc()) return value;
    if(ec==std::errc::result_out_of_range) return std::unexpected(scan_error{"Number is out of range."});
    return std::unexpected(scan_error{"Unsuccessful scan."});
}

// Функция для проверки корректности входных данных и выделения из обеих строк интересующих данных для парсинга
template <typename... Ts>
std::expected<std::pair<std::vector<std::string_view>, std::vector<std::string_view>>, scan_error>
parse_sources(std::string_view input, std::string_view format) {
    std::vector<std::string_view> format_parts;  // Части формата между {}
    std::vector<std::string_view> input_parts;
    size_t start = 0;
    while (true) {
        size_t open = format.find('{', start);
        if (open == std::string_view::npos) {
            break;
        }
        size_t close = format.find('}', open);
        if (close == std::string_view::npos) {
            break;
        }

        // Если между предыдущей } и текущей { есть текст,
        // проверяем его наличие во входной строке
        if (open > start) {
            std::string_view between = format.substr(start, open - start);
            auto pos = input.find(between);
            if (input.size() < between.size() || pos == std::string_view::npos) {
                return std::unexpected(scan_error{"Unformatted text in input and format string are different"});
            }
            if (start != 0) {
                input_parts.emplace_back(input.substr(0, pos));
            }

            input = input.substr(pos + between.size());
        }

        // Сохраняем спецификатор формата (то, что между {})
        format_parts.push_back(format.substr(open + 1, close - open - 1));
        start = close + 1;
    }

    // Проверяем оставшийся текст после последней }
    if (start < format.size()) {
        std::string_view remaining_format = format.substr(start);
        auto pos = input.find(remaining_format);
        if (input.size() < remaining_format.size() || pos == std::string_view::npos) {
            return std::unexpected(scan_error{"Unformatted text in input and format string are different"});
        }
        input_parts.emplace_back(input.substr(0, pos));
        input = input.substr(pos + remaining_format.size());
    } else {
        input_parts.emplace_back(input);
    }
    return std::pair{format_parts, input_parts};
}

}  // namespace stdx::details