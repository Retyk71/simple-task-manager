#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "json.hpp"

using json = nlohmann::json;

struct Task
{
    int id;
    std::string title;
    std::string priority;
    std::string deadline;
    bool completed;
};

void save_tasks(std::vector <Task> tasks)
{
    json j;
    j["tasks"] = json::array();

    for (const auto& task : tasks) {
        json task_json;
        task_json["id"] = task.id;
        task_json["title"] = task.title;
        task_json["priority"] = task.priority;
        task_json["deadline"] = task.deadline;
        task_json["completed"] = task.completed;
        j["tasks"].push_back(task_json);
    }

    std::ofstream file("tasks.json");
    file << j.dump(4);
    file.close();
}

std::vector <Task> load_tasks(std::vector <Task> tasks)
{
    std::ifstream file("tasks.json");
    if (!file.is_open()) return tasks;

    json j;
    file >> j;
    file.close();

    for (const auto& task: j["tasks"]) {
        Task task_json;
        task_json.id = task["id"];
        task_json.title = task["title"];
        task_json.priority = task["priority"];
        task_json.deadline = task["deadline"];
        task_json.completed = task["completed"];
        tasks.push_back(task_json);
    }
    return tasks;
}

int main()
{
    std::cout << "This is a task manager.\n";
    std::vector <Task> tasks;
    tasks = load_tasks(tasks);
    bool running = true;

    while (running) {
        std::cout << "1. Create a task.\n"
            << "2. Mark a task as completed.\n"
            << "3. Delete a task.\n"
            << "4. Show all tasks.\n"
            << "5. Exit the program.\n";

        int choice{};
        std::cout << "Please enter the option: " << std::flush;
        std::cin >> choice;
        std::cin.ignore();
        std::cout << '\n';

        switch (choice) {
            case 1: {
                Task temp;
                temp.id = tasks.size() + 1;

                std::cout << "Please enter the task title: " << std::flush;
                std::getline(std::cin, temp.title);
                std::cout << '\n';

                std::cout << "Please enter the task priority: " << std::flush;
                std::getline(std::cin, temp.priority);
                std::cout << '\n';

                std::cout << "Please enter the task deadline: " << std::flush;
                std::getline(std::cin, temp.deadline);
                std::cout << '\n';

                temp.completed = false;

                tasks.push_back(temp);
                break;
            }

            case 2: {
                for (int i = 0; i < tasks.size(); ++i)
                    std::cout << i+1 << ". " << tasks[i].title << '\n';

                int num{};
                std::cout << "Which task do you want to complete: " << std::flush;
                std::cin >> num;
                std::cin.ignore();
                std::cout << '\n';

                tasks[num-1].completed = true;
                std::cout << "Task " << num << ". has completed.\n";
                break;
            }

            case 3: {
                for (int i = 0; i < tasks.size(); ++i)
                    std::cout << i+1 << ". " << tasks[i].title << '\n';

                int num{};
                std::cout << "Which task do you want to delete:  " << std::flush;
                std::cin >> num;
                std::cin.ignore();
                std::cout << '\n';

                tasks.erase(tasks.begin()+num-1);
                std::cout << "Task " << num << ". has deleted.\n";
                break;
            }
            case 4: {
                for (int i = 0; i < tasks.size(); ++i) {
                    std::cout << i+1 << ". " << tasks[i].title << ' ';
                    if (tasks[i].completed) std::cout << "[COMPLETED]\n";
                    else std::cout << "[INCOMPLETED]\n";
                }
                std::cout << '\n';
                break;
            }
            case 5: {
                std::cout << "Do you really want to quit the task manager? (y/n): " << std::flush;
                std::string answer;
                std::getline(std::cin, answer);
                std::cout << '\n';

                if (answer == "y" || answer == "Y") {
                    save_tasks(tasks);
                    running = false;
                }
                if (answer == "n" || answer == "N")
                    std::cout << "The operation is aborted.\n";
                break;
            }
        }
    }

    return 0;
}