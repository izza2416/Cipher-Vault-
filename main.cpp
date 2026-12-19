#include <iostream>
#include <string>
#include <fstream>
using namespace std;
struct node {
    int id;
    string msg, type;
    node* next;
    node(int i, string m, string t) {
        id = i;
        msg = m;
        type = t;
        next = NULL;
    }
};
class viewmsg {
public:
    node* head;
    node* tail;
    viewmsg() {
        head = NULL;
        tail = NULL;
    }
    node* searchmsg(int id) {
        node* p = head;
        while (p != NULL) {
            if (p->id == id) {
                return p;
            }
            p = p->next;
        }
        return NULL;
    }
    void addmsg(int id, string msg, string type) {
        if (searchmsg(id) != NULL) {
            cout << "Duplicate ID" << endl;
            return;
        }
        node* n = new node(id, msg, type);
        if (head == NULL) {
            head = n;
            tail = n;
        }
        else {
            tail->next = n;
            tail = n;
        }
    }
    void display() {
        if (head == NULL) {
            cout << "No messages available" << endl;
            return;
        }
        node* p = head;
        while (p != NULL) {
            cout << "ID: " << p->id << endl;
            cout << "Type: " << p->type << endl;
            cout << "Message: " << p->msg << endl;
            cout << "----------------------" << endl;
            p = p->next;
        }
    }
    bool erase(int id) {
        node* p = head;
        node* prev = NULL;
        while (p != NULL && p->id != id) {
            prev = p;
            p = p->next;
        }
        if (p == NULL) {
            return false;
        }
        if (prev == NULL) {
            head = p->next;
        }
        else {
            prev->next = p->next;
        }
        if (tail == p) {
            tail = prev;
        }
        delete p;
        return true;
    }
    void update(int id, string s) {
        node* p = searchmsg(id);
        if (p == NULL) {
            cout << "Message not found" << endl;
        }
        else {
            p->msg = s;
            cout << "Message updated" << endl;
        }
    }
    ~viewmsg() {
        while (head != NULL) {
            node* p = head;
            head = head->next;
            delete p;
        }
        tail = NULL;
    }
};
// HASH TABLE 
struct hashnode {
    int id;
    node* address;
    hashnode* next;
    hashnode(int i, node* p) {
        id = i;
        address = p;
        next = NULL;
    }
};
class hashTable {
    static const int SIZE = 101;
    hashnode* table[SIZE];
public:
    hashTable() {
        for (int i = 0; i < SIZE; i++) {
            table[i] = NULL;
        }
    }
    int hash(int id) {
        return (id % SIZE + SIZE) % SIZE;
    }
    void insert(node* p) {
        if (p == NULL) {
            return;
        }
        int h = hash(p->id);
        hashnode* q = table[h];
        while (q != NULL) {
            if (q->id == p->id) {
                q->address = p;
                return;
            }
            q = q->next;
        }
        q = new hashnode(p->id, p);
        q->next = table[h];
        table[h] = q;
    }
    node* search(int id) {
        int h = hash(id);
        hashnode* p = table[h];
        while (p != NULL) {
            if (p->id == id) {
                return p->address;
            }
            p = p->next;
        }
        return NULL;
    }
    void rebuild(viewmsg& msgs) {
        for (int i = 0; i < SIZE; i++) {
            while (table[i] != NULL) {
                hashnode* q = table[i];
                table[i] = table[i]->next;
                delete q;
            }
        }
        node* p = msgs.head;
        while (p != NULL) {
            insert(p);
            p = p->next;
        }
    }
    ~hashTable() {
        for (int i = 0; i < SIZE; i++) {
            while (table[i] != NULL) {
                hashnode* q = table[i];
                table[i] = table[i]->next;
                delete q;
            }
        }
    }
};
//DOUBLY LINKED HISTORY 
struct hnode {
    string action;
    hnode *prev, *next;
    hnode(string s) {
        action = s;
        prev = NULL;
        next = NULL;
    }
};
class historyList {
    hnode *head, *tail;
public:
    historyList() {
        head = NULL;
        tail = NULL;
    }
    void add(string s) {
        hnode* n = new hnode(s);
        if (head == NULL) {
            head = n;
            tail = n;
        }
        else {
            tail->next = n;
            n->prev = tail;
            tail = n;
        }
    }
    void showForward() {
        hnode* p = head;
        while (p != NULL) {
            cout << p->action << endl;
            p = p->next;
        }
    }
    void showBackward() {
        hnode* p = tail;
        while (p != NULL) {
            cout << p->action << endl;
            p = p->prev;
        }
    }
    ~historyList() {
        while (head != NULL) {
            hnode* p = head;
            head = head->next;
            delete p;
        }
    }
};
// CIRCULAR LINKED LIST OF CIPHERS 
struct cnode {
    string name;
    cnode* next;
    cnode(string s) {
        name = s;
        next = NULL;
    }
};
class cipherList {
    cnode* tail;
public:
    cipherList() {
        tail = NULL;

        add("caesar");
        add("reverse");
        add("atbash");
    }
    void add(string s) {
        cnode* n = new cnode(s);
        if (tail == NULL) {
            tail = n;
            tail->next = tail;
        }
        else {
            n->next = tail->next;
            tail->next = n;
            tail = n;
        }
    }
    void show() {
        if (tail == NULL) {
            return;
        }
        cnode* p = tail->next;
        do {
            cout << p->name << " ";
            p = p->next;
        } while (p != tail->next);
        cout << endl;
    }
    ~cipherList() {
        if (tail == NULL) {
            return;
        }
        cnode* p = tail->next;
        tail->next = NULL;
        while (p != NULL) {
            cnode* q = p;
            p = p->next;
            delete q;
        }
    }
};
// STACK USING ARRAY 
class arrayStack {
    int a[100];
    int top;
public:
    arrayStack() {
        top = -1;
    }
    bool push(int x) {
        if (top == 99) {
            return false;
        }
        top++;
        a[top] = x;
        return true;
    }
    bool pop(int &x) {
        if (top == -1) {
            return false;
        }
        x = a[top];
        top--;
        return true;
    }
    void show() {
        for (int i = top; i >= 0; i--) {
            cout << a[i] << " ";
        }
        cout << endl;
    }
};
// STACK USING LINKED LIST
struct snode {
    int id;
    snode* next;
    snode(int x) {
        id = x;
        next = NULL;
    }
};
class linkedStack {
    snode* top;

public:
    linkedStack() {
        top = NULL;
    }

    void push(int x) {
        snode* n = new snode(x);
        n->next = top;
        top = n;
    }

    bool pop(int &x) {
        if (top == NULL) {
            return false;
        }

        snode* p = top;
        x = p->id;
        top = top->next;
        delete p;

        return true;
    }

    void show() {
        snode* p = top;

        while (p != NULL) {
            cout << p->id << " ";
            p = p->next;
        }

        cout << endl;
    }

    ~linkedStack() {
        int x;

        while (pop(x)) {
        }
    }
};

// CIRCULAR ARRAY QUEUE 

class arrayQueue {
    int a[100];
    int front, rear, count;

public:
    arrayQueue() {
        front = 0;
        rear = 0;
        count = 0;
    }
    bool enqueue(int x) {
        if (count == 100) {
            return false;
        }

        a[rear] = x;
        rear = (rear + 1) % 100;
        count++;

        return true;
    }

    bool dequeue(int &x) {
        if (count == 0) {
            return false;
        }
        x = a[front];
        front = (front + 1) % 100;
        count--;
        return true;
    }
    void show() {
        for (int i = 0; i < count; i++) {
            cout << a[(front + i) % 100] << " ";
        }

        cout << endl;
    }
};

//  QUEUE USING LINKED LIST

class linkedQueue {
    snode *front, *rear;

public:
    linkedQueue() {
        front = NULL;
        rear = NULL;
    }

    void enqueue(int x) {
        snode* n = new snode(x);

        if (rear == NULL) {
            front = n;
            rear = n;
        }
        else {
            rear->next = n;
            rear = n;
        }
    }

    bool dequeue(int &x) {
        if (front == NULL) {
            return false;
        }

        snode* p = front;
        x = p->id;
        front = front->next;

        if (front == NULL) {
            rear = NULL;
        }

        delete p;
        return true;
    }

    void show() {
        snode* p = front;

        while (p != NULL) {
            cout << p->id << " ";
            p = p->next;
        }

        cout << endl;
    }

    ~linkedQueue() {
        int x;

        while (dequeue(x)) {
        }
    }
};

//  BINARY SEARCH TREE 

struct bstnode {
    int id;
    bstnode *left, *right;

    bstnode(int x) {
        id = x;
        left = NULL;
        right = NULL;
    }
};

class messageBST {
    bstnode* root;
    bstnode* add(bstnode* p, int x) {
        if (p == NULL) {
            return new bstnode(x);
        }

        if (x < p->id) {
            p->left = add(p->left, x);
        }
        else if (x > p->id) {
            p->right = add(p->right, x);
        }

        return p;
    }

    bool find(bstnode* p, int x) {
        if (p == NULL) {
            return false;
        }

        if (p->id == x) {
            return true;
        }

        if (x < p->id) {
            return find(p->left, x);
        }

        return find(p->right, x);
    }

    void inorder(bstnode* p) {
        if (p != NULL) {
            inorder(p->left);
            cout << p->id << " ";
            inorder(p->right);
        }
    }

    void preorder(bstnode* p) {
        if (p != NULL) {
            cout << p->id << " ";
            preorder(p->left);
            preorder(p->right);
        }
    }

    void postorder(bstnode* p) {
        if (p != NULL) {
            postorder(p->left);
            postorder(p->right);
            cout << p->id << " ";
        }
    }

    bstnode* minimum(bstnode* p) {
        while (p != NULL && p->left != NULL) {
            p = p->left;
        }

        return p;
    }

    bstnode* remove(bstnode* p, int x) {
        if (p == NULL) {
            return NULL;
        }

        if (x < p->id) {
            p->left = remove(p->left, x);
        }
        else if (x > p->id) {
            p->right = remove(p->right, x);
        }
        else {
            if (p->left == NULL) {
                bstnode* q = p->right;
                delete p;
                return q;
            }

            if (p->right == NULL) {
                bstnode* q = p->left;
                delete p;
                return q;
            }

            bstnode* q = minimum(p->right);
            p->id = q->id;
            p->right = remove(p->right, q->id);
        }

        return p;
    }

    void clear(bstnode* p) {
        if (p != NULL) {
            clear(p->left);
            clear(p->right);
            delete p;
        }
    }

public:
    messageBST() {
        root = NULL;
    }
    void insert(int x) {
        root = add(root, x);
    }
    bool search(int x) {
        return find(root, x);
    }
    void erase(int x) {
        root = remove(root, x);
    }
    void traversals() {
        cout << "Inorder: ";
        inorder(root);
        cout << endl << "Preorder: ";
        preorder(root);
        cout << endl << "Postorder: ";
        postorder(root);
        cout << endl;
    }
    void rebuild(viewmsg& m) {
        clear(root);
        root = NULL;
        node* p = m.head;
        while (p != NULL) {
            insert(p->id);
            p = p->next;
        }
    }
    ~messageBST() {
        clear(root);
    }
};

// GRAPH BFS AND DFS
class messageGraph {
    static const int MAX = 100;
    int ids[MAX];
    int adj[MAX][MAX];
    int n;
    int indexOf(int id) {
        for (int i = 0; i < n; i++) {
            if (ids[i] == id) {
                return i;
            }
        }
        return -1;
    }

    void dfsVisit(int v, bool visited[]) {
        visited[v] = true;
        cout << ids[v] << " ";

        for (int j = 0; j < n; j++) {
            if (adj[v][j] == 1 && !visited[j]) {
                dfsVisit(j, visited);
            }
        }
    }

public:
    messageGraph() {
        n = 0;

        for (int i = 0; i < MAX; i++) {
            for (int j = 0; j < MAX; j++) {
                adj[i][j] = 0;
            }
        }
    }
    void addVertex(int id) {
        if (indexOf(id) != -1 || n == MAX) {
            return;
        }
        ids[n] = id;
        n++;
    }

    void addEdge(int a, int b) {
        int x = indexOf(a);
        int y = indexOf(b);

        if (x == -1 || y == -1) {
            cout << "Add both message IDs first" << endl;
            return;
        }
        adj[x][y] = 1;
        adj[y][x] = 1;
    }

    void show() {
        for (int i = 0; i < n; i++) {
            cout << ids[i] << ": ";

            for (int j = 0; j < n; j++) {
                if (adj[i][j] == 1) {
                    cout << ids[j] << " ";
                }
            }
            cout << endl;
        }
    }

    void bfs(int start) {
        int s = indexOf(start);
        if (s == -1) {
            cout << "Vertex not found" << endl;
            return;
        }
        bool vis[MAX] = {false};
        int q[MAX];
        int f = 0, r = 0;
        q[r] = s;
        r++;
        vis[s] = true;

        while (f < r) {
            int v = q[f];
            f++;

            cout << ids[v] << " ";

            for (int j = 0; j < n; j++) {
                if (adj[v][j] == 1 && !vis[j]) {
                    vis[j] = true;
                    q[r] = j;
                    r++;
                }
            }
        }

        cout << endl;
    }

    void dfs(int start) {
        int s = indexOf(start);

        if (s == -1) {
            cout << "Vertex not found" << endl;
            return;
        }

        bool vis[MAX] = {false};

        dfsVisit(s, vis);
        cout << endl;
    }

    void rebuild(viewmsg& m) {
        n = 0;

        for (int i = 0; i < MAX; i++) {
            for (int j = 0; j < MAX; j++) {
                adj[i][j] = 0;
            }
        }

        node* p = m.head;

        while (p != NULL) {
            addVertex(p->id);
            p = p->next;
        }
    }
};

// ---------------- SORTING ALGORITHMS ----------------

void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
        }
    }
}

void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;

        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = key;
    }
}

void merge(int a[], int l, int mid, int r) {
    int n1 = mid - l + 1;
    int n2 = r - mid;

    int* L = new int[n1];
    int* R = new int[n2];

    for (int i = 0; i < n1; i++) {
        L[i] = a[l + i];
    }

    for (int j = 0; j < n2; j++) {
        R[j] = a[mid + 1 + j];
    }

    int i = 0;
    int j = 0;
    int k = l;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            a[k] = L[i];
            i++;
        }
        else {
            a[k] = R[j];
            j++;
        }

        k++;
    }

    while (i < n1) {
        a[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        a[k] = R[j];
        j++;
        k++;
    }

    delete[] L;
    delete[] R;
}
void mergeSort(int a[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;

        mergeSort(a, l, m);
        mergeSort(a, m + 1, r);

        merge(a, l, m, r);
    }
}

// ---------------- CIPHERS ----------------

string caesarEncrypt(string s, int key) {
    key = ((key % 26) + 26) % 26;

    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = char((s[i] - 'a' + key) % 26 + 'a');
        }
        else if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = char((s[i] - 'A' + key) % 26 + 'A');
        }
    }

    return s;
}

string caesarDecrypt(string s, int key) {
    return caesarEncrypt(s, 26 - ((key % 26 + 26) % 26));
}

string reverseCipher(string s) {
    int i = 0;
    int j = (int)s.length() - 1;

    while (i < j) {
        char c = s[i];
        s[i] = s[j];
        s[j] = c;

        i++;
        j--;
    }

    return s;
}

string atbashCipher(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = char('z' - (s[i] - 'a'));
        }
        else if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = char('Z' - (s[i] - 'A'));
        }
    }

    return s;
}

// ---------------- FILE HANDLING ----------------


void saveMessages(viewmsg& msgs) {
    ofstream out("messages.txt");

    if (!out) {
        cout << "Error opening file for saving" << endl;
        return;
    }

    node* p = msgs.head;

    while (p != NULL) {
        // Pipe separators allow messages to contain spaces.
        out << p->id << "|" << p->type << "|" << p->msg << endl;
        p = p->next;
    }

    out.close();
    cout << "Messages saved successfully" << endl;
}

int loadMessages(viewmsg& msgs) {
    ifstream in("messages.txt");

    if (!in) {
        cout << "No saved file found. Starting with an empty vault." << endl;
        return 1;
    }

    string line;
    int maxid = 0;

    while (getline(in, line)) {
        size_t first = line.find('|');
        size_t second = line.find('|', first == string::npos ? first : first + 1);

        if (first == string::npos || second == string::npos) {
            // Ignore malformed or old-format lines safely.
            continue;
        }

        int id;
        try {
            id = stoi(line.substr(0, first));
        }
        catch (...) {
            continue;
        }

        string type = line.substr(first + 1, second - first - 1);
        string msg = line.substr(second + 1);

        if (id > 0 && !msg.empty() && msgs.searchmsg(id) == NULL) {
            msgs.addmsg(id, msg, type);
            if (id > maxid) {
                maxid = id;
            }
        }
    }

    in.close();
    cout << "Messages loaded successfully" << endl;
    return maxid + 1;
}
