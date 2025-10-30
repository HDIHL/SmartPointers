#include <iostream>
#include <memory> //для shared_ptr

using namespace std;


struct Node {
    int data;                   
    shared_ptr<Node> next;      //указатель на следующий узел
    shared_ptr<Node> prev;      //указатель на предыдущий узел

    Node(int value) : data(value), next(nullptr), prev(nullptr) {}
};


class DoubleLinkedList {
private:
    shared_ptr<Node> head; //первый элемент списка
    shared_ptr<Node> tail; //последний элемент списка

public:
    DoubleLinkedList() : head(nullptr), tail(nullptr) {}

	void push_back(int value) {         //добавление в конец списка
        shared_ptr<Node> newNode = make_shared<Node>(value);
        if (!head) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

	void push_front(int value) {           //добавление в начало списка
        shared_ptr<Node> newNode = make_shared<Node>(value);
        if (!head) {
            head = tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
    }

	void pop_front() {            //удаление первого элемента
        if (!head) return;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
    }

	void pop_back() {              //удаление последнего элемента
        if (!tail) return;
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
    }

	void print_forward() const {      //вывод списка с начала до конца
        shared_ptr<Node> current = head;
        while (current) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

	void print_backward() const {           //вывод списка с конца до начала
        shared_ptr<Node> current = tail;
        while (current) {
            cout << current->data << " ";
            current = current->prev;
        }
        cout << endl;
    }

    bool empty() const {
        return head == nullptr;
    }
};


int main() {

    DoubleLinkedList list;

    list.push_back(5);
    list.push_back(10);
    list.push_back(15);

    cout << "list from start to end: ";
    list.print_forward();

    cout << "list from end to start: ";
    list.print_backward();

    list.push_front(5);
    cout << "after adding 5 to the front: ";
    list.print_forward();

    list.pop_front();
    cout << "after removing first element: ";
    list.print_forward();

    list.pop_back();
    cout << "after removing last element: ";
    list.print_forward();

    return 0;
}

