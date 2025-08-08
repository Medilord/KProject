#ifndef ISTORAGE_H
#define ISTORAGE_H
#include "IComponent.h"

template<typename Key>
class IStorage : public IComponent {

	using indexType = uint32_t;

public:
	virtual bool insert(const Key& key, const indexType& index) = 0;

	virtual bool remove(const Key& key, const std::function<bool(int)>& deleteMatch) = 0;

	virtual bool find(const Key& key, const std::function<bool(int)>& Match) = 0;

};

/*
class Command {

public:
	virtual void execute() = 0;
	virtual ~Command() = 0;
};

template<typename Key>
class addElementCommand : public Command {
private:
	StorageIntarface<Key>* storage;
	Key element;

public:
	addElementCommand(StorageIntarface<Key>* storage, const Key& elem) : storage(storage), element(elem) {}

	void execute() override {
		storage->add(element);
	}
};

template<typename Key>
class removeElementCommand : public Command {
private:
	StorageIntarface<Key>* storage;
	std::function<bool(int)>& deleteMatch;
	Key element;

public:
	removeElementCommand(StorageIntarface<Key>* storage, const Key& elem,
		const std::function<bool(int)>& deleteMatch) : storage(storage), element(elem) {
	}

	void execute() override {
		storage->remove(element, deleteMatch);
	}
};

template<typename Key>
class findElementCommand : public Command {
private:
	StorageIntarface<Key>* storage;
	std::function<bool(int)>& Match;
	std::string key;

public:
	findElementCommand(StorageIntarface<Key>* storage, const std::string& key,
		const std::function<bool(int)>& Match) : storage(storage), key(key) {
	}

	void execute() override {
		storage->find(key, Match);
	}

};*/

#endif // ISTORAGE_H