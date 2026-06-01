#pragma once
#include <iostream>

template <typename T>
class List {
private:
    struct Node {
        T data;
        Node* next;
        Node* prev;
        Node(const T& val);
    };

    Node* head;
    Node* tail;
    size_t sz;

public:
    class Iterator {
    private:
        Node* current;
    public:
        Iterator(Node* node);
        T& operator*();
        Iterator& operator++();
        bool operator!=(const Iterator& other) const;
        Node* getNode();
    };

    Iterator begin();
    Iterator end();

    List();
    ~List();

    List(const List& other);
    List(List&& other) noexcept;
    List& operator=(const List& other);
    List& operator=(List&& other) noexcept;

    void push_back(const T& val);
    void clear();
    void erase(Iterator it);
    void sort();
};

#include "List.inl"