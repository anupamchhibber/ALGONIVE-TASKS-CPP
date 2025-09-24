#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <sstream>
using namespace std;

struct Task {
    string description;
    string category;
    string deadline;   // format: DD/MM/YYYY
    int priority;      // 1 = High, 2 = Medium, 3 = Low
    bool completed;

    Task(string desc, string cat, string dl, int prio, bool comp = false)
        : description(desc), category(cat), deadline(dl), priority(prio), completed(comp) {}
};

// ---- Utility: Parse date ----
struct Date {
    int day, month, year;
};

Date parseDate(const string &dateStr) {
    Date d{0,0,0};
    stringstream ss(dateStr);
    string part;
    getline(ss, part, '/'); d.day = stoi(part);
    getline(ss, part, '/'); d.month = stoi(part);
    getline(ss, part, '/'); d.year = stoi(part);
    return d;
}

bool compareDates(const string &a, const string &b) {
    Date d1 = parseDate(a);
    Date d2 = parseDate(b);

    if (d1.year != d2.year) return d1.year < d2.year;
    if (d1.month != d2.month) return d1.month < d2.month;
    return d1.day < d2.day;
}

class TaskManager {
    vector<Task> tasks;
    string filename = "tasks.txt";

public:
    TaskManager() {
        loadFromFile();
    }

    ~TaskManager() {
        saveToFile();
    }

    void addTask() {
        string desc, cat, dl;
        int prio;

        cin.ignore();
        cout << "Enter task description: ";
        getline(cin, desc);

        cout << "Enter category (work/personal/urgent/etc): ";
        getline(cin, cat);

        cout << "Enter deadline (DD/MM/YYYY): ";
        getline(cin, dl);

        cout << "Enter priority (1=High, 2=Medium, 3=Low): ";
        cin >> prio;

        tasks.push_back(Task(desc, cat, dl, prio));
        cout << "✅ Task added successfully!\n";
        saveToFile();
    }

    void viewTasks() {
        if (tasks.empty()) {
            cout << "No tasks available.\n";
            return;
        }

        cout << "\n--- Task List ---\n";
        for (size_t i = 0; i < tasks.size(); i++) {
            cout << i + 1 << ". [" << (tasks[i].completed ? "✔" : " ") << "] "
                 << tasks[i].description << " | Category: " << tasks[i].category
                 << " | Deadline: " << tasks[i].deadline
                 << " | Priority: " << tasks[i].priority << "\n";
        }
    }

    void markCompleted() {
        int index;
        cout << "Enter task number to mark as completed: ";
        cin >> index;

        if (index < 1 || index > tasks.size()) {
            cout << "❌ Invalid task number.\n";
            return;
        }

        tasks[index - 1].completed = true;
        cout << "✅ Task marked as completed.\n";
        saveToFile();
    }

    void removeTask() {
        int index;
        cout << "Enter task number to remove: ";
        cin >> index;

        if (index < 1 || index > tasks.size()) {
            cout << "❌ Invalid task number.\n";
            return;
        }

        tasks.erase(tasks.begin() + index - 1);
        cout << "🗑 Task removed successfully.\n";
        saveToFile();
    }

    void sortByPriority() {
        sort(tasks.begin(), tasks.end(), [](Task &a, Task &b) {
            return a.priority < b.priority; // 1=High comes first
        });
        cout << "✅ Tasks sorted by priority.\n";
        saveToFile();
    }

    void sortByDeadline() {
        sort(tasks.begin(), tasks.end(), [](Task &a, Task &b) {
            return compareDates(a.deadline, b.deadline);
        });
        cout << "✅ Tasks sorted by deadline.\n";
        saveToFile();
    }

    // ---- File Handling ----
    void saveToFile() {
        ofstream out(filename);
        for (auto &task : tasks) {
            out << task.description << "|" << task.category << "|"
                << task.deadline << "|" << task.priority << "|"
                << task.completed << "\n";
        }
        out.close();
    }

    void loadFromFile() {
        ifstream in(filename);
        if (!in) return; // no file yet

        tasks.clear();
        string line;

        while (getline(in, line)) {
            stringstream ss(line);
            vector<string> fields;
            string field;

            while (getline(ss, field, '|')) {
                fields.push_back(field);
            }

            if (fields.size() == 5) {
                string desc = fields[0];
                string cat = fields[1];
                string dl = fields[2];
                int prio = stoi(fields[3]);
                bool comp = (fields[4] == "1");
                tasks.push_back(Task(desc, cat, dl, prio, comp));
            }
        }
        in.close();
    }
};

int main() {
    TaskManager manager;
    int choice;

    do {
        cout << "\n===== Task Management System =====\n";
        cout << "1. Add Task\n";
        cout << "2. View Tasks\n";
        cout << "3. Mark Task as Completed\n";
        cout << "4. Remove Task\n";
        cout << "5. Sort Tasks by Priority\n";
        cout << "6. Sort Tasks by Deadline\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: manager.addTask(); break;
            case 2: manager.viewTasks(); break;
            case 3: manager.markCompleted(); break;
            case 4: manager.removeTask(); break;
            case 5: manager.sortByPriority(); break;
            case 6: manager.sortByDeadline(); break;
            case 0: cout << "Exiting... Goodbye!\n"; break;
            default: cout << "❌ Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}