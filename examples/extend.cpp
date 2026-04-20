// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <beman/monadics/monadics.hpp>

#include <cstdlib>
#include <optional>

#include <beman/monadics/detail/utility.hpp>

template<typename T>
struct beman::monadics::box_traits<std::optional<T>> {
    [[nodiscard]] inline static constexpr auto error() noexcept { return std::nullopt; }
};

// value_or — no new interface requirements:
template<beman::monadics::box Box, typename U>
auto value_or2(Box&& box, U&& fallback) {
    using Traits = beman::monadics::get_box_traits<Box>;
    if (Traits::has_value(box)) {
        return Traits::value(std::forward<Box>(box));
    }
    return std::forward<U>(fallback);
}

class value_or_t {
    template<beman::monadics::box Box, std::derived_from<value_or_t> Op>
    [[nodiscard]] friend constexpr auto operator|(Box&& box, Op&& op)
        -> beman::monadics::get_box_traits<Box>::value_type {
        using Traits = beman::monadics::get_box_traits<Box>;
        using Value = beman::monadics::get_box_traits<Box>;

        if (Traits::has_value(box)) {
            return Traits::value(std::forward<Box>(box));
        }

        return std::forward<Op>(op).identity({});
    }
};

inline constexpr beman::monadics::pipe_adaptor<value_or_t> value_or{};

// error_or — symmetric:
template<beman::monadics::has_error_channel Box, typename U>
auto error_or(Box&& box, U&& fallback) {
    using Traits = beman::monadics::box_traits<std::remove_cvref_t<Box>>;
    if (!Traits::has_value(box)) {
        return Traits::error(std::forward<Box>(box));
    }
    return std::forward<U>(fallback);
}

// flatten — requires rebind, which is already in box_traits:
// Box<Box<T>> -> Box<T>
template<beman::monadics::box Box>
    requires box<typename beman::monadics::get_box_traits<Box>::value_type>
auto flatten(Box&& outer) {
    return
}

int main() {
    namespace bms = beman::monadics;

    const auto result = std::optional{10}
                      | bms::and_then([](auto&& v) { return std::optional{std::forward<decltype(v)>(v) * 2.0}; })
                      | bms::transform([](auto&& v) { return static_cast<int>(v); })
                      | bms::and_then([](auto) { return std::optional<char>{}; })
                      | bms::or_else([]() { return std::optional{EXIT_SUCCESS}; });
    return result | value_or(EXIT_FAILURE);
}
