

#ifndef RECORD_CPP
#define RECORD_CPP
#include <string>
#include <vector>
#include "IStorage.h"
#include "IComponent.h"



class IRecord : public IComponent {

public:
	virtual ~IRecord() = default;
	//virtual bool operator==(const IRecord& other) const = 0;
};


template<typename keyType>
struct Record : IRecord {

	keyType DishName;

	Record(keyType DishName) : DishName(DishName) {}
	virtual ~Record() {}


	//virtual bool operator==(const Record& other) const = 0;

};



//template<typename keyType>
struct Dish : Record<std::string> {
	//keyType DishName;

	std::string category;
	uint32_t price;

	Dish(const std::string& DishName, const std::string& category, const uint32_t& price)
		: Record<std::string>::Record(DishName), category(category), price(price) {}
	/*Dish(std::string DishName, std::string category, uint32_t price)
		: Record<std::string>::Record(DishName), category(category), price(price) {}
		*/

	bool operator==(const Dish& other) const {
		if (this->DishName != other.DishName) return false;
		if (this->category != other.category) return false;
		if (this->price == other.price) return true;
		return false;
	}


};

//template<typename keyType>
struct Order : Record<std::string> {

	struct Date {
		uint16_t day;
		std::string month;
		uint32_t year;
		Date(uint16_t day, std::string month, uint32_t year) : day(day), month(month), year(year) {}
	};
	//keyType DishName;
	uint32_t tableNum;
	std::string waiter;
	Date date;

	Order(const std::string& DishName, const uint32_t& tableNum, const std::string& waiter, Date date)
		: Record<std::string>::Record(DishName), tableNum(tableNum), waiter(waiter), date(date) {}

};



#endif // RECORD_CPP