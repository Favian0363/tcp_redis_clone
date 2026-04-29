#include "parser.hpp"
#include <iostream>

int main(){
    RespParser parser;
    std::string msg{"*2\r\n$4\r\nECHO\r\n$3\r\nhey\r\n"};

    RedisValue data = parser.decode(msg);

    std::cout << data << '\n';

    std::string msg{"$3\r\nhey\r\n"};

    RedisValue data = parser.decode(msg);

    std::cout << data << '\n';
}
