/*
 * ================================================================
 *   AIRPORT AND FLIGHT MANAGEMENT SYSTEM
 *   Air University - Data Structures Lab - Final Term, Fall 2026
 *   Laraib Fatima (2502462)  |  Syed Jawad (2502464)
 */
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>


// ==================================================================
//   UTILITY FUNCTIONS
// ==================================================================
namespace util {

inline std::string toStr(long v) { std::ostringstream o; o << v; return o.str(); }

inline std::string trim(const std::string& s) {
    std::string::size_type a = 0, b = s.size();
    while (a < b && std::isspace((unsigned char)s[a])) ++a;
    while (b > a && std::isspace((unsigned char)s[b - 1])) --b;
    return s.substr(a, b - a);
}
inline std::string upper(std::string s) {
    for (std::string::size_type i = 0; i < s.size(); ++i) s[i] = (char)std::toupper((unsigned char)s[i]);
    return s;
}
inline std::string clean(const std::string& s, std::string::size_type maxLen = 40) {
    std::string out;
    for (std::string::size_type i = 0; i < s.size() && out.size() < maxLen; ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c >= 32 && c < 127 && c != '|') out += (char)c;
    }
    return trim(out);
}
inline bool isCode(const std::string& s, std::string::size_type minLen, std::string::size_type maxLen) {
    if (s.size() < minLen || s.size() > maxLen) return false;
    for (std::string::size_type i = 0; i < s.size(); ++i)
        if (!std::isalnum((unsigned char)s[i]) && s[i] != '-') return false;
    return true;
}
inline bool isTime(const std::string& t) {
    if (t.size() != 5 || t[2] != ':') return false;
    for (int i = 0; i < 5; ++i)
        if (i != 2 && !std::isdigit((unsigned char)t[i])) return false;
    return std::atoi(t.substr(0, 2).c_str()) < 24 && std::atoi(t.substr(3).c_str()) < 60;
}
inline bool toNumber(const std::string& s, double& out) {
    if (s.empty()) return false;
    char* end = 0;
    out = std::strtod(s.c_str(), &end);
    return *end == '\0' && out == out;
}

} // namespace util


// ==================================================================
//   JSON WRITER (C++ to frontend)
// ==================================================================
// Small JSON writer so the C++ backend can talk to the web frontend
class Json {
public:
    Json() : needComma(false) { out.precision(10); }
    Json& obj() { comma(); out << '{'; needComma = false; return *this; }
    Json& arr() { comma(); out << '['; needComma = false; return *this; }
    Json& endObj() { out << '}'; needComma = true; return *this; }
    Json& endArr() { out << ']'; needComma = true; return *this; }
    Json& key(const std::string& k) { comma(); quote(k); out << ':'; needComma = false; return *this; }
    Json& val(const std::string& v) { comma(); quote(v); needComma = true; return *this; }
    Json& val(const char* v) { return val(std::string(v)); }
    Json& val(int v) { comma(); out << v; needComma = true; return *this; }
    Json& val(double v) { comma(); out << v; needComma = true; return *this; }
    Json& val(bool v) { comma(); out << (v ? "true" : "false"); needComma = true; return *this; }
    Json& null() { comma(); out << "null"; needComma = true; return *this; }
    template <class T> Json& kv(const std::string& k, const T& v) { key(k); return val(v); }
    std::string str() const { return out.str(); }

private:
    std::ostringstream out;
    bool needComma;
    void comma() { if (needComma) out << ','; }
    void quote(const std::string& s) {
        out << '"';
        for (std::string::size_type i = 0; i < s.size(); ++i) {
            unsigned char c = (unsigned char)s[i];
            if (c == '"' || c == '\\') out << '\\' << s[i];
            else if (c == '\n') out << "\\n";
            else if (c >= 32) out << s[i];
        }
        out << '"';
    }
};


// ==================================================================
//   DATA STRUCTURE 1: LINKED LIST
// ==================================================================
// DATA STRUCTURE: Singly Linked List (template)
// Used for: passenger list of every flight, adjacency list of the route graph.
// push_back O(1), remove O(n), traversal O(n)

template <class T>
class LinkedList {
public:
    struct Node {
        T data;
        Node* next;
        Node(const T& d) : data(d), next(0) {}
    };

    LinkedList() : head(0), tail(0), count(0) {}
    ~LinkedList() { clear(); }

    void push_back(const T& value) {
        Node* n = new Node(value);
        if (!head) head = tail = n;
        else { tail->next = n; tail = n; }
        ++count;
    }

    // Remove the first node holding this value
    bool remove(const T& value) {
        Node* prev = 0;
        for (Node* cur = head; cur; prev = cur, cur = cur->next) {
            if (cur->data == value) {
                if (prev) prev->next = cur->next;
                else head = cur->next;
                if (cur == tail) tail = prev;
                delete cur;
                --count;
                return true;
            }
        }
        return false;
    }

    bool contains(const T& value) const {
        for (Node* cur = head; cur; cur = cur->next)
            if (cur->data == value) return true;
        return false;
    }

    void clear() {
        while (head) { Node* n = head; head = head->next; delete n; }
        tail = 0;
        count = 0;
    }

    Node* begin() const { return head; }
    int size() const { return count; }
    bool empty() const { return count == 0; }

private:
    Node* head;
    Node* tail;
    int count;
    LinkedList(const LinkedList&);             // copying not allowed
    LinkedList& operator=(const LinkedList&);
};


// ==================================================================
//   DATA STRUCTURE 2: QUEUE
// ==================================================================
// DATA STRUCTURE: Queue (FIFO), linked implementation
// Used for: check-in counter line, waiting list of full flights, BFS.
// enqueue O(1), dequeue O(1)

template <class T>
class Queue {
public:
    struct Node {
        T data;
        Node* next;
        Node(const T& d) : data(d), next(0) {}
    };

    Queue() : frontNode(0), rearNode(0), count(0) {}
    ~Queue() { clear(); }

    void enqueue(const T& value) {
        Node* n = new Node(value);
        if (!rearNode) frontNode = rearNode = n;
        else { rearNode->next = n; rearNode = n; }
        ++count;
    }

    bool dequeue(T& out) {
        if (!frontNode) return false;
        Node* n = frontNode;
        out = n->data;
        frontNode = n->next;
        if (!frontNode) rearNode = 0;
        delete n;
        --count;
        return true;
    }

    // Remove a particular item from anywhere (e.g. a ticket is cancelled)
    bool remove(const T& value) {
        Node* prev = 0;
        for (Node* cur = frontNode; cur; prev = cur, cur = cur->next) {
            if (cur->data == value) {
                if (prev) prev->next = cur->next;
                else frontNode = cur->next;
                if (cur == rearNode) rearNode = prev;
                delete cur;
                --count;
                return true;
            }
        }
        return false;
    }

    bool contains(const T& value) const {
        for (Node* cur = frontNode; cur; cur = cur->next)
            if (cur->data == value) return true;
        return false;
    }

    void clear() { T tmp; while (dequeue(tmp)) {} }
    Node* front() const { return frontNode; }
    int size() const { return count; }
    bool empty() const { return count == 0; }

private:
    Node* frontNode;
    Node* rearNode;
    int count;
    Queue(const Queue&);
    Queue& operator=(const Queue&);
};


// ==================================================================
//   DATA STRUCTURE 3: STACK
// ==================================================================
// DATA STRUCTURE: Stack (LIFO), linked implementation with a size limit
// Used for: UNDO history.
// push O(1), pop O(1)  (dropping the oldest item when full is O(n))

template <class T>
class Stack {
public:
    struct Node {
        T data;
        Node* next;
        Node(const T& d, Node* n) : data(d), next(n) {}
    };

    explicit Stack(int limit = 25) : topNode(0), count(0), maxSize(limit) {}
    ~Stack() { clear(); }

    void push(const T& value) {
        topNode = new Node(value, topNode);
        if (++count > maxSize) dropBottom();
    }

    bool pop(T& out) {
        if (!topNode) return false;
        Node* n = topNode;
        out = n->data;
        topNode = n->next;
        delete n;
        --count;
        return true;
    }

    void clear() { T tmp; while (pop(tmp)) {} }
    Node* top() const { return topNode; }
    int size() const { return count; }
    bool empty() const { return count == 0; }

private:
    Node* topNode;
    int count;
    int maxSize;

    void dropBottom() {
        Node* cur = topNode;
        while (cur->next && cur->next->next) cur = cur->next;
        if (cur->next) { delete cur->next; cur->next = 0; --count; }
    }
    Stack(const Stack&);
    Stack& operator=(const Stack&);
};


// ==================================================================
//   DATA STRUCTURE 4: MIN-HEAP (PRIORITY QUEUE)
// ==================================================================
// DATA STRUCTURE: Priority Queue implemented as a binary Min-Heap on a dynamic array
// Used for: runway scheduling (emergency first) and Dijkstra's shortest path.
// push O(log n), pop O(log n), top O(1)
// T must provide operator<

template <class T>
class MinHeap {
public:
    MinHeap() : items(new T[8]), capacity(8), count(0) {}
    ~MinHeap() { delete[] items; }

    void push(const T& value) {
        if (count == capacity) grow();
        items[count] = value;
        siftUp(count++);
    }

    bool pop(T& out) {
        if (count == 0) return false;
        out = items[0];
        items[0] = items[--count];
        siftDown(0);
        return true;
    }

    // Remove the element stored at array position i
    void removeAt(int i) {
        if (i < 0 || i >= count) return;
        items[i] = items[--count];
        if (i < count) { siftDown(i); siftUp(i); }
    }

    void clear() { count = 0; }
    int size() const { return count; }
    bool empty() const { return count == 0; }
    const T& at(int i) const { return items[i]; }   // array order (for the visualizer)

private:
    T* items;
    int capacity;
    int count;

    void grow() {
        T* bigger = new T[capacity * 2];
        for (int i = 0; i < count; ++i) bigger[i] = items[i];
        delete[] items;
        items = bigger;
        capacity *= 2;
    }
    void swapItems(int a, int b) { T t = items[a]; items[a] = items[b]; items[b] = t; }
    void siftUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (!(items[i] < items[parent])) break;
            swapItems(i, parent);
            i = parent;
        }
    }
    void siftDown(int i) {
        while (true) {
            int left = 2 * i + 1, right = left + 1, best = i;
            if (left < count && items[left] < items[best]) best = left;
            if (right < count && items[right] < items[best]) best = right;
            if (best == i) break;
            swapItems(i, best);
            i = best;
        }
    }
    MinHeap(const MinHeap&);
    MinHeap& operator=(const MinHeap&);
};


// ==================================================================
//   DATA STRUCTURE 5: AVL TREE
// ==================================================================
// DATA STRUCTURE: AVL Tree (self-balancing Binary Search Tree)
// Used for: storing flights by flight number.
// insert / search / delete are all O(log n). In-order traversal gives sorted flights.

template <class V>
class AVLTree {
public:
    struct Node {
        std::string key;
        V value;
        Node* left;
        Node* right;
        int height;
        Node(const std::string& k, const V& v) : key(k), value(v), left(0), right(0), height(1) {}
    };

    AVLTree() : root(0), count(0) {}
    ~AVLTree() { clear(); }

    bool insert(const std::string& key, const V& value) {
        bool added = false;
        root = insert(root, key, value, added);
        if (added) ++count;
        return added;
    }

    bool remove(const std::string& key) {
        bool removed = false;
        root = remove(root, key, removed);
        if (removed) --count;
        return removed;
    }

    // Returns 0 when the key is not present
    V find(const std::string& key) const {
        Node* cur = root;
        while (cur) {
            if (key == cur->key) return cur->value;
            cur = key < cur->key ? cur->left : cur->right;
        }
        return V();
    }

    // Copy all values in sorted key order into out[] (out must hold size() items)
    void toArray(V* out) const { int i = 0; inorder(root, out, i); }

    void clear() { destroy(root); root = 0; count = 0; }
    int size() const { return count; }
    int height() const { return height(root); }
    Node* getRoot() const { return root; }

private:
    Node* root;
    int count;

    static int height(Node* n) { return n ? n->height : 0; }
    static int balance(Node* n) { return height(n->left) - height(n->right); }
    static void update(Node* n) {
        int l = height(n->left), r = height(n->right);
        n->height = 1 + (l > r ? l : r);
    }
    static Node* rotateRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        update(y);
        update(x);
        return x;
    }
    static Node* rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        update(x);
        update(y);
        return y;
    }
    // Fix the four unbalanced cases: LL, LR, RR, RL
    static Node* rebalance(Node* n) {
        update(n);
        int b = balance(n);
        if (b > 1) {
            if (balance(n->left) < 0) n->left = rotateLeft(n->left);
            return rotateRight(n);
        }
        if (b < -1) {
            if (balance(n->right) > 0) n->right = rotateRight(n->right);
            return rotateLeft(n);
        }
        return n;
    }
    static Node* insert(Node* n, const std::string& key, const V& value, bool& added) {
        if (!n) { added = true; return new Node(key, value); }
        if (key < n->key) n->left = insert(n->left, key, value, added);
        else if (key > n->key) n->right = insert(n->right, key, value, added);
        else return n;
        return rebalance(n);
    }
    static Node* remove(Node* n, const std::string& key, bool& removed) {
        if (!n) return 0;
        if (key < n->key) n->left = remove(n->left, key, removed);
        else if (key > n->key) n->right = remove(n->right, key, removed);
        else {
            removed = true;
            if (!n->left || !n->right) {
                Node* child = n->left ? n->left : n->right;
                delete n;
                return child;
            }
            Node* successor = n->right;            // smallest node on the right side
            while (successor->left) successor = successor->left;
            n->key = successor->key;
            n->value = successor->value;
            bool dummy = false;
            n->right = remove(n->right, successor->key, dummy);
        }
        return rebalance(n);
    }
    static void inorder(Node* n, V* out, int& i) {
        if (!n) return;
        inorder(n->left, out, i);
        out[i++] = n->value;
        inorder(n->right, out, i);
    }
    static void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
    AVLTree(const AVLTree&);
    AVLTree& operator=(const AVLTree&);
};


// ==================================================================
//   DATA STRUCTURE 6: HASH TABLE
// ==================================================================
// DATA STRUCTURE: Hash Table with separate chaining (string -> value)
// Used for: finding a passenger by ticket ID in O(1) average time.

template <class V>
class HashTable {
public:
    struct Node {
        std::string key;
        V value;
        Node* next;
        Node(const std::string& k, const V& v, Node* n) : key(k), value(v), next(n) {}
    };

    HashTable() : buckets(0), bucketCount(17), count(0) { buckets = makeBuckets(bucketCount); }
    ~HashTable() { clear(); delete[] buckets; }

    bool insert(const std::string& key, const V& value) {
        if (find(key)) return false;
        if (count + 1 > bucketCount * 2) rehash(bucketCount * 2 + 1);
        int i = indexOf(key, bucketCount);
        buckets[i] = new Node(key, value, buckets[i]);
        ++count;
        return true;
    }

    V find(const std::string& key) const {
        for (Node* n = buckets[indexOf(key, bucketCount)]; n; n = n->next)
            if (n->key == key) return n->value;
        return V();
    }

    bool remove(const std::string& key) {
        int i = indexOf(key, bucketCount);
        Node* prev = 0;
        for (Node* n = buckets[i]; n; prev = n, n = n->next) {
            if (n->key == key) {
                if (prev) prev->next = n->next;
                else buckets[i] = n->next;
                delete n;
                --count;
                return true;
            }
        }
        return false;
    }

    void clear() {
        for (int i = 0; i < bucketCount; ++i) {
            while (buckets[i]) { Node* n = buckets[i]; buckets[i] = n->next; delete n; }
        }
        count = 0;
    }

    int size() const { return count; }
    int buckets_() const { return bucketCount; }
    Node* bucket(int i) const { return buckets[i]; }

private:
    Node** buckets;
    int bucketCount;
    int count;

    // djb2 string hash function
    static int indexOf(const std::string& key, int mod) {
        unsigned long h = 5381;
        for (std::string::size_type i = 0; i < key.size(); ++i)
            h = h * 33 + (unsigned char)key[i];
        return (int)(h % (unsigned long)mod);
    }
    static Node** makeBuckets(int n) {
        Node** b = new Node*[n];
        for (int i = 0; i < n; ++i) b[i] = 0;
        return b;
    }
    void rehash(int newCount) {
        Node** bigger = makeBuckets(newCount);
        for (int i = 0; i < bucketCount; ++i) {
            while (buckets[i]) {
                Node* n = buckets[i];
                buckets[i] = n->next;
                int j = indexOf(n->key, newCount);
                n->next = bigger[j];
                bigger[j] = n;
            }
        }
        delete[] buckets;
        buckets = bigger;
        bucketCount = newCount;
    }
    HashTable(const HashTable&);
    HashTable& operator=(const HashTable&);
};


// ==================================================================
//   DATA STRUCTURE 7: GRAPH (Dijkstra and BFS)
// ==================================================================
// DATA STRUCTURE: Weighted undirected Graph (adjacency list)
// Vertices = airports, edges = air routes, weight = distance in km.
// Algorithms: Dijkstra (shortest distance) and BFS (fewest stops).

const int MAX_AIRPORTS = 60;

struct Edge {
    int to;
    double km;
    Edge() : to(-1), km(0) {}
    Edge(int t, double k) : to(t), km(k) {}
    bool operator==(const Edge& o) const { return to == o.to; }
};

class Graph {
public:
    Graph() : n(0) {}

    void clear() {
        for (int i = 0; i < MAX_AIRPORTS; ++i) adj[i].clear();
        n = 0;
    }
    void setVertexCount(int count) { n = count; }
    int vertexCount() const { return n; }
    bool hasEdge(int a, int b) const { return adj[a].contains(Edge(b, 0)); }

    bool addEdge(int a, int b, double km) {
        if (a == b || hasEdge(a, b)) return false;
        adj[a].push_back(Edge(b, km));
        adj[b].push_back(Edge(a, km));
        return true;
    }
    bool removeEdge(int a, int b) {
        bool removed = adj[a].remove(Edge(b, 0));
        adj[b].remove(Edge(a, 0));
        return removed;
    }
    const LinkedList<Edge>& neighbours(int v) const { return adj[v]; }

    // Dijkstra using our Min-Heap. Fills path[] and returns its length (0 = no route).
    int shortestPath(int src, int dst, int* path) const {
        double dist[MAX_AIRPORTS];
        int parent[MAX_AIRPORTS];
        bool done[MAX_AIRPORTS];
        for (int i = 0; i < n; ++i) { dist[i] = 1e18; parent[i] = -1; done[i] = false; }
        MinHeap<Item> heap;
        dist[src] = 0;
        heap.push(Item(0, src));
        Item cur;
        while (heap.pop(cur)) {
            int u = cur.vertex;
            if (done[u]) continue;
            done[u] = true;
            if (u == dst) break;
            for (LinkedList<Edge>::Node* e = adj[u].begin(); e; e = e->next) {
                int v = e->data.to;
                if (dist[u] + e->data.km < dist[v]) {
                    dist[v] = dist[u] + e->data.km;
                    parent[v] = u;
                    heap.push(Item(dist[v], v));
                }
            }
        }
        return buildPath(src, dst, parent, path);
    }

    // Breadth First Search using our Queue
    int fewestStops(int src, int dst, int* path) const {
        int parent[MAX_AIRPORTS];
        bool seen[MAX_AIRPORTS];
        for (int i = 0; i < n; ++i) { parent[i] = -1; seen[i] = false; }
        Queue<int> q;
        q.enqueue(src);
        seen[src] = true;
        int u;
        while (q.dequeue(u)) {
            if (u == dst) break;
            for (LinkedList<Edge>::Node* e = adj[u].begin(); e; e = e->next) {
                int v = e->data.to;
                if (!seen[v]) { seen[v] = true; parent[v] = u; q.enqueue(v); }
            }
        }
        return buildPath(src, dst, parent, path);
    }

private:
    struct Item {
        double dist;
        int vertex;
        Item() : dist(0), vertex(0) {}
        Item(double d, int v) : dist(d), vertex(v) {}
        bool operator<(const Item& o) const { return dist < o.dist; }
    };
    LinkedList<Edge> adj[MAX_AIRPORTS];
    int n;

    static int buildPath(int src, int dst, const int* parent, int* path) {
        if (src != dst && parent[dst] == -1) return 0;
        int temp[MAX_AIRPORTS], len = 0;
        for (int v = dst; v != -1; v = parent[v]) temp[len++] = v;
        for (int i = 0; i < len; ++i) path[i] = temp[len - 1 - i];
        return len;
    }
};


// ==================================================================
//   ALGORITHM: MERGE SORT
// ==================================================================
// ALGORITHM: Merge Sort, O(n log n), stable. Used to sort the flight board.

template <class T, class Less>
void mergeSort(T* a, int n, Less less) {
    if (n < 2) return;
    int mid = n / 2;
    mergeSort(a, mid, less);
    mergeSort(a + mid, n - mid, less);
    T* temp = new T[n];
    int i = 0, j = mid, k = 0;
    while (i < mid && j < n) temp[k++] = less(a[j], a[i]) ? a[j++] : a[i++];
    while (i < mid) temp[k++] = a[i++];
    while (j < n) temp[k++] = a[j++];
    for (k = 0; k < n; ++k) a[k] = temp[k];
    delete[] temp;
}


// ==================================================================
//   CLASS: AIRPORT
// ==================================================================
// Encapsulation: data is private, read through getters
class Airport {
public:
    Airport() : lat(0), lon(0) {}
    Airport(const std::string& code_, const std::string& name_, const std::string& city_,
            const std::string& country_, double lat_, double lon_)
        : code(code_), name(name_), city(city_), country(country_), lat(lat_), lon(lon_) {}

    const std::string& getCode() const { return code; }
    const std::string& getName() const { return name; }
    const std::string& getCity() const { return city; }
    const std::string& getCountry() const { return country; }
    double getLat() const { return lat; }
    double getLon() const { return lon; }

private:
    std::string code, name, city, country;
    double lat, lon;
};


// ==================================================================
//   CLASS: PERSON (base class)
// ==================================================================
// Base class (Inheritance): Passenger is a Person
class Person {
public:
    Person(const std::string& name_, const std::string& passport_) : name(name_), passport(passport_) {}
    virtual ~Person() {}
    const std::string& getName() const { return name; }
    const std::string& getPassport() const { return passport; }
    virtual std::string role() const { return "Person"; }

private:
    std::string name;
    std::string passport;
};


// ==================================================================
//   CLASS: PASSENGER (inheritance)
// ==================================================================
class Passenger : public Person {
public:
    Passenger(const std::string& ticket_, const std::string& name_, const std::string& passport_,
              const std::string& flight_, const std::string& seat_, const std::string& status_)
        : Person(name_, passport_), ticket(ticket_), flight(flight_), seat(seat_), status(status_) {}

    std::string role() const { return "Passenger"; }
    const std::string& getTicket() const { return ticket; }
    const std::string& getFlight() const { return flight; }
    const std::string& getSeat() const { return seat; }
    const std::string& getStatus() const { return status; }   // Booked, Waitlist, Boarded
    void setSeat(const std::string& s) { seat = s; }
    void setStatus(const std::string& s) { status = s; }

private:
    std::string ticket, flight, seat, status;
};


// ==================================================================
//   CLASSES: FLIGHT, DOMESTIC, INTERNATIONAL (polymorphism)
// ==================================================================
// Abstract base class (Abstraction + Polymorphism)
class Flight {
public:
    Flight(const std::string& number_, const std::string& from_, const std::string& to_,
           const std::string& time_, const std::string& gate_, int capacity_, const std::string& status_)
        : number(number_), from(from_), to(to_), time(time_), gate(gate_), status(status_), capacity(capacity_) {}
    virtual ~Flight() {}

    virtual std::string type() const = 0;            // pure virtual
    virtual double fare(double km) const = 0;        // each type has its own fare rule

    const std::string& getNumber() const { return number; }
    const std::string& getFrom() const { return from; }
    const std::string& getTo() const { return to; }
    const std::string& getTime() const { return time; }
    const std::string& getGate() const { return gate; }
    const std::string& getStatus() const { return status; }
    void setStatus(const std::string& s) { status = s; }
    int getCapacity() const { return capacity; }
    int seatsLeft() const { return capacity - manifest.size(); }

    bool isOpenForBooking() const {
        return status == "Scheduled" || status == "Boarding" || status == "Delayed";
    }
    bool isSeatTaken(const std::string& seat) const {
        for (LinkedList<Passenger*>::Node* n = manifest.begin(); n; n = n->next)
            if (n->data->getSeat() == seat) return true;
        return false;
    }
    // Seats are 6 per row: A B C D E F
    std::string seatName(int index) const {
        int row = index / 6 + 1;
        std::string s;
        if (row >= 10) s += char('0' + row / 10);
        s += char('0' + row % 10);
        s += char('A' + index % 6);
        return s;
    }
    std::string firstFreeSeat() const {
        for (int i = 0; i < capacity; ++i)
            if (!isSeatTaken(seatName(i))) return seatName(i);
        return "";
    }
    bool isValidSeat(const std::string& seat) const {
        for (int i = 0; i < capacity; ++i)
            if (seatName(i) == seat) return true;
        return false;
    }

    LinkedList<Passenger*> manifest;   // confirmed passengers
    Queue<Passenger*> waitlist;        // FIFO waiting list

private:
    std::string number, from, to, time, gate, status;
    int capacity;
};

class DomesticFlight : public Flight {
public:
    DomesticFlight(const std::string& n, const std::string& f, const std::string& t,
                   const std::string& tm, const std::string& g, int cap, const std::string& s)
        : Flight(n, f, t, tm, g, cap, s) {}
    std::string type() const { return "Domestic"; }
    double fare(double km) const { return 6000 + km * 12; }                 // PKR
};

class InternationalFlight : public Flight {
public:
    InternationalFlight(const std::string& n, const std::string& f, const std::string& t,
                        const std::string& tm, const std::string& g, int cap, const std::string& s)
        : Flight(n, f, t, tm, g, cap, s) {}
    std::string type() const { return "International"; }
    double fare(double km) const { return (15000 + km * 18) * 1.08; }       // PKR + 8% tax
};


// ==================================================================
//   CONTROLLER CLASS: AIRPORT SYSTEM (all features)
// ==================================================================
// One request waiting for the runway. Lower priority number = served first.
struct RunwayRequest {
    int priority;          // 1 Emergency, 2 High, 3 Normal
    int order;             // arrival order, so equal priority stays FIFO
    std::string flight;
    std::string op;        // TAKEOFF or LANDING
    RunwayRequest() : priority(3), order(0) {}
    bool operator<(const RunwayRequest& o) const {
        if (priority != o.priority) return priority < o.priority;
        return order < o.order;
    }
};

struct Snapshot {
    std::string label;
    std::string data;
};

struct Result {
    bool ok;
    std::string message;
    Result(bool o, const std::string& m) : ok(o), message(m) {}
};

// The controller class: owns every data structure and all business rules
class AirportSystem {
public:
    explicit AirportSystem(const std::string& file)
        : airportCount(0), nextTicket(1001), runwayOrder(1), undoStack(25), dataFile(file) {
        std::ifstream in(dataFile.c_str(), std::ios::binary);
        std::ostringstream all;
        if (in) all << in.rdbuf();
        if (all.str().empty()) { seed(); save(); }
        else load(all.str());
    }
    ~AirportSystem() { clearAll(); }

    // ---------------- Airports and routes (GRAPH) ----------------
    Result addAirport(const std::string& code_, const std::string& name_, const std::string& city_,
                      const std::string& country_, const std::string& lat_, const std::string& lon_) {
        std::string code = util::upper(util::clean(code_, 3));
        std::string name = util::clean(name_), city = util::clean(city_, 30), country = util::clean(country_, 30);
        double lat, lon;
        if (util::trim(code_).size() != 3 || !util::isCode(code, 3, 3)) return fail("Airport code must be 3 letters, e.g. KHI");
        if (name.empty() || city.empty() || country.empty()) return fail("Fill in name, city and country");
        if (!util::toNumber(lat_, lat) || !util::toNumber(lon_, lon) || lat < -90 || lat > 90 || lon < -180 || lon > 180)
            return fail("Latitude must be -90..90 and longitude -180..180");
        if (indexOf(code) >= 0) return fail("Airport " + code + " already exists");
        if (airportCount >= MAX_AIRPORTS) return fail("Airport limit reached");
        remember("Add airport " + code);
        airports[airportCount++] = Airport(code, name, city, country, lat, lon);
        graph.setVertexCount(airportCount);
        save();
        return good("Airport " + code + " added. Now connect it with a route.");
    }

    Result removeAirport(const std::string& code_) {
        std::string code = util::upper(util::trim(code_));
        int idx = indexOf(code);
        if (idx < 0) return fail("Airport not found");
        Flight** list = flightArray();
        bool used = false;
        for (int i = 0; i < flights.size(); ++i)
            if (list[i]->getFrom() == code || list[i]->getTo() == code) used = true;
        delete[] list;
        if (used) return fail("Delete the flights of " + code + " first");
        remember("Remove airport " + code);
        // Rebuild the file text without this airport and its routes, then reload
        std::istringstream in(serialize());
        std::ostringstream kept;
        std::string line;
        while (std::getline(in, line)) {
            if (line.compare(0, 6, "A|" + code + "|") == 0) continue;
            if (line.compare(0, 2, "R|") == 0 && line.find("|" + code) != std::string::npos) continue;
            kept << line << '\n';
        }
        load(kept.str());
        save();
        return good("Airport " + code + " removed");
    }

    Result addRoute(const std::string& a_, const std::string& b_) {
        int a = indexOf(util::upper(util::trim(a_))), b = indexOf(util::upper(util::trim(b_)));
        if (a < 0 || b < 0) return fail("Airport not found");
        if (a == b) return fail("Choose two different airports");
        if (graph.hasEdge(a, b)) return fail("Route already exists");
        remember("Add route " + airports[a].getCode() + "-" + airports[b].getCode());
        graph.addEdge(a, b, distance(a, b));
        save();
        return good("Route added (" + util::toStr((long)(distance(a, b) + 0.5)) + " km)");
    }

    Result removeRoute(const std::string& a_, const std::string& b_) {
        int a = indexOf(util::upper(util::trim(a_))), b = indexOf(util::upper(util::trim(b_)));
        if (a < 0 || b < 0 || !graph.hasEdge(a, b)) return fail("Route not found");
        remember("Remove route " + airports[a].getCode() + "-" + airports[b].getCode());
        graph.removeEdge(a, b);
        save();
        return good("Route removed");
    }

    std::string findRoute(const std::string& from, const std::string& to, const std::string& mode) const {
        int a = indexOf(util::upper(util::trim(from))), b = indexOf(util::upper(util::trim(to)));
        Json j;
        j.obj();
        int path[MAX_AIRPORTS];
        int len = 0;
        if (a >= 0 && b >= 0 && a != b)
            len = (mode == "stops") ? graph.fewestStops(a, b, path) : graph.shortestPath(a, b, path);
        if (len == 0) {
            j.kv("ok", false).kv("message", a == b ? "Choose two different airports" : "No route connects these airports");
        } else {
            double total = 0;
            j.kv("ok", true).kv("algorithm", mode == "stops" ? "Breadth First Search" : "Dijkstra");
            j.key("path").arr();
            for (int i = 0; i < len; ++i) j.val(airports[path[i]].getCode());
            j.endArr();
            j.key("legs").arr();
            for (int i = 0; i + 1 < len; ++i) {
                double km = distance(path[i], path[i + 1]);
                total += km;
                j.obj().kv("from", airports[path[i]].getCode()).kv("to", airports[path[i + 1]].getCode())
                    .kv("km", std::floor(km + 0.5)).endObj();
            }
            j.endArr();
            j.kv("km", std::floor(total + 0.5)).kv("stops", len - 2);
        }
        j.endObj();
        return j.str();
    }

    // ---------------- Flights (AVL TREE) ----------------
    Result addFlight(const std::string& number_, const std::string& from_, const std::string& to_,
                     const std::string& time_, const std::string& gate_, const std::string& capacity_) {
        std::string number = util::upper(util::trim(number_)), from = util::upper(util::trim(from_)),
                    to = util::upper(util::trim(to_)), time = util::trim(time_),
                    gate = util::upper(util::clean(gate_, 4));
        double cap;
        if (!util::isCode(number, 3, 8)) return fail("Flight number: 3-8 letters/digits, e.g. PK-301");
        if (flights.find(number)) return fail("Flight " + number + " already exists");
        int a = indexOf(from), b = indexOf(to);
        if (a < 0 || b < 0 || a == b) return fail("Choose two different airports");
        if (!util::isTime(time)) return fail("Time must be HH:MM");
        if (gate.empty()) return fail("Enter a gate");
        if (!util::toNumber(capacity_, cap) || cap < 1 || cap > 60 || cap != std::floor(cap))
            return fail("Capacity must be a whole number from 1 to 60");
        remember("Add flight " + number);
        flights.insert(number, makeFlight(number, from, to, time, gate, (int)cap, "Scheduled"));
        bool newRoute = graph.addEdge(a, b, distance(a, b));
        save();
        return good("Flight " + number + " added to the AVL tree" + (newRoute ? " (new route created)" : ""));
    }

    Result deleteFlight(const std::string& number_) {
        std::string number = util::upper(util::trim(number_));
        Flight* f = flights.find(number);
        if (!f) return fail("Flight not found");
        remember("Delete flight " + number);
        dropRunway(number);
        for (LinkedList<Passenger*>::Node* n = f->manifest.begin(); n; n = n->next) destroyPassenger(n->data);
        Passenger* p;
        while (f->waitlist.dequeue(p)) destroyPassenger(p);
        flights.remove(number);
        delete f;
        save();
        return good("Flight " + number + " deleted");
    }

    Result setStatus(const std::string& number_, const std::string& status) {
        Flight* f = flights.find(util::upper(util::trim(number_)));
        if (!f) return fail("Flight not found");
        if (!isStatus(status)) return fail("Unknown status");
        remember("Status of " + f->getNumber() + " to " + status);
        f->setStatus(status);
        if (!f->isOpenForBooking()) leaveCheckin(f->getNumber());
        // Remove runway requests that no longer make sense
        for (int i = runway.size() - 1; i >= 0; --i) {
            const RunwayRequest& r = runway.at(i);
            if (r.flight == f->getNumber() && !canUseRunway(*f, r.op)) { runway.removeAt(i); i = runway.size(); }
        }
        save();
        return good(f->getNumber() + " is now " + status);
    }

    // ---------------- Passengers (HASH TABLE + LINKED LIST + QUEUE) ----------------
    Result book(const std::string& number_, const std::string& name_, const std::string& passport_,
                const std::string& seat_) {
        Flight* f = flights.find(util::upper(util::trim(number_)));
        std::string name = util::clean(name_), passport = util::upper(util::clean(passport_, 20)),
                    seat = util::upper(util::trim(seat_));
        if (!f) return fail("Flight not found");
        if (!f->isOpenForBooking()) return fail("Booking is closed: flight is " + f->getStatus());
        if (name.size() < 2) return fail("Enter the passenger name");
        if (passport.size() < 4) return fail("Enter a passport / CNIC number (at least 4 characters)");
        if (hasPassport(*f, passport)) return fail("This passport already has a ticket on " + f->getNumber());
        bool full = f->seatsLeft() <= 0;
        if (!full) {
            if (seat.empty()) seat = f->firstFreeSeat();
            if (!f->isValidSeat(seat)) return fail("Seat " + seat + " does not exist on this flight");
            if (f->isSeatTaken(seat)) return fail("Seat " + seat + " is already taken");
        }
        remember("Book " + name + " on " + f->getNumber());
        std::string ticket = "TK" + util::toStr(nextTicket++);
        Passenger* p = new Passenger(ticket, name, passport, f->getNumber(), full ? "" : seat, full ? "Waitlist" : "Booked");
        passengers.insert(ticket, p);
        if (full) {
            f->waitlist.enqueue(p);
            save();
            return good("Flight full. " + ticket + " added to the waiting queue at position " + util::toStr(f->waitlist.size()));
        }
        f->manifest.push_back(p);
        save();
        return good("Booked! Ticket " + ticket + ", seat " + seat);
    }

    Result cancel(const std::string& ticket_) {
        std::string ticket = util::upper(util::trim(ticket_));
        Passenger* p = passengers.find(ticket);
        if (!p) return fail("Ticket not found");
        Flight* f = flights.find(p->getFlight());
        if (p->getStatus() == "Boarded") return fail("Passenger has already boarded");
        if (!f->isOpenForBooking()) return fail("Cannot cancel: flight is " + f->getStatus());
        remember("Cancel " + ticket);
        std::string message = "Ticket " + ticket + " cancelled";
        checkin.remove(ticket);
        if (f->manifest.remove(p)) {
            std::string freed = p->getSeat();
            Passenger* next;
            if (f->waitlist.dequeue(next)) {          // promote first person waiting
                next->setSeat(freed);
                next->setStatus("Booked");
                f->manifest.push_back(next);
                message += ". " + next->getName() + " moved from waiting list to seat " + freed;
            }
        } else {
            f->waitlist.remove(p);
        }
        destroyPassenger(p);
        save();
        return good(message);
    }

    // ---------------- Check-in counter (QUEUE) ----------------
    Result joinCheckin(const std::string& ticket_) {
        std::string ticket = util::upper(util::trim(ticket_));
        Passenger* p = passengers.find(ticket);
        if (!p) return fail("Ticket not found");
        if (p->getStatus() == "Waitlist") return fail("Waiting-list passengers cannot check in");
        if (p->getStatus() == "Boarded") return fail("Already checked in");
        if (!flights.find(p->getFlight())->isOpenForBooking()) return fail("Check-in is closed for this flight");
        if (checkin.contains(ticket)) return fail("Already standing in the queue");
        remember("Queue " + ticket + " for check-in");
        checkin.enqueue(ticket);
        save();
        return good(p->getName() + " joined the queue at position " + util::toStr(checkin.size()));
    }

    Result processCheckin() {
        if (checkin.empty()) return fail("The check-in queue is empty");
        remember("Check in next passenger");
        std::string ticket;
        checkin.dequeue(ticket);
        Passenger* p = passengers.find(ticket);
        p->setStatus("Boarded");
        save();
        return good(p->getName() + " checked in. Seat " + p->getSeat() + " on " + p->getFlight());
    }

    // ---------------- Runway control (PRIORITY QUEUE / MIN HEAP) ----------------
    Result requestRunway(const std::string& number_, const std::string& op, const std::string& priority_) {
        Flight* f = flights.find(util::upper(util::trim(number_)));
        if (!f) return fail("Flight not found");
        if (op != "TAKEOFF" && op != "LANDING") return fail("Choose takeoff or landing");
        if (priority_ != "1" && priority_ != "2" && priority_ != "3") return fail("Priority must be 1, 2 or 3");
        if (!canUseRunway(*f, op))
            return fail(op == "TAKEOFF" ? "Only a Scheduled, Boarding or Delayed flight can take off"
                                        : "Only a Departed (airborne) flight can land");
        for (int i = 0; i < runway.size(); ++i)
            if (runway.at(i).flight == f->getNumber()) return fail("Flight is already waiting for the runway");
        remember("Runway request " + f->getNumber());
        RunwayRequest r;
        r.priority = priority_[0] - '0';
        r.order = runwayOrder++;
        r.flight = f->getNumber();
        r.op = op;
        runway.push(r);
        save();
        return good(f->getNumber() + " added to the runway priority queue");
    }

    Result clearRunway() {
        if (runway.empty()) return fail("No aircraft is waiting");
        remember("Clear runway");
        RunwayRequest r;
        runway.pop(r);
        Flight* f = flights.find(r.flight);
        f->setStatus(r.op == "TAKEOFF" ? "Departed" : "Landed");
        leaveCheckin(r.flight);
        save();
        Result res = good(r.flight + (r.op == "TAKEOFF" ? " cleared for takeoff" : " cleared to land"));
        return res;
    }

    // ---------------- Undo (STACK) ----------------
    Result undo() {
        Snapshot s;
        if (!undoStack.pop(s)) return fail("Nothing to undo");
        load(s.data);
        save();
        return good("Undone: " + s.label);
    }

    Result reset() {
        Snapshot before;
        before.label = "Reset demo data";
        before.data = serialize();
        clearAll();
        seed();                        // seed() clears the history
        undoStack.push(before);
        save();
        return good("Demo data restored");
    }

    // ---------------- Send everything to the frontend ----------------
    std::string stateJson(const std::string& sortBy) const {
        Json j;
        j.obj();

        j.key("airports").arr();
        for (int i = 0; i < airportCount; ++i) {
            const Airport& a = airports[i];
            j.obj().kv("code", a.getCode()).kv("name", a.getName()).kv("city", a.getCity())
                .kv("country", a.getCountry()).kv("lat", a.getLat()).kv("lon", a.getLon()).endObj();
        }
        j.endArr();

        j.key("routes").arr();
        for (int i = 0; i < airportCount; ++i)
            for (LinkedList<Edge>::Node* e = graph.neighbours(i).begin(); e; e = e->next)
                if (i < e->data.to)
                    j.obj().kv("from", airports[i].getCode()).kv("to", airports[e->data.to].getCode())
                        .kv("km", std::floor(e->data.km + 0.5)).endObj();
        j.endArr();

        // Flights: AVL in-order traversal (sorted by number), then optional merge sort
        Flight** list = flightArray();
        if (sortBy == "time") mergeSort(list, flights.size(), ByTime());
        if (sortBy == "fare") mergeSort(list, flights.size(), ByFare(this));
        j.key("flights").arr();
        for (int i = 0; i < flights.size(); ++i) {
            const Flight& f = *list[i];
            j.obj().kv("number", f.getNumber()).kv("from", f.getFrom()).kv("to", f.getTo())
                .kv("time", f.getTime()).kv("gate", f.getGate()).kv("status", f.getStatus())
                .kv("type", f.type()).kv("capacity", f.getCapacity()).kv("booked", f.manifest.size())
                .kv("waiting", f.waitlist.size()).kv("km", std::floor(flightKm(f) + 0.5))
                .kv("fare", std::floor(f.fare(flightKm(f)) + 0.5)).endObj();
        }
        j.endArr();

        j.key("passengers").arr();
        for (int i = 0; i < flights.size(); ++i) {
            for (LinkedList<Passenger*>::Node* n = list[i]->manifest.begin(); n; n = n->next) passengerJson(j, *n->data);
            for (Queue<Passenger*>::Node* n = list[i]->waitlist.front(); n; n = n->next) passengerJson(j, *n->data);
        }
        j.endArr();
        delete[] list;

        j.key("checkin").arr();
        for (Queue<std::string>::Node* n = checkin.front(); n; n = n->next) j.val(n->data);
        j.endArr();

        // Heap array exactly as stored (for the visualizer)
        j.key("heap").arr();
        for (int i = 0; i < runway.size(); ++i) requestJson(j, runway.at(i));
        j.endArr();
        // Same requests in the order they will be served
        j.key("runway").arr();
        {
            MinHeap<RunwayRequest> copy;
            for (int i = 0; i < runway.size(); ++i) copy.push(runway.at(i));
            RunwayRequest r;
            while (copy.pop(r)) requestJson(j, r);
        }
        j.endArr();

        j.key("undo").arr();
        for (Stack<Snapshot>::Node* n = undoStack.top(); n; n = n->next) j.val(n->data.label);
        j.endArr();

        j.key("tree");
        treeJson(j, flights.getRoot());
        j.kv("treeHeight", flights.height());

        j.key("hash").arr();
        for (int i = 0; i < passengers.buckets_(); ++i) {
            j.arr();
            for (HashTable<Passenger*>::Node* n = passengers.bucket(i); n; n = n->next) j.val(n->key);
            j.endArr();
        }
        j.endArr();

        j.endObj();
        return j.str();
    }

    // Hash table lookup, used by the ticket search box
    std::string findTicket(const std::string& ticket) const {
        Passenger* p = passengers.find(util::upper(util::trim(ticket)));
        Json j;
        j.obj();
        if (!p) j.kv("ok", false).kv("message", "Ticket not found");
        else {
            j.kv("ok", true).key("passenger");
            passengerJson(j, *p);
        }
        j.endObj();
        return j.str();
    }

private:
    Airport airports[MAX_AIRPORTS];
    int airportCount;
    Graph graph;                       // routes
    AVLTree<Flight*> flights;          // flights by number
    HashTable<Passenger*> passengers;  // passengers by ticket
    Queue<std::string> checkin;        // check-in line
    MinHeap<RunwayRequest> runway;     // runway priority queue
    int nextTicket;
    int runwayOrder;
    Stack<Snapshot> undoStack;         // undo history
    std::string dataFile;

    struct ByTime {
        bool operator()(Flight* a, Flight* b) const { return a->getTime() < b->getTime(); }
    };
    struct ByFare {
        const AirportSystem* s;
        ByFare(const AirportSystem* s_) : s(s_) {}
        bool operator()(Flight* a, Flight* b) const { return a->fare(s->flightKm(*a)) < b->fare(s->flightKm(*b)); }
    };

    static Result good(const std::string& m) { return Result(true, m); }
    static Result fail(const std::string& m) { return Result(false, m); }

    static bool isStatus(const std::string& s) {
        return s == "Scheduled" || s == "Boarding" || s == "Delayed" || s == "Departed" || s == "Landed" || s == "Cancelled";
    }
    static bool canUseRunway(const Flight& f, const std::string& op) {
        return op == "TAKEOFF" ? f.isOpenForBooking() : f.getStatus() == "Departed";
    }
    int indexOf(const std::string& code) const {
        for (int i = 0; i < airportCount; ++i)
            if (airports[i].getCode() == code) return i;
        return -1;
    }
    // Haversine formula: distance between two points on the globe in km
    double distance(int a, int b) const {
        const double rad = 3.14159265358979323846 / 180.0;
        double dLat = (airports[b].getLat() - airports[a].getLat()) * rad;
        double dLon = (airports[b].getLon() - airports[a].getLon()) * rad;
        double h = std::sin(dLat / 2) * std::sin(dLat / 2) +
                   std::cos(airports[a].getLat() * rad) * std::cos(airports[b].getLat() * rad) *
                   std::sin(dLon / 2) * std::sin(dLon / 2);
        return 6371.0 * 2 * std::asin(std::sqrt(h));
    }
    double flightKm(const Flight& f) const { return distance(indexOf(f.getFrom()), indexOf(f.getTo())); }

    Flight* makeFlight(const std::string& n, const std::string& from, const std::string& to, const std::string& time,
                       const std::string& gate, int cap, const std::string& status) const {
        if (airports[indexOf(from)].getCountry() == airports[indexOf(to)].getCountry())
            return new DomesticFlight(n, from, to, time, gate, cap, status);
        return new InternationalFlight(n, from, to, time, gate, cap, status);
    }
    Flight** flightArray() const {
        Flight** list = new Flight*[flights.size() + 1];
        flights.toArray(list);
        return list;
    }
    static bool hasPassport(const Flight& f, const std::string& passport) {
        for (LinkedList<Passenger*>::Node* n = f.manifest.begin(); n; n = n->next)
            if (n->data->getPassport() == passport) return true;
        for (Queue<Passenger*>::Node* n = f.waitlist.front(); n; n = n->next)
            if (n->data->getPassport() == passport) return true;
        return false;
    }
    void destroyPassenger(Passenger* p) {
        checkin.remove(p->getTicket());
        passengers.remove(p->getTicket());
        delete p;
    }
    void leaveCheckin(const std::string& flight) {
        Queue<std::string>::Node* n = checkin.front();
        while (n) {
            std::string ticket = n->data;
            n = n->next;                                   // move first, then remove
            if (passengers.find(ticket)->getFlight() == flight) checkin.remove(ticket);
        }
    }
    void dropRunway(const std::string& flight) {
        for (int i = 0; i < runway.size(); ++i)
            if (runway.at(i).flight == flight) { runway.removeAt(i); return; }
    }

    static void passengerJson(Json& j, const Passenger& p) {
        j.obj().kv("ticket", p.getTicket()).kv("name", p.getName()).kv("passport", p.getPassport())
            .kv("flight", p.getFlight()).kv("seat", p.getSeat()).kv("status", p.getStatus()).endObj();
    }
    static void requestJson(Json& j, const RunwayRequest& r) {
        j.obj().kv("flight", r.flight).kv("op", r.op).kv("priority", r.priority).endObj();
    }
    static void treeJson(Json& j, AVLTree<Flight*>::Node* n) {
        if (!n) { j.null(); return; }
        j.obj().kv("key", n->key).kv("height", n->height);
        j.key("left");
        treeJson(j, n->left);
        j.key("right");
        treeJson(j, n->right);
        j.endObj();
    }

    // ---------------- File handling ----------------
    std::string serialize() const {
        std::ostringstream o;
        o.precision(10);
        o << "N|" << nextTicket << '\n';
        for (int i = 0; i < airportCount; ++i) {
            const Airport& a = airports[i];
            o << "A|" << a.getCode() << '|' << a.getName() << '|' << a.getCity() << '|' << a.getCountry()
              << '|' << a.getLat() << '|' << a.getLon() << '\n';
        }
        for (int i = 0; i < airportCount; ++i)
            for (LinkedList<Edge>::Node* e = graph.neighbours(i).begin(); e; e = e->next)
                if (i < e->data.to) o << "R|" << airports[i].getCode() << '|' << airports[e->data.to].getCode() << '\n';
        saveFlights(o, flights.getRoot());
        for (Queue<std::string>::Node* n = checkin.front(); n; n = n->next) o << "Q|" << n->data << '\n';
        for (int i = 0; i < runway.size(); ++i) {
            const RunwayRequest& r = runway.at(i);
            o << "Y|" << r.flight << '|' << r.op << '|' << r.priority << '|' << r.order << '\n';
        }
        return o.str();
    }
    // Pre-order traversal, so reloading rebuilds the same tree shape
    void saveFlights(std::ostringstream& o, AVLTree<Flight*>::Node* n) const {
        if (!n) return;
        const Flight& f = *n->value;
        o << "F|" << f.getNumber() << '|' << f.getFrom() << '|' << f.getTo() << '|' << f.getTime() << '|'
          << f.getGate() << '|' << f.getCapacity() << '|' << f.getStatus() << '\n';
        for (LinkedList<Passenger*>::Node* p = f.manifest.begin(); p; p = p->next) savePassenger(o, *p->data);
        for (Queue<Passenger*>::Node* p = f.waitlist.front(); p; p = p->next) savePassenger(o, *p->data);
        saveFlights(o, n->left);
        saveFlights(o, n->right);
    }
    static void savePassenger(std::ostringstream& o, const Passenger& p) {
        o << "P|" << p.getTicket() << '|' << p.getName() << '|' << p.getPassport() << '|' << p.getFlight() << '|'
          << p.getSeat() << '|' << p.getStatus() << '\n';
    }
    void save() const {
        std::string temp = dataFile + ".tmp";
        {
            std::ofstream out(temp.c_str(), std::ios::binary);
            if (!out) return;
            out << serialize();
        }
        std::remove(dataFile.c_str());
        std::rename(temp.c_str(), dataFile.c_str());
    }
    void clearAll() {
        Flight** list = flightArray();
        for (int i = 0; i < flights.size(); ++i) {
            for (LinkedList<Passenger*>::Node* n = list[i]->manifest.begin(); n; n = n->next) delete n->data;
            Passenger* p;
            while (list[i]->waitlist.dequeue(p)) delete p;
            delete list[i];
        }
        delete[] list;
        flights.clear();
        passengers.clear();
        checkin.clear();
        runway.clear();
        graph.clear();
        airportCount = 0;
        nextTicket = 1001;
        runwayOrder = 1;
    }
    // Lines are trusted only after checking, so a damaged file cannot crash the program
    void load(const std::string& text) {
        clearAll();
        std::istringstream in(text);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
            std::string part[8];
            int n = 0;
            std::istringstream ls(line);
            while (n < 8 && std::getline(ls, part[n], '|')) ++n;
            const std::string& kind = part[0];
            if (kind == "N") nextTicket = std::atoi(part[1].c_str());
            else if (kind == "A" && airportCount < MAX_AIRPORTS && indexOf(part[1]) < 0) {
                airports[airportCount++] = Airport(part[1], part[2], part[3], part[4],
                                                   std::atof(part[5].c_str()), std::atof(part[6].c_str()));
                graph.setVertexCount(airportCount);
            } else if (kind == "R") {
                int a = indexOf(part[1]), b = indexOf(part[2]);
                if (a >= 0 && b >= 0) graph.addEdge(a, b, distance(a, b));
            } else if (kind == "F" && indexOf(part[2]) >= 0 && indexOf(part[3]) >= 0 && !flights.find(part[1])) {
                flights.insert(part[1], makeFlight(part[1], part[2], part[3], part[4], part[5],
                                                   std::atoi(part[6].c_str()), part[7]));
            } else if (kind == "P") {
                Flight* f = flights.find(part[4]);
                if (!f || passengers.find(part[1])) continue;
                // An empty seat leaves part[5] blank, status is part[6]
                Passenger* p = new Passenger(part[1], part[2], part[3], part[4], part[5], part[6]);
                passengers.insert(part[1], p);
                if (part[6] == "Waitlist") f->waitlist.enqueue(p);
                else f->manifest.push_back(p);
            } else if (kind == "Q") {
                if (passengers.find(part[1])) checkin.enqueue(part[1]);
            } else if (kind == "Y" && flights.find(part[1])) {
                RunwayRequest r;
                r.flight = part[1];
                r.op = part[2];
                r.priority = std::atoi(part[3].c_str());
                r.order = std::atoi(part[4].c_str());
                if (r.order >= runwayOrder) runwayOrder = r.order + 1;
                runway.push(r);
            }
        }
    }
    void remember(const std::string& label) {
        Snapshot s;
        s.label = label;
        s.data = serialize();
        undoStack.push(s);
    }

    // ---------------- Demo data ----------------
    void seed() {
        static const char* text =
            "N|1001\n"
            "A|KHI|Jinnah International|Karachi|Pakistan|24.90|67.16\n"
            "A|LHE|Allama Iqbal International|Lahore|Pakistan|31.52|74.40\n"
            "A|ISB|Islamabad International|Islamabad|Pakistan|33.55|72.83\n"
            "A|PEW|Bacha Khan International|Peshawar|Pakistan|33.99|71.51\n"
            "A|UET|Quetta International|Quetta|Pakistan|30.25|66.94\n"
            "A|MUX|Multan International|Multan|Pakistan|30.20|71.42\n"
            "A|GWD|Gwadar International|Gwadar|Pakistan|25.23|62.33\n"
            "A|DXB|Dubai International|Dubai|UAE|25.25|55.36\n"
            "A|DOH|Hamad International|Doha|Qatar|25.27|51.61\n"
            "A|JED|King Abdulaziz International|Jeddah|Saudi Arabia|21.68|39.16\n"
            "A|IST|Istanbul Airport|Istanbul|Turkey|41.26|28.74\n"
            "A|LHR|Heathrow Airport|London|United Kingdom|51.47|-0.45\n"
            "A|JFK|John F. Kennedy International|New York|USA|40.64|-73.78\n"
            "A|BKK|Suvarnabhumi Airport|Bangkok|Thailand|13.69|100.75\n"
            "A|KUL|Kuala Lumpur International|Kuala Lumpur|Malaysia|2.75|101.71\n"
            "A|PEK|Beijing Capital International|Beijing|China|40.08|116.58\n"
            "R|KHI|LHE\nR|KHI|ISB\nR|KHI|UET\nR|KHI|GWD\nR|KHI|MUX\nR|KHI|DXB\nR|LHE|ISB\nR|ISB|PEW\nR|LHE|MUX\n"
            "R|UET|ISB\nR|LHE|DXB\nR|ISB|DOH\nR|ISB|PEK\nR|KHI|BKK\nR|BKK|KUL\nR|DXB|LHR\nR|DXB|JED\nR|DOH|LHR\n"
            "R|DOH|JFK\nR|LHR|JFK\nR|IST|LHR\nR|ISB|IST\nR|PEK|BKK\nR|PEW|DXB\nR|LHE|BKK\nR|KHI|JED\n"
            "F|PK-301|KHI|LHE|09:30|A2|30|Scheduled\n"
            "F|PK-205|ISB|DXB|11:15|B1|30|Departed\n"
            "F|EK-615|DXB|LHR|02:40|C4|36|Departed\n"
            "F|QR-633|ISB|DOH|03:55|B3|30|Scheduled\n"
            "F|PK-785|ISB|IST|13:05|B2|30|Departed\n"
            "F|TG-508|KHI|BKK|23:45|D1|30|Departed\n"
            "F|QR-701|DOH|JFK|08:10|C1|36|Departed\n"
            "F|PK-852|ISB|PEK|18:20|A5|30|Departed\n"
            "F|PK-370|KHI|ISB|17:00|A1|6|Boarding\n"
            "F|PK-501|KHI|GWD|07:45|A4|18|Delayed\n"
            "F|SV-701|KHI|JED|21:10|D3|30|Scheduled\n"
            "F|PK-601|LHE|MUX|15:30|A3|24|Scheduled\n";
        load(text);
        // Sample passengers (PK-370 is small so the waiting list can be shown)
        const char* people[][3] = {
            {"PK-301", "Ayesha Khan", "AB1234567"}, {"PK-301", "Bilal Ahmed", "CD2345678"},
            {"PK-301", "Hamza Ali", "EF3456789"},   {"PK-370", "Sana Tariq", "GH4567890"},
            {"PK-370", "Usman Raza", "IJ5678901"},  {"PK-370", "Mariam Noor", "KL6789012"},
            {"PK-370", "Zain Malik", "MN7890123"},  {"PK-370", "Hira Shah", "OP8901234"},
            {"PK-370", "Fahad Iqbal", "QR9012345"}, {"PK-370", "Noor Fatima", "ST0123456"},
            {"QR-633", "Imran Qureshi", "UV1122334"}};
        for (int i = 0; i < 11; ++i) book(people[i][0], people[i][1], people[i][2], "");
        joinCheckin("TK1001");
        joinCheckin("TK1004");
        joinCheckin("TK1002");
        requestRunway("PK-301", "TAKEOFF", "3");
        requestRunway("EK-615", "LANDING", "2");
        requestRunway("PK-370", "TAKEOFF", "3");
        requestRunway("PK-205", "LANDING", "1");
        undoStack.clear();
    }
};


// ==================================================================
//   WEB SERVER
// ==================================================================
// Minimal HTTP server using plain sockets (Windows, Linux and macOS).
// It serves the web/ folder and answers the /api/ requests of the frontend.

#ifdef _WIN32
  #include <winsock2.h>
  typedef int socklen_type;
  #define CLOSE_SOCKET closesocket
#else
  #include <sys/socket.h>
  #include <sys/select.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <unistd.h>
  #include <csignal>
  typedef int SOCKET;
  typedef socklen_t socklen_type;
  #define INVALID_SOCKET (-1)
  #define CLOSE_SOCKET close
#endif


struct Request {
    std::string method, path, query, body, host, origin;
};
struct Response {
    int code;
    std::string type, body;
    Response() : code(200), type("application/json") {}
};

typedef Response (*Handler)(const Request&);

// Read "a=1&b=2" style parameters
inline std::string urlDecode(const std::string& s) {
    std::string out;
    for (std::string::size_type i = 0; i < s.size(); ++i) {
        if (s[i] == '+') out += ' ';
        else if (s[i] == '%' && i + 2 < s.size()) {
            out += (char)std::strtol(s.substr(i + 1, 2).c_str(), 0, 16);
            i += 2;
        } else out += s[i];
    }
    return out;
}
inline std::string param(const std::string& data, const std::string& name) {
    std::istringstream in(data);
    std::string pair;
    while (std::getline(in, pair, '&')) {
        std::string::size_type eq = pair.find('=');
        if (eq != std::string::npos && urlDecode(pair.substr(0, eq)) == name)
            return urlDecode(pair.substr(eq + 1));
    }
    return "";
}

class HttpServer {
public:
    explicit HttpServer(Handler h) : handler(h), listener(INVALID_SOCKET), port(0) {}

    // Try preferred port, then the next few
    int start(int preferred) {
#ifdef _WIN32
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return 0;
#else
        std::signal(SIGPIPE, SIG_IGN);
#endif
        for (int p = preferred; p < preferred + 15; ++p) {
            SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
            if (s == INVALID_SOCKET) return 0;
#ifndef _WIN32
            int yes = 1;
            setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
#endif
            sockaddr_in addr;
            std::memset(&addr, 0, sizeof(addr));
            addr.sin_family = AF_INET;
            addr.sin_addr.s_addr = inet_addr("127.0.0.1");     // this computer only
            addr.sin_port = htons((unsigned short)p);
            if (bind(s, (sockaddr*)&addr, sizeof(addr)) == 0 && listen(s, 32) == 0) {
                listener = s;
                port = p;
                return p;
            }
            CLOSE_SOCKET(s);
        }
        return 0;
    }

    // Single-threaded loop using select(), so an idle browser connection never blocks others
    void run() {
        const int MAXC = 48;
        struct Client { SOCKET s; std::string data; std::time_t since; } c[MAXC];
        for (int i = 0; i < MAXC; ++i) c[i].s = INVALID_SOCKET;
        while (true) {
            fd_set reads;
            FD_ZERO(&reads);
            FD_SET(listener, &reads);
            SOCKET highest = listener;
            for (int i = 0; i < MAXC; ++i)
                if (c[i].s != INVALID_SOCKET) {
                    FD_SET(c[i].s, &reads);
                    if (c[i].s > highest) highest = c[i].s;
                }
            timeval tv;
            tv.tv_sec = 1;
            tv.tv_usec = 0;
            if (select((int)highest + 1, &reads, 0, 0, &tv) < 0) continue;
            std::time_t now = std::time(0);

            for (int i = 0; i < MAXC; ++i) {
                if (c[i].s == INVALID_SOCKET) continue;
                if (FD_ISSET(c[i].s, &reads)) {
                    char buf[4096];
                    int got = (int)recv(c[i].s, buf, sizeof(buf), 0);
                    if (got <= 0) { drop(c[i].s); c[i].data.clear(); continue; }
                    c[i].data.append(buf, got);
                    Request req;
                    int state = parse(c[i].data, req);
                    if (state == 0) continue;                    // wait for the rest
                    if (state == 1) reply(c[i].s, handle(req));
                    drop(c[i].s);
                    c[i].data.clear();
                } else if (now - c[i].since > 10) {
                    drop(c[i].s);
                    c[i].data.clear();
                }
            }

            if (FD_ISSET(listener, &reads)) {
                SOCKET s = accept(listener, 0, 0);
                if (s == INVALID_SOCKET) continue;
                int slot = -1;
                for (int i = 0; i < MAXC; ++i)
                    if (c[i].s == INVALID_SOCKET) { slot = i; break; }
                if (slot < 0) { CLOSE_SOCKET(s); continue; }
                c[slot].s = s;
                c[slot].since = now;
            }
        }
    }

private:
    Handler handler;
    SOCKET listener;
    int port;

    static void drop(SOCKET& s) { CLOSE_SOCKET(s); s = INVALID_SOCKET; }

    // 1 = complete request, 0 = need more data, -1 = bad request
    static int parse(const std::string& data, Request& r) {
        if (data.size() > 65536) return -1;
        std::string::size_type end = data.find("\r\n\r\n");
        if (end == std::string::npos) return 0;
        std::istringstream head(data.substr(0, end));
        std::string target, line;
        head >> r.method >> target;
        std::getline(head, line);
        long length = 0;
        while (std::getline(head, line)) {
            std::string::size_type colon = line.find(':');
            if (colon == std::string::npos) continue;
            std::string name = util::upper(line.substr(0, colon));
            std::string value = util::trim(line.substr(colon + 1));
            if (name == "CONTENT-LENGTH") length = std::atol(value.c_str());
            else if (name == "HOST") r.host = value;
            else if (name == "ORIGIN") r.origin = value;
        }
        if (length < 0 || length > 32768) return -1;
        if (data.size() < end + 4 + (std::string::size_type)length) return 0;
        r.body = data.substr(end + 4, length);
        std::string::size_type q = target.find('?');
        r.path = target.substr(0, q);
        if (q != std::string::npos) r.query = target.substr(q + 1);
        return 1;
    }

    Response handle(const Request& r) const {
        // Only accept requests made to this local server (blocks other websites)
        std::string p = util::toStr(port);
        bool hostOk = r.host == "127.0.0.1:" + p || r.host == "localhost:" + p;
        bool originOk = r.origin.empty() || r.origin == "http://" + r.host;
        if (!hostOk || !originOk) {
            Response res;
            res.code = 403;
            res.body = "{\"ok\":false,\"message\":\"Forbidden\"}";
            return res;
        }
        return handler(r);
    }

    static void reply(SOCKET s, const Response& r) {
        std::ostringstream o;
        o << "HTTP/1.1 " << r.code << (r.code == 200 ? " OK" : " Error") << "\r\n"
          << "Content-Type: " << r.type << "\r\n"
          << "Content-Length: " << r.body.size() << "\r\n"
          << "Cache-Control: no-store\r\nX-Content-Type-Options: nosniff\r\nConnection: close\r\n\r\n"
          << r.body;
        std::string all = o.str();
        std::string::size_type sent = 0;
        while (sent < all.size()) {
            int n = (int)send(s, all.c_str() + sent, (int)(all.size() - sent), 0);
            if (n <= 0) break;
            sent += n;
        }
    }
};


// ==================================================================
//   MAIN PROGRAM
// ==================================================================

static AirportSystem* app = 0;
static std::string root;        // project folder

static bool exists(const std::string& path) {
    std::ifstream in(path.c_str());
    return in.good();
}

static std::string resultJson(const Result& r) {
    Json j;
    j.obj().kv("ok", r.ok).kv("message", r.message).endObj();
    return j.str();
}

// The whole frontend is one file: index.html
static Response serveFile(const std::string& path) {
    Response res;
    std::ifstream in;
    if (path == "/" || path == "/index.html") in.open((root + "index.html").c_str(), std::ios::binary);
    if (!in.is_open()) {
        res.code = 404;
        res.type = "text/plain";
        res.body = "Not found";
        return res;
    }
    std::ostringstream all;
    all << in.rdbuf();
    res.body = all.str();
    res.type = "text/html; charset=utf-8";
    return res;
}

// Connects each URL to a function of the AirportSystem class
static Response route(const Request& r) {
    Response res;
    const std::string& p = r.path;
    if (p.compare(0, 5, "/api/") != 0) return serveFile(p);

    if (r.method == "GET") {
        if (p == "/api/state") res.body = app->stateJson(param(r.query, "sort"));
        else if (p == "/api/route") res.body = app->findRoute(param(r.query, "from"), param(r.query, "to"), param(r.query, "mode"));
        else if (p == "/api/ticket") res.body = app->findTicket(param(r.query, "id"));
        else { res.code = 404; res.body = resultJson(Result(false, "Unknown request")); }
        return res;
    }

    const std::string& b = r.body;
    Result out(false, "Unknown request");
    if (p == "/api/airport/add")
        out = app->addAirport(param(b, "code"), param(b, "name"), param(b, "city"), param(b, "country"), param(b, "lat"), param(b, "lon"));
    else if (p == "/api/airport/remove") out = app->removeAirport(param(b, "code"));
    else if (p == "/api/route/add") out = app->addRoute(param(b, "from"), param(b, "to"));
    else if (p == "/api/route/remove") out = app->removeRoute(param(b, "from"), param(b, "to"));
    else if (p == "/api/flight/add")
        out = app->addFlight(param(b, "number"), param(b, "from"), param(b, "to"), param(b, "time"), param(b, "gate"), param(b, "capacity"));
    else if (p == "/api/flight/delete") out = app->deleteFlight(param(b, "number"));
    else if (p == "/api/flight/status") out = app->setStatus(param(b, "number"), param(b, "status"));
    else if (p == "/api/book") out = app->book(param(b, "flight"), param(b, "name"), param(b, "passport"), param(b, "seat"));
    else if (p == "/api/cancel") out = app->cancel(param(b, "ticket"));
    else if (p == "/api/checkin/join") out = app->joinCheckin(param(b, "ticket"));
    else if (p == "/api/checkin/next") out = app->processCheckin();
    else if (p == "/api/runway/request") out = app->requestRunway(param(b, "flight"), param(b, "op"), param(b, "priority"));
    else if (p == "/api/runway/clear") out = app->clearRunway();
    else if (p == "/api/undo") out = app->undo();
    else if (p == "/api/reset") out = app->reset();
    res.body = resultJson(out);
    return res;
}

int main(int argc, char** argv) {
    // Look for index.html in the current folder, then next to the program
    std::string self = argv[0];
    std::string::size_type slash = self.find_last_of("/\\");
    if (!exists("index.html") && slash != std::string::npos) root = self.substr(0, slash + 1);
    if (!exists(root + "index.html")) {
        std::cout << "index.html not found. Keep it in the same folder as this program.\n";
        std::cin.get();
        return 1;
    }

    AirportSystem system(root + "airport_data.txt");
    app = &system;

    HttpServer server(route);
    int port = server.start(argc > 1 ? std::atoi(argv[1]) : 8080);
    if (!port) {
        std::cout << "Could not start the server (ports busy).\n";
        std::cin.get();
        return 1;
    }
    std::string url = "http://127.0.0.1:" + util::toStr(port);
    std::cout << "\n  AIRPORT AND FLIGHT MANAGEMENT SYSTEM\n"
              << "  Laraib Fatima (2502462) | Syed Jawad (2502464)\n\n"
              << "  Server running at " << url << "\n"
              << "  Keep this window open. Press Ctrl+C to stop.\n" << std::endl;
#ifdef _WIN32
    if (!std::getenv("NO_BROWSER")) std::system(("start \"\" " + url).c_str());
#endif
    server.run();
    return 0;
}
