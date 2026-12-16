#pragma once

struct Task {
    int id;
    int time;
    int needNodes;
    Task(int _id = 0, int _time = 1, int _nodes = 1)
        : id(_id), time(_time), needNodes(_nodes) {
    }
};