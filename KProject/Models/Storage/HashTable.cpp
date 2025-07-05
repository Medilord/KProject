

#ifndef HASHTABLE_CPP
#define HASHTABLE_CPP
#include <iostream>
#include <string>
#include <fstream>
#include "IStorage.cpp"


template<typename Key>
class HashTable : StorageIntarface<Key> {
private:

	using indexType = uint32_t;

	struct node {
		Key* key;
		indexType* value;
		int status;

		node() : key(nullptr), status(0) {}

		~node() {
			delete key;
			delete value;
			key = nullptr;
			value = nullptr;
		}

		node(const node& other) : status(other.status) {
			if (other.key) {
				key = new Key(*other.key);
				value = new indexType(*other.value);
			}
			else {
				key = nullptr;
				value = nullptr;
			}
		}

		node& operator=(const node& other) {
			if (this != &other) {
				delete key;

				status = other.status;
				if (other.key) {
					key = new Key(*other.key);
					value = new indexType(*other.value);
				}
				else {
					key = nullptr;
					value = nullptr;
				}
			}
			return *this;
		}


		node(node&& other) noexcept : key(other.key), value(other.value), status(other.status) {
			other.key = nullptr;
			other.value = nullptr;
			other.status = 0;
		}

		node& operator=(node&& other) noexcept {
			if (this != &other) {
				delete key;

				key = other.key;
				value = other.value;
				status = other.status;

				other.key = nullptr;
				other.value = nullptr;
				other.status = 0;
			}
			return *this;
		}
	};

	node* slots;

	indexType size;
	indexType realSize;
	indexType Probe_step;


	indexType gcd(indexType a, indexType b) const {
		while (b != 0) {
			indexType r = a % b;
			a = b;
			b = r;
		}
		return a;
	}

	void ProbeStepCompute() {
		Probe_step = 2;
		if (size % 2 == 1) return;
		Probe_step = 3;
		while (gcd(Probe_step, size) != 1) {
			Probe_step += 2;
		}
	}

	indexType hash(const std::string& key) const {
		indexType hash_val = 0;

		for (int i = 0; i < key.size(); i += 2) {
			if (i + 1 < key.size()) {
				hash_val += ((indexType)key[i] + (indexType)key[i + 1]) / 2;
			}
			else {
				hash_val += (indexType)key[i];
			}
			
		}
		

		return hash_val % size;
	}

	indexType linearProbe(const indexType& startIndex, const indexType& attempt) {
		return (startIndex + Probe_step * attempt) % size;
	}

public:
	HashTable(const indexType& Size) : size(Size), realSize(0) {
		slots = new node[size];
		ProbeStepCompute();

		std::cout << "Table init with Size = " << size << " and Probe_step = " << Probe_step << "\n";

	}

	~HashTable() {

		delete[] slots;
	}

	indexType Size() {
		return size;
	}

	bool insert(const Key& elem, const indexType& index) override {

		if (realSize == size) {
			std::cout << "Table is full\n";
			return false;
		}

		std::string key = elem();
		const indexType startIndex = hash(key);
		indexType Index = startIndex;
		int attempt = 0;
		//std::cout << "log: " << index << "\n\n";
		while (slots[Index].status == 1) {
			if (slots[Index].key() == key) {
				std::cout << "Element with this key has already exist\n";
				return false;
			}
			attempt++;

			Index = linearProbe(startIndex, attempt);

		}

		// Остался статус 0
		slots[Index].key = new Key(elem);
		slots[Index].value = new indexType(index);
		slots[Index].status = 1;
		realSize++;
		return true;

	}
	

	bool remove(const Key& elem, const std::function<bool(int)>& deleteMatch) override {
		if (realSize == 0) {
			std::cout << "Table is empty\n";
			return false;
		}

		std::string key_to_remove = elem();
		const indexType startIndex = hash(key_to_remove);
		indexType next = startIndex;
		int attempt = 0;

		
		while (slots[next].status == 1 && attempt < size) {
			if (*slots[next].key == elem && deleteMatch(next)) {
				delete slots[next].key;
				delete slots[next].value;
				slots[next].key = nullptr;
				slots[next].value = nullptr;
				slots[next].status = 0;
				realSize--;

				indexType hole = next;  
				next = linearProbe(hole, 1); 

				while (slots[next].status == 1) {

					indexType homeShift = hash(slots[next].key());
					bool needMove = false;
					while (homeShift != next) {
						if (homeShift == hole) {
							needMove = true;
							break;
						}
						homeShift = linearProbe(homeShift, 1);
					}

					if (needMove) {
						
						slots[hole].key = slots[next].key;
						slots[hole].value = slots[next].value;
						slots[hole].status = 1;
						slots[next].key = nullptr;
						slots[next].value = nullptr;
						slots[next].status = 0;
						hole = next;  
					}
					next = linearProbe(next, 1);
				}
				return true;
			}

			attempt++;
			next = linearProbe(startIndex, attempt);
		}

		std::cout << "Element not found\n";
		return false;
	}


	indexType find(const std::string& key, indexType& steps) {
		const indexType startIndex = hash(key);
		indexType index = startIndex;
		steps = 1;

		while (slots[index].status == 1 && steps < size) {
			if (slots[index].key() == key) {
				return slots[index].key->getLineNum();
			}
			
			index = linearProbe(startIndex, steps);
			steps++;

		}
		return -1;
	}

	void print() {

		std::cout << "--------HashTable--------\n";
		for (int i = 0; i < size; i++) {
			std::cout << "[" << i << "] ";
			if (slots[i].status == 1) {
				slots[i].key->print();
				std::cout << " Hash: " << hash(slots[i].key());
			}
			else {
				std::cout << "-";
			}
			std::cout << "\n";
		}
		std::cout << "Real size: " << realSize << "\n";
		std::cout << "\n";
	}

	indexType getRealSize() const {
		return realSize;
	}

	void writefile(std::string filename) {
		std::ofstream file(filename);
		if (!file.is_open()) {
			std::cout << "Error opening file: " << filename << "\n";
			return;
		}

		for (int i = 0; i < size; i++) {
			file << "[" << i << "] ";
			if (slots[i].status == 1) {
				slots[i].key->print(file);
				file << " Hash: " << hash(slots[i].key());
			}
			else {
				file << "-";
			}
			file << "\n";
		}
		file << "Real size: " << realSize << "\n";
		file << "\n";

		file.close();
	}

};




#endif //HASHTABLE_CPP