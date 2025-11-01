#pragma once
#ifndef kolejka_h
#define kolejka_h

#include <iostream>
#include <memory>    
#include <stdexcept>

template <typename T>
class Queue {
	struct Node {
		T data;
		std::unique_ptr<Node> next;

		Node(const T& data) : data(data), next(nullptr) {};
	};

	std::unique_ptr<Node> head;
	Node* tail;
	int count;

public:
	Queue() : head(nullptr),tail(nullptr), count(0) {};

	~Queue() = default;

	Queue(const Queue& other) : head(nullptr), tail(nullptr), count(0) {
		Node* current = other.head.get();

		while (current != nullptr) {
			this->add(current->data); 
			current = current->next.get();
		}
	}

	Queue(Queue&& other) noexcept: head(std::move(other.head)),tail(other.tail),count(other.count){
		other.head = nullptr;
		other.tail = nullptr;
		other.count = 0;
	}
	

	//l-value 
	void add(T& value) {
		auto newElement = std::make_unique<Node>(value);
		if (!head) {
			head = std::move(newElement);
			tail = head.get();
		}
		else {
			tail->next = std::move(newElement);
			tail = tail->next.get();
		}
		count++;
	};

	//r-value
	void add(T&& value) { 
		auto newElement = std::make_unique<Node>(std::move(value));
		if (!head) {
			head = std::move(newElement);
			tail = head.get();
		}
		else {
			tail->next = std::move(newElement);
			tail = tail->next.get();
		}
		count++;
	};

	void pop() {
		if (count == 0) {
			throw std::underflow_error("Kolejka jest pusta!");
		} 

		head = std::move(head->next);

		if (head == nullptr) {
			tail = nullptr;
		}

		count--;
	}

	const T& first() const {
		if (count == 0) {
			throw std::underflow_error("Kolejka jest pusta!");
		}

		return head->data;
	}

	void swap(Queue& other) noexcept {
		using std::swap;
		swap(head, other.head);
		swap(tail, other.tail);
		swap(count, other.count);
	}

	void print() const {
		const Node* current = head.get();
		while (current) {
			std::cout << current->data << std::endl;

			current = current->next.get();
		}
	}

	Queue& operator=(const Queue& other) {
		if (this != &other) {
			Queue temp(other);
			this->swap(temp);
		}

		return *this;
	}

	Queue& operator=(Queue&& other) noexcept {
		if (this != &other) {
			head = std::move(other.head);
			tail = other.tail;
			count = other.count;

			other.head = nullptr;
			other.tail = nullptr;
			other.count = 0;
		}
		return *this;
	}

	bool operator==(const Queue<T>& second) const {
		if (this->count != second.count) {
			return false;
		}

		const Node* currentThis = this->head.get();
		const Node* currentSecond = second.head.get();

		while (currentThis != nullptr) {
			if (currentThis->data != currentSecond->data) {
				return false;
			}

			currentThis = currentThis->next.get();
			currentSecond = currentSecond->next.get();
		}
		return true;
	}
};

template <typename T>
bool operator!=(const Queue<T>& first, const Queue<T>& second) {
	return !(first == second);
}

#endif // !kolejka_h


