// helpers.h — проверка ошибок для Boost.Test и Catch2
#ifndef HELPERS_H
#define HELPERS_H

#include <sys/wait.h>
#include <unistd.h>
#include <functional>
#include <iostream>

// Запустить вызов в отдельном процессе и проверить,
// что он завершился через error() с кодом 1
inline bool exitsWithError(const std::function<void()>& call) {
    std::cout.flush();
    pid_t pid = fork();
    if (pid == 0) {
        call();
        std::cout.flush();
        _exit(0);
    }
    int status = 0;
    waitpid(pid, &status, 0);
    return WIFEXITED(status) && WEXITSTATUS(status) == 1;
}

#endif
