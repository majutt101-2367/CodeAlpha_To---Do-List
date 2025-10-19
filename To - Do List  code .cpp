#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

class Task {
public:
    string description;
    string category;
    bool completed;

    Task(string desc, string cat = "General") {
        description = desc;
        category = cat;
        completed = false;
    }

    void markCompleted() {
        completed = true;
    }
};

class ToDoList {
    vector<Task> tasks;

public:
    void addTask(string desc, string cat) {
        tasks.push_back(Task(desc, cat));
    }

    void markTaskCompleted(int index) {
        if (index >= 0 && index < tasks.size()) {
            tasks[index].markCompleted();
            cout << "✅ Task marked as completed!\n";
        } else {
            cout << "❌ Invalid task index.\n";
        }
    }

    void viewTasks(bool showCompleted) {
        cout << "\n------ TASKS ------\n";
        for (int i = 0; i < tasks.size(); i++) {
            if (tasks[i].completed == showCompleted) {
                cout << i << ". " << tasks[i].description
                     << " | Category: " << tasks[i].category
                     << (tasks[i].completed ? " [Done]" : " [Pending]") << endl;
            }
        }
    }

    void saveToFile(string filename) {
        ofstream file(filename);
        for (auto &t : tasks) {
            file << t.description << "|" << t.category << "|" << t.completed << endl;
        }
        file.close();
    }

    void loadFromFile(string filename) {
        tasks.clear();
        ifstream file(filename);
        string desc, cat;
        bool status;
        while (getline(file, desc, '|')) {
            getline(file, cat, '|');
            file >> status;
            file.ignore();
            Task t(desc, cat);
            if (status) t.markCompleted();
            tasks.push_back(t);
        }
        file.close();
    }
};

int main() {
    ToDoList todo;
    todo.loadFromFile("tasks_with_cat.txt");

    int choice;
    do {
        cout << "\n--- TO-DO LIST MENU ---\n";
        cout << "1. Add Task\n2. Mark Task Completed\n3. View Pending Tasks\n4. View Completed Tasks\n5. Save & Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string desc, cat;
            cout << "Enter task: ";
            getline(cin, desc);
            cout << "Enter category: ";
            getline(cin, cat);
            todo.addTask(desc, cat);
        }
        else if (choice == 2) {
            int index;
            cout << "Enter task index: ";
            cin >> index;
            todo.markTaskCompleted(index);
        }
        else if (choice == 3) {
            todo.viewTasks(false);
        }
        else if (choice == 4) {
            todo.viewTasks(true);
        }

    } while (choice != 5);

    todo.saveToFile("tasks_with_cat.txt");
    cout << "📂 Tasks saved. Goodbye!\n";

    return 0;
}

