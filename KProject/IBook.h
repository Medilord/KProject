/*
Есть проблема с указанием вместо типа T& указателя на элемент T* 

Могут не принять мб

*/

#ifndef IBOOK_H
#define IBOOK_H
#include "Array.h"
#include "IRecord.h"
#include "IComponent.h"

template<typename T>
class IBook : public IComponent {
protected:
	IBook() = default;
public:
	virtual bool add(const T* elem) {}
	virtual bool remove(const T* elem) {}
	virtual bool find(const T* elem) {}
	virtual ~IBook() = default;
};


template<typename T, typename KeyType> 
class Book : public IBook<T> {

protected:
	Book(IStorage<KeyType>* storage) : storage(storage) {}
	std::vector<T*> book;////////////////////////// АХТУНГ!!!!
	IStorage<KeyType>* storage;

	std::vector<T*>& getBook() {
		return book;
	}

};


class dishBook : Book<Dish, std::string> {

	dishBook(IStorage<std::string>* storage) : Book<Dish, std::string>(storage) {}

public:
	bool add(const Dish* dish) override {
		if (storage->insert(dish->DishName, book.size())) {
			book.push_back(dish);////////////////////////Мб хранить в справочнике ссылки на объекты
			return true;
		}
		return false;
	}
	bool remove(const Dish* dish) override {
		/*
		// Удаляет элемент из справочника и возвращает true, если элемент удалён
		std::function<bool(Book*, Dish&, int)> deleteMatch = [](Book* rBook = this, std::string& DishName, int index) -> bool {
			if (rBook->getBook()[index].DishName == DishName) {
				rBook->getBook().erase(rBook->getBook().begin() + index);
				// Необходимо добавить исправление индексов для каждого последующего элемента // всё неверно
			}
			};

		*/
		if (storage->remove(dish->DishName)) {
			book.push_back(*dish);
			return true;
		}
		return false;
	}
	bool find(const Dish* dish) override {

		return false;
	}
};

class orderBook : Book<Order, std::string> {

	orderBook(IStorage<std::string>* storage) : Book<Order, std::string>(storage) {}

public:
	bool add(const Order* order) override {
		if (storage->insert(order->DishName, book.size())) {
			book.push_back(*order);
			return true;
		}
		return false;
	}
	bool remove(const Order* dish) override {

		return false;
	}
	bool find(const Order* dish) override {

		return false;
	}

};

#endif // !IBOOK_H
