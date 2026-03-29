#pragma once

#include "parse.hpp"
#include "types.hpp"
#include <utility>
#include <optional>

namespace stdx {

template <typename... Ts, size_t... Idxs>
std::expected<details::scan_result<Ts...>, details::scan_error>
get_values(std::index_sequence<Idxs...>, std::vector<std::string_view> &input, std::vector<std::string_view> &format) {
    auto res = std::tuple (
        details::parse_value_with_format<Ts>(input[Idxs],format[Idxs])...
    );
    std::optional<details::scan_error> error;
    ([&] {
        if(!error.has_value() && !std::get<Idxs>(res).has_value()) {
            error=std::get<Idxs>(res).error();
        }
    }(), ...);
    if(error.has_value()) return std::unexpected(error.value());
    return details::scan_result<Ts...>(std::get<Idxs>(res).value()...);
}

template <typename... Ts>
std::expected<details::scan_result<Ts...>, details::scan_error> scan(std::string_view input, std::string_view format) {
    if(input.empty() || format.empty()) return std::unexpected(details::scan_error{"Input or format is empty."}); 
    auto parsed = details::parse_sources(input,format);
    if (!parsed.has_value()) return std::unexpected(parsed.error());
    return get_values<Ts...>(std::index_sequence_for<Ts...>{},parsed->second,parsed->first);  
}

} // namespace stdx
