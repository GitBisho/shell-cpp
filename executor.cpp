#include "tokenizer.h"
#include <sys/wait.h>
#include <filesystem>
#include <iostream>
#include <sys/types.h>
#include <unistd.h>

void start_process(pipeline_list&, std::string_view);

void execute(token_list& tokens) {
    //So the first thing we need to start handling is process creation:
    //We want a command like "cat hello" to work
    //All this is going to require is a PATH that we can search for bins in,
    //and we need some way to initialize the process with the parameters 

    std::filesystem::path PATH = "/bin"; //Temp PATH, must get user to set, or get from env var
    //First we need to search and see if we have a bin that matches the first name
    
    std::string requested_process = PATH.generic_string() + '/' + tokens[0].front().raw_token;
    std::cout << "proc: " << requested_process << '\n';

    for(const auto& entry : std::filesystem::directory_iterator(PATH)) {
        std::string filename = entry.path().string();

        std::cout << "file: " << filename << '\n';

        if(filename == requested_process) {
            start_process(tokens.front(), filename);
            return;
        }
    }
    std::cout << "Could not execute: program " << requested_process << " not found.\n";
}

void start_process(pipeline_list& pipeline, std::string_view path_to_exec) {
    //So we know we have the bin, lets start the process and pass our params
    //It needs to be another process, not just another thread, so we should maybe use syscalls
    pid_t pid = fork();
    std::vector<const char *> params{};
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
            exit(1); //Execv failed - Recommended by Claude
            break;
        default:
            wait(NULL);
            std::cout << "Hi ;3\n";
            break; 
    }
}
