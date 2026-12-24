#include <string>
#include <type_traits>

template <typename T>
concept target_type = requires {
    std::is_integral_v<T> || std::is_same_v<T, std::string>;
};


//Basically not used for now
//template <typename op_target> requires target_type<op_target> 
//struct Expr {
//    token_type kind;
//    std::optional<unsigned> source_fd{std::nullopt};
//    op_target target{}; 
//    Expr<op_target> next{0};
//};

void parse() {
    
    //So our language really isn't complex enough to require something
    //more complex than this...
    //Also, this step initially is really entirely useless;
    //Its only purpose is to serve its place in the chain
    //for when we might actually require such complexity

    //Let's just execute what we have:

    return;
}
