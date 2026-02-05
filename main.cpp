#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

/*
 Task structure stores information about each task
*/
struct Task {
    string name;
    bool completed;
};

/*
 TaskManager class handles all task operations
*/
class TaskManager {
private:
    vector<Task> tasks;

public:

    // Add a new task
    void addTask(string name) {
        Task newTask;
        newTask.name = name;
        newTask.completed = false;

        tasks.push_back(newTask);
        cout << "Task added successfully!\n";
    }

    // Display all tasks
    void viewTasks() {
        if (tasks.empty()) {
            cout << "No tasks available.\n";
            return;
        }

        for (int i = 0; i < tasks.size(); i++) {
            cout << i + 1 << ". " << tasks[i].name;

            if (tasks[i].completed)
                cout << " [Completed]";

            cout << endl;
        }
    }

    // Mark task as complete
    void completeTask(int index) {
        if (index >= 0 && index < tasks.size()) {
            tasks[index].completed = true;
            cout << "Task marked as completed.\n";
        }
        else {
            cout << "Invalid task number.\n";
        }
    }

    // Remove task
    void removeTask(int index) {
        if (index >= 0 && index < tasks.size()) {
            tasks.erase(tasks.begin() + index);
            cout << "Task removed successfully.\n";
        }
        else {
            cout << "Invalid task number.\n";
        }
    }

    // Save tasks to file
    void saveToFile() {
        ofstream file("tasks.txt");

        for (Task task : tasks) {
            file << task.name << "," << task.completed << endl;
        }

        file.close();
        cout << "Tasks saved to file.\n";
    }

    // Load tasks from file
    void loadFromFile() {
        ifstream file("tasks.txt");

        tasks.clear();

        string name;
        bool completed;

        while (getline(file, name, ',')) {
            file >> completed;
            file.ignore();

            Task task;
            task.name = name;
            task.completed = completed;

            tasks.push_back(task);
        }

        file.close();
        cout << "Tasks loaded from file.\n";
    }
};

/*
 Main program menu
*/
int main() {

    TaskManager manager;
    int choice;

    do {
        cout << "\n===== TASK TRACKER =====\n";
        cout << "1. Add Task\n";
        cout << "2. View Tasks\n";
        cout << "3. Complete Task\n";
        cout << "4. Remove Task\n";
        cout << "5. Save Tasks\n";
        cout << "6. Load Tasks\n";
        cout << "0. Exit\n";
        cout << "Choose option: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string name;
            cout << "Enter task name: ";
            getline(cin, name);
            manager.addTask(name);
        }

        else if (choice == 2) {
            manager.viewTasks();
        }

        else if (choice == 3) {
            int num;
            cout << "Enter task number: ";
            cin >> num;
            manager.completeTask(num - 1);
        }

        else if (choice == 4) {
            int num;
            cout << "Enter task number: ";
            cin >> num;
            manager.removeTask(num - 1);
        }

        else if (choice == 5) {
            manager.saveToFile();
        }

        else if (choice == 6) {
            manager.loadFromFile();
        }

    } while (choice != 0);

    cout << "Goodbye!\n";
    return 0;
}
