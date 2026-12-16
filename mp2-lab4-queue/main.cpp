#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Queue.h"
#include "Cluster.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    const int NODE_COUNT = 9;
    const int TICKS = 15;
    const double pNewTask = 0.8;//вероятность
    const int MIN_TIME = 2;
    const int MAX_TIME = 6;

    Cluster cluster(NODE_COUNT);
    Queue<Task> taskQueue(30);
    int nextId = 1;


    for (int tick = 1; tick <= TICKS; tick++) {
        cout << "Такт " << tick << "\n";

        if ((rand() / (double)RAND_MAX) < pNewTask) {
            int time = MIN_TIME + rand() % (MAX_TIME - MIN_TIME + 1);
            int nodes = 1 + rand() % NODE_COUNT;
            Task newTask(nextId++, time, nodes);

            cout << "Новая задача: #" << newTask.id
                << " (t=" << newTask.time << ", n=" << newTask.needNodes << ")\n";

            try { taskQueue.push(newTask); }
            catch (...) { cout << "Очередь полна\n"; }
        }

        cluster.tact();

        if (!taskQueue.IsEmpty()) {
            Task candidate = taskQueue.front();
            if (cluster.hasfreeNodes(candidate.needNodes)) {
                taskQueue.pop();
                cluster.setTask(candidate);
                cout << "Задача #" << candidate.id << " Запущена\n";
            }
            else {
                if (taskQueue.GetSize() > 1) {
                    taskQueue.rotate();
                    cout << "Задача #" << candidate.id << " перенесена в конец очереди\n";
                }
                else {
                    cout << "Задача #" << candidate.id << " ждет (не хватает узлов)\n";
                }
            }
        }

        cout << cluster;
        cout << "Очередь: " << taskQueue.GetSize() << " шт.: ";
        if (!taskQueue.IsEmpty()) {
            for (int i = 0; i < taskQueue.GetSize(); i++) {
                cout << "#" << taskQueue.GetElementAt(i).id;
                if (i < taskQueue.GetSize() - 1) cout << ", ";
            }
        }
        cout << "\n";
        system("pause");
        //system("cls");
    }
    return 0;
}