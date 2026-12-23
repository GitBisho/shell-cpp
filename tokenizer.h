#pragma once
#include <assert.h>
#include <optional>
#include <array>
#include <string>
#include <vector>
#include <filesystem>

enum token_type {
    terminal,
    op,
    fd,
    unknown
}; 

enum e_operator_arr : size_t {
    LOG_AND,
    LOG_OR,
    APPEND,
    L_2_REDIR,
    R_FD_REDIR,
    L_FD_REDIR,
    PIPE,
    AMPERSAND,
    SEMICOLON,
    L_REDIR,
    R_REDIR,
    WEIRD,
};

struct target_data {
    std::filesystem::path file{};
    unsigned fd;
};


struct token_metadata {
    token_type type;
    e_operator_arr op_type;
    unsigned fd;
    target_data target; 
};

struct token {
    token_metadata meta;
    std::string raw_token{};

};

using pipeline_list = std::vector<token>;
using token_list = std::vector<pipeline_list>; 

struct token_state {
    unsigned char in_double_quotes : 1 {false}; 
    unsigned char in_single_quotes : 1 {false};
    unsigned char in_slash         : 1 {false};
    unsigned char in_comment       : 1 {false};
    unsigned char in_pipe          : 1 {false};
};

constexpr static std::array<std::string, 12> operator_arr { "&&", "||", ">>", "<<", ">&", 
                                                            "<&", "|", "&", ";", "<", ">", "<<-"};
std::optional<token_list> tokenize_input(std::string_view line);
void print_operators(e_operator_arr idx);
