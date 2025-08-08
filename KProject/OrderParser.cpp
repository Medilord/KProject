#include "OrderParser.h"
#include <sstream>


Order* OrderParser::parse(const std::string& line) {
    
    std::smatch match;
    if (!std::regex_match(line, match, LineRegExp)) {
        return nullptr;
    }

    std::string DishName = match[1].str();
    uint32_t tableNum = (uint32_t)std::stoul(match[3].str()); // ћб сделать try-catch дл€ проверки переполнени€ uint32_t
    std::string waiter = match[4].str();

    std::string dateline = match[5].str();
    std::stringstream dateStream(dateline);
    std::string dateMas[3];
    for (int i = 0; i < 3; i++) {
        std::getline(dateStream, dateMas[i], ' ');
    }

    Order::Date date((uint16_t)std::stoul(dateMas[0]), dateMas[1], (uint32_t)std::stoul(dateMas[2]));

    return new Order(DishName, tableNum, waiter, date);

}


/*
bool OrderParser::isValid(const std::string& line) {

    return std::regex_match(line, LineRegExp);

}
*/