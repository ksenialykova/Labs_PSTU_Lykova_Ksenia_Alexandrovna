#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next = nullptr;
};

struct Queue {
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;

    void pop(int data) {
        Node* temp = new Node; temp->data = data;
        if (head == nullptr) {
            head = temp; tail = head;
        }
        else {
            temp->next = head;
            head = temp;
        }
    }

    void del() {
        Node* temp = head;
        if (head == nullptr) return;
        else if (head->next == nullptr) {
            delete head; head = nullptr; return;
        }
        while (temp->next != tail && temp->next != nullptr) temp = temp->next;
        temp->next = nullptr;
        delete tail; tail = temp;
    }

    void delall() {
        while (head != nullptr) del();
    }

    void show() {
        Node* temp = head;
        cout << "Start -> ";
        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "end" << endl;
    }
};

int main() {
    int n; cin >> n;
    Queue s;
    for (int i = 0; i < n; ++i) {
        int t; cin >> t;
        s.pop(t);
    }
    s.show();
    s.del();
    s.show();
    s.delall();
    return 0;
}