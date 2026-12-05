#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

struct Task {
    int id;
    string title;
    bool completed;
};

const string FILE_NAME = "tasks.txt";

vector<Task> tasks;
int nextId = 1;

void saveTasks() {
    ofstream file(FILE_NAME);
    for (const Task& task : tasks) {
        file << task.id << "|" << task.completed << "|" << task.title << "\n";
    }
}

void loadTasks() {
    ifstream file(FILE_NAME);
    if (!file.is_open()) {
        return; // First run: the file will be created when tasks are saved.
    }

    string line;
    while (getline(file, line)) {
        size_t first = line.find('|');
        size_t second = line.find('|', first == string::npos ? first : first + 1);

        if (first == string::npos || second == string::npos) {
            continue;
        }

        try {
            int id = stoi(line.substr(0, first));
            bool completed = (line.substr(first + 1, second - first - 1) == "1");
            string title = line.substr(second + 1);

            tasks.push_back({id, title, completed});
            if (id >= nextId) {
                nextId = id + 1;
            }
        } catch (...) {
            // Skip a damaged or incorrectly formatted line.
        }
    }
}

void showTasks() {
    if (tasks.empty()) {
        cout << "\nNo tasks yet. Add your first task!\n";
        return;
    }

    cout << "\n========== YOUR TASKS ==========\n";
    for (const Task& task : tasks) {
        cout << "ID: " << task.id
             << " | " << (task.completed ? "[Completed] " : "[Pending] ")
             << task.title << "\n";
    }
    cout << "================================\n";
}

void addTask() {
    string title;
    cout << "\nEnter task description: ";
    getline(cin, title);

    if (title.empty()) {
        cout << "Task cannot be empty.\n";
        return;
    }

    tasks.push_back({nextId++, title, false});
    saveTasks();
    cout << "Task added successfully!\n";
}

void completeTask() {
    showTasks();
    if (tasks.empty()) return;

    int id;
    cout << "\nEnter the ID of the task to mark as completed: ";
    if (!(cin >> id)) {
        cout << "Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (Task& task : tasks) {
        if (task.id == id) {
            if (task.completed) {
                cout << "This task is already completed.\n";
            } else {
                task.completed = true;
                saveTasks();
                cout << "Task marked as completed!\n";
            }
            return;
        }
    }
    cout << "Task ID not found.\n";
}

void deleteTask() {
    showTasks();
    if (tasks.empty()) return;

    int id;
    cout << "\nEnter the ID of the task to delete: ";
    if (!(cin >> id)) {
        cout << "Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (auto it = tasks.begin(); it != tasks.end(); ++it) {
        if (it->id == id) {
            tasks.erase(it);
            saveTasks();
            cout << "Task deleted successfully!\n";
            return;
        }
    }
    cout << "Task ID not found.\n";
}

void showMenu() {
    cout << "\n========== TO-DO LIST MANAGER ==========\n";
    cout << "1. Add a task\n";
    cout << "2. View all tasks\n";
    cout << "3. Mark a task as completed\n";
    cout << "4. Delete a task\n";
    cout << "5. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    loadTasks();

    cout << "Welcome to the To-Do List Manager!\n";

    int choice;
    do {
        showMenu();

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number from 1 to 5.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                addTask();
                break;
            case 2:
                showTasks();
                break;
            case 3:
                completeTask();
                break;
            case 4:
                deleteTask();
                break;
            case 5:
                saveTasks();
                cout << "Your tasks are saved. Goodbye!\n";
                break;
            default:
                cout << "Invalid option. Choose a number from 1 to 5.\n";
        }
    } while (choice != 5);

    return 0;
}
