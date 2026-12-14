#include <iostream>
#include <string>
using namespace std;

struct Node {
    int data;
    Node* next;
};

struct Stack {
    Node* head = nullptr;
    int size = 0;

    void pop(int data) {
        ++size;
        Node* temp = new Node;
        temp->data = data;
        if (head == nullptr) { head = temp; head->next = nullptr; }
        else { temp->next = head; head = temp; }
    }

    void del() {
        if (size > 1) {
            --size;
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        else if (size == 1) {
            delete head;
            head = nullptr;
        }
    }

    void clear() { while (head != nullptr) del(); }

    void show() {
        Node* temp = head;
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    char top() {
        if (head == nullptr) return '\0';
        return head->data;
    }
};

int main() {
    Stack s;
    int n; cin >> n;
    for (int i = 0; i < n; ++i) {
        int tmp; cin >> tmp;
        s.pop(tmp);
    }
    s.show();
    s.del();
    s.show();
    s.clear();
    return 0;
}