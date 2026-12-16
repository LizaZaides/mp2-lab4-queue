#pragma once
#include <iostream>
#include "Task.h"
#include <vector>

struct Node {
    bool busy;
    Task currentTask;
    int timeLeft;
    Node() : busy(false), timeLeft(0) {}
};

class Cluster {
private:
    std::vector<Node> nodes;
    int nodeCount;

public:
    Cluster(int _nodeCount = 9) : nodeCount(_nodeCount) {
        nodes.resize(nodeCount);
    }

    bool hasfreeNodes(int a) const {
        int f = 0;
        for (int i = 0; i < nodeCount; i++) {
            if (!nodes[i].busy) f++;
        }
        return f >= a;
    }

    void setTask(const Task& t) {
        int f = 0;
        for (int i = 0; i < nodeCount; i++) {
            if (!nodes[i].busy && f < t.needNodes) {
                nodes[i].busy = true;
                nodes[i].currentTask = t;
                nodes[i].timeLeft = t.time;
                f++;
            }
        }
    }

    void tact() {
        for (int i = 0; i < nodeCount; i++) {
            if (nodes[i].busy) {
                nodes[i].timeLeft--;
                if (nodes[i].timeLeft <= 0) {
                    nodes[i].busy = false;
                }
            }
        }
    }

    friend std::ostream& operator<<(std::ostream& os, const Cluster& cl) {
        int busy = 0;
        for (int i = 0; i < cl.nodeCount; i++) {
            if (cl.nodes[i].busy) {
                busy++;
                os << "Узел " << i << ": задача #"
                    << cl.nodes[i].currentTask.id
                    << " (ост. " << cl.nodes[i].timeLeft << ")\n";
            }
            else {
                os << "Узел " << i << ": свободен\n";
            }
        }
        os << "Итого: " << busy << "/" << cl.nodeCount << " занято\n";
        return os;
    }
};