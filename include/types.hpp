#pragma once
#include <string>

namespace stdx::details {

// Класс для хранения ошибки неуспешного сканирования

struct scan_error {
    std::string message;
};

// Шаблонный класс для хранения результатов успешного сканирования

template <typename... Ts>
struct scan_result {
    template <typename... Ts_>
    scan_result(Ts_&&... vals):values_(std::forward<Ts_>(vals)...) {};
    std::tuple<Ts...> values_;

    inline auto values() { return values_; };
};

} // namespace stdx::details
