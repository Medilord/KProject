
#ifndef ORDERPARSER_H
#define ORDERPARSER_H
#include "IParser.h"

/* Данная функция использует регулярные выражения для проверки ввода.
   Название блюда;Столик;ФИО официанта;Дата
*/
class OrderParser : IParser {
public:
	Order* parse(const std::string& line) override;
private:
    const std::regex LineRegExp{ "(([А-ЯЁ][а-яё]+(\\s[а-яё]+)*;)"
        "([1-9][0-9]*;)"
        "([A-Z][a-z]+\\s){3}"
        "((0[1 - 9] | [12][0 - 9] | 3[01])\\s"
        "(янв|мар|апр|май|июн|июл|авг|сен|окт|ноя|дек)\\s"
        "(20[01][0-9]|202[0-4])|"
        "(0[1-9]|[12][0-9])\\s"
        "(фев)\\s"
        "(20[01][0-9]|202[0-4])))"};

	//bool isValid(const std::string& line) override;
};


#endif // !ORDERPARSER_H
