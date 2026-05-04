#include <iostream>
#include <unordered_map>
using namespace std;

class LRUCache {
public:
    struct Node {
        int key, value;
        Node* prev, * next;
        Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };
    int currentSize, maxCapacity;
    Node* dumHead, * dumTail;
    unordered_map<int, Node*> kn_map;

    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void addToHead(Node* node) {
        node->prev = dumHead;
        node->next = dumHead->next;
        dumHead->next->prev = node;
        dumHead->next = node;
    }

    LRUCache(int capacity) {
        currentSize = 0;
        maxCapacity = capacity;
        dumHead = new Node(0, 0);
        dumTail = new Node(0, 0);
        dumHead->next = dumTail;
        dumTail->prev = dumHead;
    }

    int get(int key) {
        if (!kn_map.count(key)) return -1;
        Node* node = kn_map[key];
        removeNode(node);
        addToHead(node);
        return node->value;
    }

    void put(int key, int value) {
        if (kn_map.count(key)) {
            Node* node = kn_map[key];
            removeNode(node);
            node->value = value;
            addToHead(node);
        } else {
            Node* node = new Node(key, value);
            kn_map[key] = node;
            addToHead(node);
            currentSize++;
            if (currentSize > maxCapacity) {
                currentSize--;
                Node* lruNode = dumTail->prev;
                kn_map.erase(lruNode->key);
                removeNode(lruNode);
                delete lruNode;
            }
        }
    }
};

int main(int argc, const char * argv[]) {

}