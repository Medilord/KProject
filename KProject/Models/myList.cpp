#include<iostream>


#ifndef MYLIST_CPP
#define MYLIST_CPP

template<typename T>
class myList;

template<typename T>
struct Node {
private:
	T data;
	Node* next;
	Node* prev;

public:
	
	Node() : next(nullptr), prev(nullptr) {}
	Node(const T& value) : data(value), next(nullptr), prev(nullptr) {}
	Node(T&& value) : data(std::move(value)), next(nullptr), prev(nullptr) {}

	bool operator==(Node<T> other) const {
		return this->data == other.data && this->next == other.next && this->prev == other.prev;
	}
	bool operator!=(Node<T> other) const {
		return !(*this == other);
	}

	T getData() const {
		return data;
	}

	friend class myList<T>;
};

template<typename T>
class Iterator {

protected:

	Node<T>* current;

public:
	Iterator() = default;
	Iterator(Node<T>* node) : current(node) {}

	T& operator*() const{
		return current->data;
	}

	Node<T>* getNode() {
		return current;
	}
	
	bool operator==(Iterator<T> other) {
		return this->getNode() == other.getNode();
	}
	bool operator!=(Iterator<T> other) {
		return !(*this == other);
	}

	virtual Node<T>* operator++(int) {
		return getNode();
	}
	virtual ~Iterator() {}

};

template<typename T>
class ListIterator : public Iterator<T> {

public:
	ListIterator() = default;
	ListIterator(Node<T>* node) : Iterator<T>(node) {}

	/*T& operator*() {
		Iterator::operator*;
	}*/

	Node<T>* operator++(int) override {
		Iterator<T>::current = Iterator<T>::current->next;
		return Iterator<T>::current;
	}

};

/*
template<typename T>
class ReverseListIterator : public Iterator<T> {

public:
	ReverseListIterator() = default;
	ReverseListIterator(Node<T>* node) : Iterator<T>(node) {}

	Node<T>* operator++(int) override {
		Iterator<T>::current = Iterator<T>::current->prev;
		return Iterator<T>::current;
	}

};*/



template<typename T>
class myList {
public:
	using iterator = ListIterator<T>;
	//using reverse_iterator =  ReverseListIterator<T>;

private:
	Node<T>* head; // Реализация подобна std::list, где указатель на начало списка это head->next
	size_t list_size;

public:
	
	myList() : head(new Node<T>()), list_size(0) {
		head->next = nullptr;
		head->prev = nullptr;
	}

	myList(const myList<T>& other) : head(new Node<T>()), list_size(0) {
		head->next = nullptr;
		head->prev = nullptr;
		for (iterator iter = other.begin(); iter != other.end(); iter++) {
			this->push_back(*iter);
		}
	}

	myList(myList<T>&& other) : head(std::move(other.end().getNode())), list_size(other.size()) {
		other.clear();
	}

	~myList() {
		clear();
		delete head;
	}


	bool operator==(myList<T>& other) const {
		return head == other.end().getNode();
	}


	iterator begin() {
		return iterator(head->next);
	}
	iterator end() {
		return iterator(head);
	}
	/*
	reverse_iterator rbegin() {
		return reverse_iterator(head->prev);
	}
	reverse_iterator rend() {
		return reverse_iterator(head);
	}
	*/

	size_t size() {
		return list_size;
	}
	bool empty() {
		return list_size == 0;
	}

	
	void push_back(const T& value) {
		Node<T>* new_node = new Node<T>(value);

		if (head->next == nullptr) head->next = new_node;
		else head->prev->next = new_node;

		new_node->prev = head->prev;
		new_node->next = head;
		
		head->prev = new_node;
		list_size++;
	}
	void push_back(T&& value) {
		Node<T>* new_node = new Node<T>(std::move(value));

		if (head->next == nullptr) head->next = new_node;
		else head->prev->next = new_node;

		new_node->prev = head->prev;
		new_node->next = head;

		head->prev = new_node;
		list_size++;
	}
	

	void push_front(T& value) {
		Node<T>* new_node = new Node<T>(value);

		if (head->next == nullptr) head->next = new_node;
		else head->next->prev = new_node;

		new_node->next = head->next;
		new_node->prev = head;

		head->next = new_node;
		list_size++;
	}
	void push_front(T&& value) {
		Node<T>* new_node = new Node<T>(std::move(value));

		if (head->next == nullptr) head->next = new_node;
		else head->next->prev = new_node;

		new_node->next = head->next;
		new_node->prev = head;

		head->next = new_node;
		list_size++;
	}

	/*
	void pop_back() {
		if (list_size == 0) return;
		
		Node<T>* toDel = head->prev;
		toDel->prev->next = head;
		head->prev = toDel->prev;

		delete toDel;
		list_size--;
	}

	void pop_front() {
		if (list_size == 0) return;

		Node<T>* toDel = head->next;
		toDel->next->prev = head;
		head->next = toDel->next;

		delete toDel;
		list_size--;
	}
	*/

	void insert(Iterator<T> pos, T& value) {
		Node<T>* new_node = new Node<T>(value);
		Node<T>* current_node = pos.getNode();

		new_node->prev = current_node->prev;
		new_node->next = current_node;
		current_node->prev->next = new_node;
		current_node->prev = new_node;
		
		list_size++;
	}
	void insert(Iterator<T> pos, T&& value) {
		Node<T>* new_node = new Node<T>(std::move(value));
		Node<T>* current_node = pos.getNode();
		
		new_node->prev = current_node->prev;
		new_node->next = current_node;
		current_node->prev->next = new_node;
		current_node->prev = new_node;

		list_size++;
	}

	void erase(Iterator<T> pos) {
		Node<T>* toDel = pos.getNode();
		if (!toDel or (toDel == head)) return;

		toDel->prev->next = toDel->next;
		toDel->next->prev = toDel->prev;
		delete toDel;
		list_size--;
	}
	void remove(const T& value) {
		for (iterator iter = begin(); iter != end();) {
			iterator deliter = iter;
			iter++;

			if (*deliter == value) {	
				Node<T>* toDel = deliter.getNode();
				toDel->prev->next = toDel->next;
				toDel->next->prev = toDel->prev;
				delete toDel;
				list_size--;
			}
			
		}
	}
	void merge(myList& other) {

		if (*this == other) return;
		
		iterator itThis = begin(), itOther = other.begin();

		while(itThis != end() and itOther != other.end()){

			if (*itThis > *itOther) {
				//insert(itThis, *itOther);
				Node<T>* movNode = itOther.getNode();
				itOther++;

				movNode->prev->next = movNode->next;
				movNode->next->prev = movNode->prev;

				movNode->prev = itThis.getNode()->prev;
				movNode->next = itThis.getNode();

				itThis.getNode()->prev->next = movNode;
				itThis.getNode()->prev = movNode;

				list_size++;
				
				//other.erase(delpos);
			}
			else {
				itThis++;
			}
		}

		if (itOther != other.end()) {
			Node<T>* otherHead = other.end().getNode();

			head->prev->next = itOther.getNode();
			itOther.getNode()->prev = head->prev;
			otherHead->prev->next = head;
			head->prev = otherHead->prev;

			list_size += other.size();

			otherHead->next = otherHead;
			otherHead->prev = otherHead;
			
		}
		other.clear();

	}

	void clear() {
		for (iterator iter = begin(); iter != end();) {
			iterator deliter = iter;
			iter++;
			delete deliter.getNode();
		}
		head->next = head;
		head->prev = head;
		list_size = 0;
	}

};


#endif // MYLIST_CPP