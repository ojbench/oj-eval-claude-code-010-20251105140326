#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>

namespace sjtu {
/**
 * a data container like std::list
 * allocate random memory addresses for data and they are doubly-linked in a list.
 */
template<typename T>
class list {
protected:
    class node {
    public:
        T *data;
        node *prev;
        node *next;

        node() : data(nullptr), prev(nullptr), next(nullptr) {}
        node(const T &value) : data(new T(value)), prev(nullptr), next(nullptr) {}
        ~node() {
            if (data) {
                delete data;
                data = nullptr;
            }
        }
    };

protected:
    node *head;
    node *tail;
    size_t list_size;

    /**
     * insert node cur before node pos
     * return the inserted node cur
     */
    node *insert(node *pos, node *cur) {
        cur->prev = pos->prev;
        cur->next = pos;
        if (pos->prev) {
            pos->prev->next = cur;
        } else {
            head = cur;
        }
        pos->prev = cur;
        list_size++;
        return cur;
    }

    /**
     * remove node pos from list (no need to delete the node)
     * return the removed node pos
     */
    node *erase(node *pos) {
        if (pos == head) {
            head = pos->next;
        }
        if (pos == tail) {
            tail = pos->prev;
        }
        if (pos->prev) {
            pos->prev->next = pos->next;
        }
        if (pos->next) {
            pos->next->prev = pos->prev;
        }
        list_size--;
        return pos;
    }

public:
    class const_iterator;
    class iterator {
    private:
        /**
         * TODO add data members
         *   just add whatever you want.
         */
        node *current;
        const list *container;

    public:
        iterator(node *c = nullptr, const list *cont = nullptr) : current(c), container(cont) {}
        iterator(const iterator &other) : current(other.current), container(other.container) {}

        /**
         * iter++
         */
        iterator operator++(int) {
            if (!current || !container || current == container->tail) {
                throw invalid_iterator();
            }
            iterator tmp = *this;
            current = current->next;
            return tmp;
        }

        /**
         * ++iter
         */
        iterator & operator++() {
            if (!current || !container || current == container->tail) {
                throw invalid_iterator();
            }
            current = current->next;
            return *this;
        }

        /**
         * iter--
         */
        iterator operator--(int) {
            if (!current || !container || current == container->head ||
                (container->head == container->tail)) {
                throw invalid_iterator();
            }
            iterator tmp = *this;
            current = current->prev;
            return tmp;
        }

        /**
         * --iter
         */
        iterator & operator--() {
            if (!current || !container || current == container->head ||
                (container->head == container->tail)) {
                throw invalid_iterator();
            }
            current = current->prev;
            return *this;
        }

        /**
         * TODO *it
         * remember to throw if iterator is invalid
         */
        T & operator *() const {
            if (!current || !container || current == container->tail) {
                throw invalid_iterator();
            }
            return *(current->data);
        }

        /**
         * TODO it->field
         * remember to throw if iterator is invalid
         */
        T * operator ->() const {
            if (!current || !container || current == container->tail) {
                throw invalid_iterator();
            }
            return current->data;
        }

        /**
         * a operator to check whether two iterators are same (pointing to the same memory).
         */
        bool operator==(const iterator &rhs) const {
            return current == rhs.current && container == rhs.container;
        }
        bool operator==(const const_iterator &rhs) const {
            return current == rhs.current && container == rhs.container;
        }

        /**
         * some other operator for iterator.
         */
        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }
        bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }

        friend class const_iterator;
        friend class list;
    };

    /**
     * TODO
     * has same function as iterator, just for a const object.
     * should be able to construct from an iterator.
     */
    class const_iterator {
    private:
        const node *current;
        const list *container;

    public:
        const_iterator(const node *c = nullptr, const list *cont = nullptr) : current(c), container(cont) {}
        const_iterator(const iterator &other) : current(other.current), container(other.container) {}
        const_iterator(const const_iterator &other) : current(other.current), container(other.container) {}

        /**
         * iter++
         */
        const_iterator operator++(int) {
            if (!current || !container || current == container->tail) {
                throw invalid_iterator();
            }
            const_iterator tmp = *this;
            current = current->next;
            return tmp;
        }

        /**
         * ++iter
         */
        const_iterator & operator++() {
            if (!current || !container || current == container->tail) {
                throw invalid_iterator();
            }
            current = current->next;
            return *this;
        }

        /**
         * iter--
         */
        const_iterator operator--(int) {
            if (!current || !container || container->empty() ||
                current == container->head ||
                (current == container->tail && container->head == container->tail)) {
                throw invalid_iterator();
            }
            const_iterator tmp = *this;
            current = current->prev;
            return tmp;
        }

        /**
         * --iter
         */
        const_iterator & operator--() {
            if (!current || !container || container->empty() ||
                current == container->head ||
                (current == container->tail && container->head == container->tail)) {
                throw invalid_iterator();
            }
            current = current->prev;
            return *this;
        }

        /**
         * TODO *it
         * remember to throw if iterator is invalid
         */
        const T & operator *() const {
            if (!current || !container || current == container->tail) {
                throw invalid_iterator();
            }
            return *(current->data);
        }

        /**
         * TODO it->field
         * remember to throw if iterator is invalid
         */
        const T * operator ->() const {
            if (!current || !container || current == container->tail) {
                throw invalid_iterator();
            }
            return current->data;
        }

        /**
         * a operator to check whether two iterators are same (pointing to the same memory).
         */
        bool operator==(const iterator &rhs) const {
            return current == rhs.current && container == rhs.container;
        }
        bool operator==(const const_iterator &rhs) const {
            return current == rhs.current && container == rhs.container;
        }

        /**
         * some other operator for iterator.
         */
        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }
        bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }

        friend class iterator;
        friend class list;
    };

    /**
     * TODO Constructs
     * Atleast two: default constructor, copy constructor
     */
    list() : head(nullptr), tail(nullptr), list_size(0) {
        tail = new node();
        head = tail;
    }

    list(const list &other) : head(nullptr), tail(nullptr), list_size(0) {
        tail = new node();
        head = tail;

        for (const_iterator it = other.cbegin(); it != other.cend(); ++it) {
            push_back(*it);
        }
    }

    /**
     * TODO Destructor
     */
    virtual ~list() {
        clear();
        if (tail) {
            delete tail;
        }
    }

    /**
     * TODO Assignment operator
     */
    list &operator=(const list &other) {
        if (this != &other) {
            clear();
            for (const_iterator it = other.cbegin(); it != other.cend(); ++it) {
                push_back(*it);
            }
        }
        return *this;
    }

    /**
     * access the first / last element
     * throw container_is_empty when the container is empty.
     */
    const T & front() const {
        if (empty()) {
            throw container_is_empty();
        }
        return *(head->data);
    }
    const T & back() const {
        if (empty()) {
            throw container_is_empty();
        }
        return *(tail->prev->data);
    }

    /**
     * returns an iterator to the beginning.
     */
    iterator begin() {
        return iterator(head, this);
    }
    const_iterator begin() const {
        return const_iterator(head, this);
    }
    const_iterator cbegin() const {
        return const_iterator(head, this);
    }

    /**
     * returns an iterator to the end.
     */
    iterator end() {
        return iterator(tail, this);
    }
    const_iterator end() const {
        return const_iterator(tail, this);
    }
    const_iterator cend() const {
        return const_iterator(tail, this);
    }

    /**
     * checks whether the container is empty.
     */
    virtual bool empty() const {
        return list_size == 0;
    }

    /**
     * returns the number of elements
     */
    virtual size_t size() const {
        return list_size;
    }

    /**
     * clears the contents
     */
    virtual void clear() {
        while (!empty()) {
            pop_front();
        }
    }

    /**
     * insert value before pos (pos may be the end() iterator)
     * return an iterator pointing to the inserted value
     * throw if the iterator is invalid
     */
    virtual iterator insert(iterator pos, const T &value) {
        if (pos.container != this || !pos.current) {
            throw invalid_iterator();
        }

        node *new_node = new node(value);
        node *inserted = insert(pos.current, new_node);
        return iterator(inserted, this);
    }

    /**
     * remove the element at pos (the end() iterator is invalid)
     * returns an iterator pointing to the following element, if pos pointing to the last element, end() will be returned.
     * throw if the container is empty, the iterator is invalid
     */
    virtual iterator erase(iterator pos) {
        if (empty() || pos.container != this || !pos.current || pos.current == tail) {
            throw invalid_iterator();
        }

        node *next_node = pos.current->next;
        node *removed = erase(pos.current);
        delete removed;
        return iterator(next_node, this);
    }

    /**
     * adds an element to the end
     */
    void push_back(const T &value) {
        insert(end(), value);
    }

    /**
     * removes the last element
     * throw when the container is empty.
     */
    void pop_back() {
        if (empty()) {
            throw container_is_empty();
        }
        iterator it = end();
        --it;
        erase(it);
    }

    /**
     * inserts an element to the beginning.
     */
    void push_front(const T &value) {
        insert(begin(), value);
    }

    /**
     * removes the first element.
     * throw when the container is empty.
     */
    void pop_front() {
        if (empty()) {
            throw container_is_empty();
        }
        erase(begin());
    }

    /**
     * sort the values in ascending order with operator< of T
     */
    void sort() {
        if (size() <= 1) return;

        // Create array of node pointers
        node **arr = new node*[size()];
        int idx = 0;
        for (iterator it = begin(); it != end(); ++it) {
            arr[idx++] = it.current;
        }

        // Sort using sjtu::sort
        sjtu::sort<node*>(arr, arr + size(), [](const node *a, const node *b) {
            return *(a->data) < *(b->data);
        });

        // Rebuild the linked list with sorted nodes
        for (size_t i = 0; i < size(); i++) {
            if (i == 0) {
                arr[i]->prev = nullptr;
                head = arr[i];
            } else {
                arr[i]->prev = arr[i-1];
                arr[i-1]->next = arr[i];
            }
        }

        arr[size()-1]->next = tail;
        tail->prev = arr[size()-1];

        delete[] arr;
    }

    /**
     * merge two sorted lists into one (both in ascending order)
     * compare with operator< of T
     * container other becomes empty after the operation
     * for equivalent elements in the two lists, the elements from *this shall always precede the elements from other
     * the order of equivalent elements of *this and other does not change.
     * no elements are copied or moved
     */
    void merge(list &other) {
        if (this == &other) return;

        node *this_node = head;
        node *other_node = other.head;

        while (this_node != tail && other_node != other.tail) {
            if (!(*(other_node->data) < *(this_node->data))) {
                this_node = this_node->next;
            } else {
                node *node_to_move = other_node;
                other_node = other_node->next;

                // Remove from other list
                if (node_to_move->prev) {
                    node_to_move->prev->next = node_to_move->next;
                } else {
                    other.head = node_to_move->next;
                }
                if (node_to_move->next) {
                    node_to_move->next->prev = node_to_move->prev;
                }

                // Insert into this list
                node_to_move->prev = this_node->prev;
                node_to_move->next = this_node;

                if (this_node->prev) {
                    this_node->prev->next = node_to_move;
                } else {
                    head = node_to_move;
                }
                this_node->prev = node_to_move;

                list_size++;
                other.list_size--;
            }
        }

        // Attach remaining elements from other list
        if (other_node != other.tail && other_node != nullptr) {
            other.head = other_node;
            if (other.tail->prev) {
                other.tail->prev->next = tail;
            }

            if (tail->prev) {
                tail->prev->next = other.head;
                other.head->prev = tail->prev;
            } else {
                head = other.head;
                other.head->prev = nullptr;
            }
            tail->prev = other.tail->prev;

            list_size += other.list_size;
            other.list_size = 0;
            other.head = other.tail;
            other.tail->prev = nullptr;
        }
    }

    /**
     * reverse the order of the elements
     * no elements are copied or moved
     */
    void reverse() {
        if (size() <= 1) return;

        node *current = head;
        while (current != tail) {
            node *temp = current->prev;
            current->prev = current->next;
            current->next = temp;
            current = current->prev;  // Move to what was originally next
        }

        // Swap head and tail->prev
        node *temp = head;
        head = tail->prev;
        tail->prev = temp;

        if (head) {
            head->prev = nullptr;
        }
        if (tail->prev) {
            tail->prev->next = tail;
        }
    }

    /**
     * remove all consecutive duplicate elements from the container
     * only the first element in each group of equal elements is left
     * use operator== of T to compare the elements.
     */
    void unique() {
        if (size() <= 1) return;

        iterator current = begin();
        iterator next_it = begin();
        ++next_it;

        while (next_it != end()) {
            if (*current == *next_it) {
                next_it = erase(next_it);
            } else {
                ++current;
                ++next_it;
            }
        }
    }
};

}

#endif //SJTU_LIST_HPP