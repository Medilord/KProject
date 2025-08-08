
#ifndef DISHPARSER_H
#define DISHPARSER_H
#include "IParser.h"


/* Данный класс использует регулярные выражения для проверки ввода и парсинга строки.
	 Название блюда;Тип блюда;Цена
*/
class DishParser : IParser {
public:
	Dish* parse(const std::string& line) override;
private:
	const std::regex LineRegExp{"(([А-ЯЁ][а-яё]+(\\s[а-яё]+)*;)([А-ЯЁ][а-яё]+(\\s[а-яё]+)*;)([1-9][0-9]*))"};
	//bool isValid(const std::string& line) override;
};


#endif // !DISHPARSER_H
