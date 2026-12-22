#include "todo.hpp"

#include <algorithm>
#include <fstream>

int Todo::print_list() {
    return print_list_if([]([[maybe_unused]] State state, [[maybe_unused]] const std::string &msg) noexcept -> bool { return true; });
}

int Todo::print_done() {
    return print_list_if([](State state, [[maybe_unused]] const std::string &msg) noexcept -> bool { return state.done; });
}

int Todo::print_not_done() {
    return print_list_if([](State state, [[maybe_unused]] const std::string &msg) noexcept -> bool { return !state.done && !state.in_progress; });
}

int Todo::print_in_progress() {
    return print_list_if([](State state, [[maybe_unused]] const std::string &msg) noexcept -> bool { return state.in_progress; });
}

int Todo::mark_done(int idx) {
    auto it = std::ranges::find_if(list, [idx](const auto &item) {
        return item.second.first == idx;
    });
    if (it == list.end())
        return -1;

    it->first.done = true;
    it->first.in_progress = false;
    return 0;
}

int Todo::mark_in_progress(int idx) {
    auto it = std::ranges::find_if(list, [idx](const auto &item) {
        return item.second.first == idx;
    });
    if (it == list.end())
        return -1;

    it->first.done = false;
    it->first.in_progress = true;
    return 0;
}

int Todo::undo(int idx) {
    auto it = std::ranges::find_if(list, [idx](const auto &item) {
        return item.second.first == idx;
    });
    if (it == list.end())
        return -1;

    it->first.done = false;
    it->first.in_progress = false;
    return 0;
}

int Todo::add(const std::string &msg) {
    if (exists(msg)) {
        print_error("'" + msg + "' Already exists.");
        return 1;
    }

    int id = static_cast<int>(list.size());
    list.emplace_back(State{}, std::pair<int, std::string>{id, msg});
    return 0;
}

int Todo::remove(int idx) {
    if (idx >= static_cast<int>(list.size())) {
        print_error("Out of bounds.");
        return 1;
    }

    auto erased = std::erase_if(list, [idx](const auto &item) {
        return item.second.first == idx;
    });

    if (erased == 0) {
        print_error("Failed to delete Task.");
        return 1;
    }

    return 0;
}

int Todo::save(const std::string &filename) {
    std::fstream file(filename, std::ios::out);
    if (!file) {
        print_error("Could not open file for saving");
        return 1;
    }

    for (const auto &[status, msg] : list) {
        char mark = ' ';
        if (status.done)
            mark = 'x';
        else if (status.in_progress)
            mark = '~';

        file << '[' << mark << "] " << msg.second << '\n';
    }

    return file.good() ? 0 : 1;
}

int Todo::load(const std::string &filename) {
    std::fstream file(filename, std::ios::in);
    if (!file) {
        print_error("Could not open file for loading");
        return 1;
    }

    list.clear();
    std::string line;
    int id = 0;

    while (std::getline(file, line)) {
        if (line.size() < 4 || line[0] != '[' || line[2] != ']' || line[3] != ' ')
            continue;

        State st{};
        if (line[1] == 'x')
            st.done = true;
        else if (line[1] == '~')
            st.in_progress = true;
        else if (line[1] != ' ')
            continue;

        std::string msg = line.substr(4);
        list.emplace_back(st, std::pair<int, std::string>{id++, std::move(msg)});
    }

    return 0;
}

bool Todo::exists(const std::string &msg) {
    return exists_if([msg](const std::string n_msg) { return msg == n_msg; });
}
