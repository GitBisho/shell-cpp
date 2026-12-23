#include "tokenizer.h"
#include <optional>
#include <type_traits>

template <typename T>
concept target_type = requires {
    std::is_integral_v<T> || std::is_same_v<T, std::string>;
};


template <typename op_target> requires target_type<op_target> 
struct Expr {
    token_type kind;
    std::optional<unsigned> source_fd{std::nullopt};
    op_target target{}; 
    Expr next{};
};

void parse(token_list tokens) {
    //Todo parse the junk
}
