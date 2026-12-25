# Help_Todo

A fast, lightweight C++20 CLI TODO list manager. Part of the [Help_Industries](https://github.com/HelpIndustries)

## Usage

```bash
htodo add "git init"
htodo list
htodo list_done
htodo list_not_done
htodo del 5
htodo done 3
htodo in_progress 4
htodo undo 6

htodo --help
htodo --version
htodo --dumpversion
htodo --license
```

Saved tasks are stored in `C:/Help_Industries/Help_Snip/data/data.txt` for windows and `~/.local/share/Help_Industries/Help_Todo/data/data.txt` on Linux.

## Commands

- `htodo add <index>`                   Add a task to the list 
- `htodo del <index>`                   Delete a task
- `htodo done <index>`                  Mark done a task
- `htodo in_progress <index>`           Mark in progress a task
- `htodo undo <index>`                  Undo a task
- `htodo list`                          List all saved tasks 
- `htodo list_done <keyword>`           List all saved done tasks 
- `htodo list_not_done <keyword>`       List all saved not done tasks 
- `htodo list_in_progress <keyword>`    List all saved in progress tasks 
- `htodo clear`                         Clears all tasks

## Build

### Requirements
- C++20 compiler

### HelpMake
```bash
hm -b
```

### Manual
```bash
g++ -std=c++20 -Iinclude src/*.cpp -o htodo.exe
```

## License
MIT License. See `LICENSE` for details.