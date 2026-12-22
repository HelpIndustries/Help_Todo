#pragma once

#include "utils.hpp"

#include <string>
#include <utility>
#include <vector>

struct State {
    bool done = false;
    bool in_progress = false;
};

class Todo {
  private:
    std::vector<std::pair<State, std::pair<int, std::string>>> list;
    std::string filename;

  public:
    Todo(std::vector<std::pair<State, std::pair<int, std::string>>> list, std::string filename) : list(list), filename(filename) {}

    template <typename Predicate>
    int print_list_if(Predicate pred) {
        if (load(filename) != 0) {
            print_error("Failed to load list.");
            return 1;
        }

        int id = 0;
        for (const auto &[status, msg] : list) {

            if (pred(status, msg.second)) {
                std::string state;
                if (status.done)
                    state = "\033[1;32m✓\033[0m";
                else if (status.in_progress)
                    state = "\033[1;33m~\033[0m";
                else
                    state = " ";

                std::cout << "#\033[1;36m" << id << "\033[1;0m [" << state << "] " << msg.second << '\n';
            }
            ++id;
        }
        return 0;
    }

    int print_list();
    int print_done();
    int print_not_done();
    int print_in_progress();

    int mark_done(int idx);
    int mark_in_progress(int idx);
    int undo(int idx);

    int add(const std::string &msg);
    int remove(int idx);

    int save(const std::string &filename);
    int load(const std::string &filename);

    template <typename Predicate>
    bool exists_if(Predicate pred) {
        for (const auto &[_, msg] : list) {
            if (pred(msg.second))
                return true;
        }
        return false;
    }

    bool exists(const std::string &msg);
};