#include <iostream>
#include <string>
#include <sstream>
using namespace std;

struct Neig {
    string name;
    int weig;
    void print() {
        cout << "(" << name << " " << weig << ")";
    }
};

class NeighboursArray {
	Neig* data;
	int size, capacity;
public:
	NeighboursArray() {
		data = new Neig[4];
		size = 0;
		capacity = 4;
	}
    
    NeighboursArray(const NeighboursArray& other) : size(other.size), capacity(other.capacity) {
        data = new Neig[capacity];
        for (int i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }

    NeighboursArray& operator=(const NeighboursArray& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            capacity = other.capacity;
            data = new Neig[capacity];
            for (int i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    ~NeighboursArray() {
        delete[] data;
    }

    void resize() {
        int new_capacity = capacity * 3 / 2;
        Neig* new_data = new Neig[new_capacity];
        for (size_t i = 0; i < size; ++i) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        capacity = new_capacity;
    }

    void pushback(Neig added) {
        if (size == capacity) {
            resize();
        }
        data[size++] = added;
    }

    int get_size() {
        return size;
    }

    Neig get_elem(int i) {
        return data[i];
    }

    void print() {
        cout << "[";
        for (int i = 0; i < size; i++) {
            
            data[i].print();
        }
        cout << "]";
    }
};

struct AdjNode {
    string name;
    NeighboursArray array;
    void print() {
        cout << name << ": ";
        array.print();
    }
};

class AdjList {
    AdjNode* data;
    int size, capacity;
public:
    AdjList() {
        data = new AdjNode[4];
        size = 0;
        capacity = 4;
    }
    ~AdjList() {
        delete[] data;
    }
    void resize() {
        int new_capacity = capacity * 3 / 2;
        AdjNode* new_data = new AdjNode[new_capacity];
        for (size_t i = 0; i < size; ++i) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        capacity = new_capacity;
    }

    void pushback(AdjNode added) {
        if (size == capacity) {
            resize();
        }
        data[size++] = added;
    }

    int get_size() {
        return size;
    }

    AdjNode get_elem(int i) {
        return data[i];
    }

    int find_index(string name) {
        for (int i = 0; i < size; i++) {
            if (data[i].name == name) {
                return i;
            }
        }
        return -1;
    }

    void print() {
        for (int i = 0; i < size; i++) {
            data[i].print();
            cout << endl;
        }
    }
};

const int MAXN = 50;

class Names {
    string *data;
    int size, capacity;
public:
    Names() {
        data = new string[4];
        size = 0;
        capacity = 4;
    }

    Names& operator=(const Names& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            capacity = other.capacity;
            data = new string[capacity];
            for (int i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }
    void resize() {
        int new_capacity = capacity * 3 / 2;
        string* new_data = new string[new_capacity];
        for (size_t i = 0; i < size; ++i) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        capacity = new_capacity;
    }

    bool find(string name) {
        for (int i = 0; i < size; i++) {
            if (data[i] == name) {
                return true;
            }
        }
        return false;
    }

    bool add_name(string name) {
        if (size == capacity) {
            resize();
        }
        if (!(find(name))) {
            data[size] = name;
            size++;
            return true;
        }
        return false;
    }

    int get_size() {
        return size;
    }

    string get_name(int i) {
        return data[i];
    }
};

int str_to_int(string str) {
    bool neg = false;
    int start = 0;
    if (str[0] == '-') {
        neg = true;
        start = 1;
    }
    int size = str.size();
    int rez = 0;
    for (int i = start; i < size; i++) {
        rez = rez * 10 + (str[i] - '0');
    }
    if (neg) {
        return rez * -1;
    }
    return rez;
}

struct Edge { //ребро между u и v
    int u;
    int v;
    int weight;
};

class EdgesArray {
    Edge* edges;
    int size;
    int capacity;
public:
    EdgesArray() {
        edges = new Edge[4];
        size = 0;
        capacity = 4;
    }
    
    EdgesArray(const EdgesArray& other) {
        size = other.size;
        capacity = other.capacity;
        edges = new Edge[capacity];
        for (int i = 0; i < size; ++i) {
            edges[i] = other.edges[i];
        }
    }

    EdgesArray& operator=(const EdgesArray& other) {
        if (this == &other) return *this;

        delete[] edges;

        size = other.size;
        capacity = other.capacity;
        edges = new Edge[capacity];
        for (int i = 0; i < size; ++i) {
            edges[i] = other.edges[i];
        }
        return *this;
    }
    void resize() {
        int new_capacity = capacity * 3 / 2;
        Edge* new_edges = new Edge[new_capacity];
        for (size_t i = 0; i < size; ++i) {
            new_edges[i] = edges[i];
        }
        delete[] edges;
        edges = new_edges;
        capacity = new_capacity;
    }
    void push_back(Edge edge) {
        if (size == capacity) {
            resize();
        }
        edges[size++] = edge;
    }
    Edge get_elem(int i) {
        return edges[i];
    }
    void set_elem(Edge edge, int i) {
        edges[i] = edge;
    }
    int get_size() {
        return size;
    }
    ~EdgesArray() {
        delete[] edges;
    }
};


class IntidentionMatrix {
    Names names;
    EdgesArray edges;
    int widt, heig;
    int** data;
public:
    IntidentionMatrix(int w, int h, EdgesArray arr, Names nam) {
        widt = w, heig = h;
        data = new int*[h];
        edges = arr;
        names = nam;
        for (int i = 0; i < h; i++) {
            data[i] = new int[w];
        }
    }

    ~IntidentionMatrix() {
        for (int i = 0; i < heig; ++i) {
            delete[] data[i];
        }
        delete[] data;
    }

    void init() {
        for (int i = 0; i < heig; i++) {
            for (int j = 0; j < widt; j++) {
                data[i][j] = 0;
            }
        }

        for (int i = 0; i < edges.get_size(); i++) {
            int vA = edges.get_elem(i).u;
            int vB = edges.get_elem(i).v;

            data[vA][i] = 1;
            data[vB][i] = 1;
        }
    }

    void print() {
        cout << "  ";
        for (int i = 0; i < widt; i++) {
            string nameA = names.get_name(edges.get_elem(i).u);
            string nameB = names.get_name(edges.get_elem(i).v);
            cout << nameA << nameB << edges.get_elem(i).weight << " ";
        }
        cout << endl;
        for (int i = 0; i < heig; i++) {
            cout << names.get_name(i) << " ";
            for (int j = 0; j < widt; j++) {
                cout << data[i][j] << "   ";
            }
            cout << endl;
        }
    }

};

void dfs_helper(int ind, bool* visited, AdjList& list) {
    visited[ind] = true;
    AdjNode cur = list.get_elem(ind);
    cout << cur.name << " ";

    for (int i = 0; i < cur.array.get_size(); i++) {
        string neig_name = cur.array.get_elem(i).name;
        int n_ind = list.find_index(neig_name);

        if (n_ind != -1 && !visited[n_ind]) {
            dfs_helper(n_ind, visited, list);
        }
    }
}

void dfs(int start, AdjList& list) {
    int n = list.get_size();
    bool* visited = new bool[n] {false};

    cout << "DFS: ";
    dfs_helper(start, visited, list);
}

void bfs(int start, AdjList& list) {
    int n = list.get_size();
    bool* visited = new bool[n] {false};

    int* queue = new int[n];
    int head = 0, tail = 0;

    visited[start] = true;
    queue[tail++] = start;

    cout << "BFS: ";

    while (head < tail) { //пока очередь не пустая
        int ind = queue[head++];
        AdjNode cur = list.get_elem(ind);
        cout << cur.name << " ";

        for (int i = 0; i < cur.array.get_size(); i++) {
            string neig_name = cur.array.get_elem(i).name;
            int n_ind = list.find_index(neig_name);

            if (n_ind != -1 && !visited[n_ind]) {
                visited[n_ind] = true;
                queue[tail++] = n_ind;
            }
        }
    }
}

int main() {
    //список смежности

    string enter;
    getline(cin, enter);
    stringstream ss(enter);
    string token;
    Names names;
    while (ss >> token) {
        if (!(names.add_name(token))) {
            cerr << "\nError: duplicate vertex: " << token;
            return 1;
        }
    }
    int size = names.get_size();

    AdjList list;
    for (int i = 0; i < MAXN; i++) {
        getline(cin, enter);
        if (enter.empty()) {
            if (i == size)
            {
                break;
            }
            cerr << "\nError: invalid matrix";
            return 1;
        }
        
        stringstream ss(enter);
        string token;
        int pcol = 0;
        NeighboursArray narray;
        while (ss >> token) {
            
            int weight = str_to_int(token);

            if (weight == 0) {
                pcol++;
                continue;
            }
            Neig neig;
            neig.name = names.get_name(pcol);
            neig.weig = weight;

            narray.pushback(neig);

            pcol++;

        }
        AdjNode node;
        node.array = narray;
        node.name = names.get_name(i);

        list.pushback(node);
    }

    list.print();

    dfs(0, list);
    cout << endl;
    bfs(0, list);

    


    //матрица инцидентности
    
    /*string enter;
    getline(cin, enter);
    stringstream ss(enter);
    string token;
    Names names;
    while (ss >> token) {
        if (!(names.add_name(token))) {
            cerr << "\nError: duplicate vertex: " << token;
            return 1;
        }
    }
    int size = names.get_size();

    EdgesArray array;
    for (int i = 0; i < MAXN; i++) {
        getline(cin, enter);
        if (enter.empty()) {
            if (i == size)
            {
                break;
            }
            cerr << "\nError: invalid matrix";
            return 1;
        }

        stringstream ss(enter);
        string token;
        int pcol = 0;
        
        while (ss >> token) {

            int weight = str_to_int(token);

            if (weight == 0 || pcol < i) {
                pcol++;
                continue;
            }
            Edge edge;
            edge.u = i;
            edge.v = pcol;
            edge.weight = weight;
            array.push_back(edge);
            pcol++;

        }
        
    }

    IntidentionMatrix imatrix = IntidentionMatrix(array.get_size(), names.get_size(), array, names);
    imatrix.init();
    imatrix.print();
    return 0;*/
}