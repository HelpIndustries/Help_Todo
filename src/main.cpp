#include "todo.hpp"
#include "utils.hpp"

#include <algorithm>
#include <array>
#include <filesystem>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

struct Options {
    bool help = false;
    bool license = false;
    bool version = false;
    bool dumpversion = false;
};

struct Flag {
    std::string_view short_name;
    std::string_view long_name;
    bool Options::*field;
};

constexpr std::array flags = {
    Flag{"-h", "--help", &Options::help},
    Flag{"-l", "--license", &Options::license},
    Flag{"-v", "--version", &Options::version},
    Flag{"-dp", "--dumpversion", &Options::dumpversion},
};

int help() {
    constexpr std::string_view text = R"(Help_Todo - TODO List manager
Usage: htodo <command> [arguments]

Commands:
  add, new <task>     Create and save a task
  del <index>         Delete a task
  done <index>        Mark a task done
  progress <index>    Mark a task in progress
  undo <index>        Reset a task to not done
  list [filter]       List all saved tasks (or filter by keyword)
  list_done           List all done saved tasks
  list_in_progress    List all in progress saved tasks
  list_not_done       List all not done saved tasks

Options:
  -h, --help          Show this help message
  -l, --license       Show license information
  -v, --version       Show version information
      --dumpversion   Show the version number)";
    std::cout << text << '\n';
    return 0;
}

int license() {
    constexpr std::string_view text = R"(MIT License

Copyright (c) 2026 Xavi99

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.)";
    std::cout << text << '\n';
    return 0;
}

int version() {
    constexpr std::string_view text = R"(Help_Todo
Version: 1.0.0
Author: Help_Industries
Website: https://github.com/HelpIndustries/Help_Todo
This program is licensed under the MIT License. See "--license" for details.)";
    std::cout << text << '\n';
    return 0;
}

std::filesystem::path get_data_dir() {
#ifdef _WIN32
    return "C:/Help_Industries/Help_Todo/data";
#else
    if (const char *home = std::getenv("HOME"); home && *home) {
        return std::filesystem::path(home) / ".local" / "share" / "Help_Industries" / "Help_Todo" / "data";
    }
    return std::filesystem::current_path() "Help_Industries" / "Help_Todo" / "data";
#endif
}

int main(int argc, char *argv[]) {
    std::filesystem::path filename = get_data_dir() / "data.txt";
    Todo todo({}, filename.string());
    std::filesystem::create_directories(filename.parent_path());

    if (argc > 1 && (std::string_view(argv[1]) == "add" || std::string_view(argv[1]) == "new")) {
        if (argc < 3) {
            print_error("Missing task text. Usage: htodo add <task>");
            return 1;
        }

        std::string task = argv[2];
        for (int i = 3; i < argc; ++i) {
            task += ' ';
            task += argv[i];
        }

        if (std::filesystem::exists(filename) && todo.load(filename.string()) != 0)
            return 1;

        if (todo.add(task) != 0)
            return 1;

        if (todo.save(filename.string()) != 0)
            return 1;

        print_success("Added task \033[1;36m'" + task + "'\033[0m");
        return 0;
    }

    if (argc > 1 && std::string_view(argv[1]) == "list") {
        if (argc >= 3) {
            const std::string filter = argv[2];
            std::cout << "\033[1;36mTasks matching '\033[1;33m" << filter << "\033[1;36m':\033[0m\n";
            return todo.print_list_if([&filter]([[maybe_unused]] State state, const std::string &msg) {
                return msg.find(filter) != std::string::npos;
            });
        }
        std::cout << "\033[1;36mAll tasks:\033[0m\n";
        return todo.print_list();
    }

    if (argc > 1 && std::string_view(argv[1]) == "clear") {
        if (todo.save(filename.string()) != 0)
            return 1;

        print_success("\033[1;33mCleared all tasks.\033[0m");
        return 0;
    }

    if (argc > 1 && std::string_view(argv[1]) == "del") {
        if (argc < 3) {
            print_error("Missing task index. Usage: htodo del <index>");
            return 1;
        }

        if (todo.load(filename.string()) != 0)
            return 1;

        int idx = 0;
        try {
            idx = std::stoi(argv[2]);
        } catch (...) {
            print_error("'" + std::string(argv[2]) + "' is not a valid integer.");
            return 1;
        }

        if (todo.remove(idx) != 0)
            return 1;

        if (todo.save(filename.string()) != 0)
            return 1;

        print_success("\033[1;31mDeleted\033[0m task \033[1;36m#" + std::to_string(idx) + "\033[0m");
        return 0;
    }

    if (argc > 1 && std::string_view(argv[1]) == "done") {
        if (argc < 3) {
            print_error("Missing task index. Usage: htodo done <index>");
            return 1;
        }

        if (todo.load(filename.string()) != 0)
            return 1;

        int idx = 0;
        try {
            idx = std::stoi(argv[2]);
        } catch (...) {
            print_error("'" + std::string(argv[2]) + "' is not a valid integer.");
            return 1;
        }

        if (todo.mark_done(idx) != 0) {
            print_error("Task #" + std::to_string(idx) + " not found.");
            return 1;
        }

        if (todo.save(filename.string()) != 0)
            return 1;

        print_success("Marked task \033[1;36m#" + std::to_string(idx) + "\033[0m as \033[1;32mdone ✓\033[0m");
        return 0;
    }

    if (argc > 1 && std::string_view(argv[1]) == "progress") {
        if (argc < 3) {
            print_error("Missing task index. Usage: htodo progress <index>");
            return 1;
        }

        if (todo.load(filename.string()) != 0)
            return 1;

        int idx = 0;
        try {
            idx = std::stoi(argv[2]);
        } catch (...) {
            print_error("'" + std::string(argv[2]) + "' is not a valid integer.");
            return 1;
        }

        if (todo.mark_in_progress(idx) != 0) {
            print_error("Task #" + std::to_string(idx) + " not found.");
            return 1;
        }

        if (todo.save(filename.string()) != 0)
            return 1;

        print_success("Marked task \033[1;36m#" + std::to_string(idx) + "\033[0m as \033[1;33min progress ~\033[0m");
        return 0;
    }

    if (argc > 1 && std::string_view(argv[1]) == "undo") {
        if (argc < 3) {
            print_error("Missing task index. Usage: htodo undo <index>");
            return 1;
        }

        if (todo.load(filename.string()) != 0)
            return 1;

        int idx = 0;
        try {
            idx = std::stoi(argv[2]);
        } catch (...) {
            print_error("'" + std::string(argv[2]) + "' is not a valid integer.");
            return 1;
        }

        if (todo.undo(idx) != 0) {
            print_error("Task #" + std::to_string(idx) + " not found.");
            return 1;
        }

        if (todo.save(filename.string()) != 0)
            return 1;

        print_success("Reset task \033[1;36m#" + std::to_string(idx) + "\033[0m to \033[1;37mnot done\033[0m");
        return 0;
    }

    if (argc > 1 && std::string_view(argv[1]) == "list_done") {
        if (argc >= 3) {
            const std::string filter = argv[2];
            std::cout << "\033[1;32mDone tasks\033[0m matching '\033[1;33m" << filter << "\033[0m':\n";
            return todo.print_list_if([&filter](State state, const std::string &msg) {
                return state.done && msg.find(filter) != std::string::npos;
            });
        }
        std::cout << "\033[1;32mDone tasks:\033[0m\n";
        return todo.print_done();
    }

    if (argc > 1 && std::string_view(argv[1]) == "list_in_progress") {
        if (argc >= 3) {
            const std::string filter = argv[2];
            std::cout << "\033[1;33mIn-progress tasks\033[0m matching '\033[1;33m" << filter << "\033[0m':\n";
            return todo.print_list_if([&filter](State state, const std::string &msg) {
                return state.in_progress && msg.find(filter) != std::string::npos;
            });
        }
        std::cout << "\033[1;33mIn-progress tasks:\033[0m\n";
        return todo.print_in_progress();
    }

    if (argc > 1 && std::string_view(argv[1]) == "list_not_done") {
        if (argc >= 3) {
            const std::string filter = argv[2];
            std::cout << "\033[1;37mNot-done tasks\033[0m matching '\033[1;33m" << filter << "\033[0m':\n";
            return todo.print_list_if([&filter](State state, const std::string &msg) {
                return !state.done && !state.in_progress && msg.find(filter) != std::string::npos;
            });
        }
        std::cout << "\033[1;37mNot-done tasks:\033[0m\n";
        return todo.print_not_done();
    }

    Options opts;

    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        const auto it = std::find_if(flags.begin(), flags.end(), [&](const Flag &flag) {
            return arg == flag.short_name || arg == flag.long_name;
        });
        if (it == flags.end()) {
            print_error("Unknown flag '" + std::string(arg) + "'. Use '--help' for available options.");
            return 1;
        }
        opts.*(it->field) = true;
    }

    if (argc < 2 || opts.help)
        return help();
    if (opts.license)
        return license();
    if (opts.version)
        return version();
    if (opts.dumpversion) {
        std::cout << "1.0.0\n";
        return 0;
    }

    return 0;
}