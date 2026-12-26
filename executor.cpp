#include "tokenizer.h"
#include <sys/wait.h>
#include <filesystem>
#include <iostream>
#include <sys/types.h>
#include <unistd.h>

void start_process(pipeline_list&, std::string_view);

std::string search_directories(std::filesystem::path path, std::string_view requested_process_name) {
    auto formatted = path.generic_string() + '/' + requested_process_name.data();

    for(const auto& entry : std::filesystem::directory_iterator(path)) {
        std::string filename = entry.path().string();

        if(filename == requested_process_name) {
            return filename;
        }
    }
    return std::string{}; 
}

void execute(token_list& tokens) {

    std::filesystem::path PATH = "/bin"; 
    
    int fds[2]{}; 
    for(size_t i{0}; i < tokens.size(); i++) {
        std::string requested_process = tokens[i].front().raw_token;

        std::string found = search_directories(PATH.generic_string(), requested_process); 
        if(found.empty()) {
            std::cout << "Could not execute: program " << requested_process << " not found.\n";
            return;
        }
        start_process(tokens.front(), found);
        if(tokens.size() < 2) { return; } 
        //ToDo: Figure out how to start a new process and get it to instantly read from the pipe 
        if(pipe(fds) < 0) { std::cout << "Could not create pipe\n"; return; }
    }
}

void start_process(pipeline_list& pipeline, std::string_view path_to_exec) {
    pid_t pid = fork();
    std::vector<const char *> params{};
    static int process_count_returned{0};
    switch(pid) {
        case -1: 
            std::cout << "Could not fork new process\n";
            exit(1);
            break;
        case 0:
            for(const auto& token : pipeline) {
                params.push_back(token.raw_token.c_str());
            }
            params.push_back(nullptr); // Recommended by Claude
            execv(path_to_exec.data(), const_cast<char* const *>(params.data()));
            exit(1); //Execv failure - Recommended by Claude
            break;
        default:
            wait(NULL);
            std::cout << "Hi (" << ++process_count_returned << ") ;3\n";
            break; 
    }
}
