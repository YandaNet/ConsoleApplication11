#include <vector>
#include <iostream>
#include <stack>
#include <random>
using namespace std;

class Task {
private:
    int id;

public:
    string name;
    string status;
    int priority;

    Task(string name, string status = "New", int priority = 1) {
        this->name = name;
        this->status = status;
        this->priority = priority;
        generate_Id();
    }

    void generate_Id() {
        static random_device rd;
        static mt19937 generator(rd());
        uniform_int_distribution<> diap(1000, 9999); 
        id = diap(generator);
    }

    int get_id() const {
        return id;
    }
};

class TaskM {
private:
    vector<Task> tasks;

    void log(const string& action) {
        cout << "[LOG] " << action << endl;
    }

public:
    void addT(const string& name, string status = "New", int priority = 1)
    {
        tasks.push_back(Task(name, status, priority));
        log("Added task: " + name);
    }

    void removeT(const string& name)
    {
        for (auto it = tasks.begin(); it != tasks.end(); it++)
        {
            if (it->name == name) {
                log("Removed task: " + name);
                tasks.erase(it);
                break;
            }
        }
    }

    void show() {
        for (const auto& t : tasks)
        {
            cout << "ID: " << t.get_id()
                << " | Name: " << t.name
                << " | Status: " << t.status
                << " | Priority: " << t.priority << endl;
        }
    }

    void filterByStatus(const string& status) {
        cout << "[Filter by status: " << status << "]\n";
        for (const auto& t : tasks) {
            if (t.status == status) {
                cout << t.name << endl;
            }
        }
    }

    void filterByPriority(int priority) {
        cout << "[Filter by priority: " << priority << "]\n";
        for (const auto& t : tasks) {
            if (t.priority == priority) {
                cout << t.name << endl;
            }
        }
    }
};

class Command {
public:
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual ~Command() = default;
};

class AddTaskCom : public Command {
private:
    TaskM* manager;
    string task;

public:
    AddTaskCom(TaskM* obj, const string& task)
    {
        manager = obj;
        this->task = task;
    }

    void execute() override {
        manager->addT(task);
    }

    void undo() override {
        manager->removeT(task);
    }
};

class ComManager {
private:
    stack<shared_ptr<Command>> undoS;
    stack<shared_ptr<Command>> redoS;

public:
    void executeCom(shared_ptr<Command> command)
    {
        command->execute();
        undoS.push(command);

        while (!redoS.empty())
            redoS.pop();
    }

    void undo()
    {
        if (undoS.empty()) return;

        auto last = undoS.top();
        undoS.pop();

        last->undo();
        redoS.push(last);
    }

    void redo()
    {
        if (redoS.empty()) return;

        auto last = redoS.top();
        redoS.pop();

        last->execute();
        undoS.push(last);
    }
};

int main()
{
    TaskM space;
    ComManager manager;

    manager.executeCom(make_shared<AddTaskCom>(&space, "task1"));
    manager.executeCom(make_shared<AddTaskCom>(&space, "task2"));
    manager.executeCom(make_shared<AddTaskCom>(&space, "task3"));

    space.show();

    cout << "Undo: ";
    manager.undo();
    space.show();

    cout << "Redo: ";
    manager.redo();
    space.show();

    space.filterByStatus("New");
    space.filterByPriority(1);
}