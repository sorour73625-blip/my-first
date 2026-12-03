#include <iostream>
#include <vector>
#include <array>
#include <queue>
#include <set>
using namespace std;

bool canmove;
bool isValidState(array<int, 9>& state);
int Search_Andis(array<int, 9>& state);
array<int, 9> MoveUp(array<int, 9>& state);
array<int, 9> MoveDown(array<int, 9>& state);
array<int, 9> MoveRight(array<int, 9>& state);
array<int, 9> MoveLeft(array<int, 9>& state);
bool checkState(array<int, 9>& state);
bool isRepeat(array<int, 9>& state, set<array<int, 9>>& visited);
bool isSolvable(array<int, 9>& state);

class Node {
public:
    array<int, 9> state;
    char operat;
    Node* parent;
    vector<Node*> children;

    Node(array<int, 9>& s, char o = 'N', Node* p = NULL) {
        state = s;
        operat = o;
        parent = p;
    }
};

class Graph {
public:
    Node* root;

    Graph(array<int, 9>& first_state) {
        root = new Node(first_state);

    }
    ~Graph() {
        DeleteGraph(root);
    }
    Node* AddChild(Node* parent, char op, set<array<int, 9>>& visited) {
        canmove = false;
        array<int, 9> new_state = parent->state;
        if (op == 'U') {
            new_state = MoveUp(new_state);
        }
        else if (op == 'D') {
            new_state = MoveDown(new_state);
        }
        else if (op == 'R') {
            new_state = MoveRight(new_state);
        }
        else if (op == 'L') {
            new_state = MoveLeft(new_state);
        }
        else
            return NULL;
        if (canmove == false)
            return NULL;
        if (!isRepeat(new_state, visited)) {
            Node* new_child = new Node(new_state, op, parent);
            visited.insert(new_state);
            return new_child;
        }
        return NULL;
    }








    void DeleteGraph(Node* node) {
        if (node == NULL)
            return;
        for (int i = 0; i < node->children.size(); i++) {
            DeleteGraph(node->children[i]);
        }

        delete node;
    }
};

void Print(Node* goalNode);

int main()
{
    char character[4] = { 'U' , 'D' , 'R' , 'L' };
    queue<Node*> frontier;
    set<array<int, 9>> visited;
    Node* goalNode = NULL;
    array<int, 9> first_state;
    cout << "Enter the numbers:" << endl;
    for (int i = 0; i < 9; i++) {
        cin >> first_state[i];
    }
    if (!isValidState(first_state)) {
        cout << "Invalid State!" << endl;
        return 0;
    }//niaz be do while
    if (!isSolvable(first_state)) {
        cout << "not solvable!" << endl;
        return 0;
    }

    Graph g(first_state);
    frontier.push(g.root);
    visited.insert(g.root->state);

    //bakhsh barresi
    while (!frontier.empty()) {
        Node* current = frontier.front();
        frontier.pop();
        if (checkState(current->state)) { //goal_test
            goalNode = current;
            break;
        }

        //bakhsh ijad farzand
        for (int i = 0; i < 4; i++) {
            Node* new_child = g.AddChild(current, character[i], visited);
            if (new_child != NULL) {
                current->children.push_back(new_child);
                frontier.push(new_child);
            }
        }
    }
    if (goalNode != NULL) {
        Print(goalNode);
    }
    else {
        cout << "Goal not found!" << endl;
    }
}

//=================================================================================================================================================
int Search_Andis(array<int, 9>& state) {
    for (int i = 0; i < 9; i++) {
        if (state[i] == 0)
            return i;
    }
    return -1;
}
////////////////////////////////////////////////////////////
array<int, 9> MoveUp(array<int, 9>& state) {
    int andis = Search_Andis(state);
    if (andis > 2) {
        array<int, 9> new_state = state;
        swap(new_state[andis], new_state[andis - 3]);
        canmove = true;
        return new_state;
    }
    return state;
    //canmove = false;
}
array<int, 9> MoveDown(array<int, 9>& state) {
    int andis = Search_Andis(state);
    if (andis < 6) {
        array<int, 9> new_state = state;
        swap(new_state[andis], new_state[andis + 3]);
        canmove = true;
        return new_state;
    }
    return state;
    /*canmove = false;
    return notchange;*/
}
array<int, 9> MoveRight(array<int, 9>& state) {
    int andis = Search_Andis(state);
    if (andis != 2 && andis != 5 && andis != 8) {
        array<int, 9> new_state = state;
        swap(new_state[andis], new_state[andis + 1]);
        canmove = true;
        return new_state;
    }
    return state;
    //canmove = false;
}
array<int, 9> MoveLeft(array<int, 9>& state) {
    int andis = Search_Andis(state);
    if (andis != 0 && andis != 3 && andis != 6) {
        array<int, 9> new_state = state;
        swap(new_state[andis], new_state[andis - 1]);
        canmove = true;
        return new_state;
    }
    return state;
    //canmove = false;
}
////////////////////////////////////////////////////////////
bool checkState(array<int, 9>& state) {
    if (state[8] != 0) {
        return false;
    }
    for (int i = 0; i < 8; i++) {
        if (state[i] != i + 1)
            return false;
    }
    return true;
}
bool isRepeat(array<int, 9>& state, set<array<int, 9>>& visited) {
    return visited.count(state);
}
bool isSolvable(array<int, 9>& state) {
    int inversion = 0;
    for (int i = 0; i < 9; i++) {
        for (int j = i + 1; j < 9; j++) {
            if (state[i] != 0 && state[j] != 0) {
                if (state[i] > state[j]) {
                    inversion++;
                }
            }
        }
    }
    if (inversion % 2 == 0)
        return true;
    return false;
}
void Print(Node* goalNode) {
    vector<Node*> path;
    Node* current = goalNode;
    while (current != NULL) {
        path.push_back(current);
        current = current->parent;
    }
    for (int i = path.size() - 1; i >= 0; i--) {
        cout << "Move: " << path[i]->operat << endl;
        for (int j = 0; j < 9; j++) {
            cout << path[i]->state[j] << " ";
            if (j % 3 == 2)
                cout << endl;
        }
        cout << "----------------" << endl;
    }
}
bool isValidState(array<int, 9>& state) {
    bool seen[9] = { false };
    for (int i = 0; i < 9; i++) {
        if (state[i] < 0 || state[i] > 8)
            return false;
        if (seen[state[i]] == true)
            return false;
        seen[state[i]] = true;
    }
    return true;
}