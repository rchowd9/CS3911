
#include <iostream>
#include <unordered_map>
class linkedlist;
class node {
    int val;
    node* next;
    node* prev;
public:
    node(int val) {
        this->val = val;
        this->next = nullptr;
        this->prev = nullptr;
    }
    int value() { return val; }
    node* nxt() { return next; }
    friend class linkedlist;
};

class linkedlist {
protected:
    node* head=nullptr;
    node* tail=nullptr;
public:
    void push_front(int val) {
        node* n = new node(val);
        n->next = head; //1
        head = n; //2
        if(head->next!=nullptr)
            head->next->prev = head; //3
        else
        tail = n;
    }
    void pop_back() {
        if (tail == nullptr) return;
        node* tmp = tail;
        if (tail->prev != nullptr) {
            tail->prev->next = nullptr;
            tail = tail->prev;
        }
        else {
            tail = head = nullptr;
        }
        delete tmp;
        
    }
    void remove(node* current) {
        if (current->prev != nullptr && current->next != nullptr) {
            node* prev = current->prev;
            node* next = current->next;
            prev->next = next;
            next->prev = prev;
        }
        else if (current->prev == nullptr) {
            head = head->next;
            if (head != nullptr)
                head->prev = nullptr;
            else tail = nullptr;
        }
        else {
            //current->next=nullptr
            pop_back();
        }

    }

};
class LRU_cache: public linkedlist{
    int size;
    std::unordered_map<int, node* > ht;
public:
    LRU_cache(int sz) :size(sz){

    }
    void insert(int val) {
        //check if val in unoreded_map
        if (ht.find(val) != ht.end()) {
            auto* p = ht[val];
            remove(p);
        }
        if (ht.size() ==size ) {
            pop_back();
        }
        linkedlist::push_front(val);
        ht[val] = head;

    }
    

    void print() {
        for (auto h = head; h != nullptr; h = h->nxt()) {
            std::cout << h->value() << std::endl;

        }

    }
};

int main()
{
    LRU_cache l(3);
    l.insert(1);
    l.insert(1);
    l.insert(3);
    l.insert(5);
    l.insert(1);
    l.print();
 
}

