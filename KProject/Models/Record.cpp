

#ifndef RECORD_CPP
#define RECORD_CPP
#include <string>

template<typename keyType>
struct RecordInterface {

	keyType key;

	RecordInterface(keyType key) : key(key) {}
	virtual ~RecordInterface() {}

	
	virtual bool operator==(const RecordInterface& other) const = 0;


};



//template<typename keyType>
struct Dish : RecordInterface<std::string> {
	//keyType key;

	std::string category;
	uint32_t price;

	Dish(const std::string& key, const std::string& category, const uint32_t& price) 
	: RecordInterface<std::string>::RecordInterface(key), category(category), price(price) {}

};

//template<typename keyType>
struct Order : RecordInterface<std::string>{
	
	struct Date {
		uint16_t day;
		std::string month;
		uint32_t year;
	};
	
	//keyType key;
	uint32_t tableNum;
	std::string waiter;
	Date date;

	Order(const std::string& key, const uint32_t& tableNum, const std::string& waiter, Date date)
	: RecordInterface<std::string>::RecordInterface(key), tableNum(tableNum), waiter(waiter), date(date) {}

};


#endif // RECORD_CPP