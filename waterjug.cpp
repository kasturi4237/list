#include <bits/stdc++.h>
using namespace std;

// State of jugs
struct State {
    int a, b;   // a = water in jug1, b = water in jug2
};

bool isVisited(vector<State>& visited, State s) {
    for (auto &v : visited)
        if (v.a == s.a && v.b == s.b)
            return true;
    return false;
}

int main() {
    int jug1, jug2, target;
    cout << "Enter capacity of Jug 1: ";
    cin >> jug1;
    cout << "Enter capacity of Jug 2: ";
    cin >> jug2;
    cout << "Enter target amount: ";
    cin >> target;

    queue<State> q;
    vector<State> visited;

    q.push({0, 0});

    while (!q.empty()) {
        State curr = q.front();
        q.pop();

        if (isVisited(visited, curr))
            continue;

        visited.push_back(curr);

        cout << "(" << curr.a << ", " << curr.b << ")\n";

        // Check goal state
        if (curr.a == target || curr.b == target) {
            cout << "Target achieved!\n";
            return 0;
        }

        vector<State> nextStates;

        // Fill Jug 1
        nextStates.push_back({jug1, curr.b});
        // Fill Jug 2
        nextStates.push_back({curr.a, jug2});
        // Empty Jug 1
        nextStates.push_back({0, curr.b});
        // Empty Jug 2
        nextStates.push_back({curr.a, 0});
        // Pour Jug 1 -> Jug 2
        int pour = min(curr.a, jug2 - curr.b);
        nextStates.push_back({curr.a - pour, curr.b + pour});
        // Pour Jug 2 -> Jug 1
        pour = min(curr.b, jug1 - curr.a);
        nextStates.push_back({curr.a + pour, curr.b - pour});

        for (auto &s : nextStates)
            if (!isVisited(visited, s))
                q.push(s);
    }

    cout << "Target not possible.\n";
    return 0;
}
