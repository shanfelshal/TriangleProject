#include "MyException.h"

template <typename T>
List<T>::Node::Node(const T& val) : data(val), next(nullptr), prev(nullptr) {}

template <typename T>
List<T>::Iterator::Iterator(Node* node) : current(node) {}

template <typename T>
T& List<T>::Iterator::operator*() { return current->data; }

template <typename T>
typename List<T>::Iterator& List<T>::Iterator::operator++() {
    if (current) current = current->next;
    return *this;
}

template <typename T>
bool List<T>::Iterator::operator!=(const Iterator& other) const {
    return current != other.current; 
}

template <typename T>
typename List<T>::Node* List<T>::Iterator::getNode() {
    return current; 
}

template <typename T>
typename List<T>::Iterator List<T>::begin() {
    return Iterator(head); 
}

template <typename T>
typename List<T>::Iterator List<T>::end() {
    return Iterator(nullptr); 
}

template <typename T>
List<T>::List() : head(nullptr), tail(nullptr), sz(0) {}

template <typename T>
List<T>::~List() {
    clear(); 
}

template <typename T>
List<T>::List(const List& other) : head(nullptr), tail(nullptr), sz(0) {
    std::cout << "[Спрацював конструктор копіювання]\n";
    for (Node* curr = other.head; curr != nullptr; curr = curr->next) {
        push_back(curr->data);
    }
}

template <typename T>
List<T>::List(List&& other) noexcept : head(other.head), tail(other.tail), sz(other.sz) {
    std::cout << "[Спрацював constructor переміщення]\n";
    other.head = other.tail = nullptr;
    other.sz = 0;
}

template <typename T>
List<T>& List<T>::operator=(const List& other) {
    std::cout << "[Спрацював оператор присвоєння копіюванням]\n";
    if (this == &other) return *this;
    clear();
    for (Node* curr = other.head; curr != nullptr; curr = curr->next) {
        push_back(curr->data);
    }
    return *this;
}

template <typename T>
List<T>& List<T>::operator=(List&& other) noexcept {
    std::cout << "[Спрацював оператор присвоєння переміщенням]\n";
    if (this == &other) return *this;
    clear();
    head = other.head; tail = other.tail; sz = other.sz;
    other.head = other.tail = nullptr; other.sz = 0;
    return *this;
}

template <typename T>
void List<T>::push_back(const T& val) {
    Node* newNode = new Node(val);
    if (!head) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    sz++;
}

template <typename T>
void List<T>::clear() {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
    sz = 0;
}

template <typename T>
void List<T>::erase(Iterator it) {
    Node* node = it.getNode();
    if (!node) return;
    if (node->prev) node->prev->next = node->next;
    else head = node->next;
    if (node->next) node->next->prev = node->prev;
    else tail = node->prev;
    delete node;
    sz--;
}

template <typename T>
void List<T>::sort() {
    if (!head) return;
    for (Iterator i = begin(); i != end(); ++i) {
        for (Iterator j = begin(); j != end(); ++j) {
            if (*i < *j) {
                std::swap(*i, *j);
            }
        }
    }
}