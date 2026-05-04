// commented out to avoid linker errors
// #include "parser.hpp"
// #include <iostream>

// int main(){
//     RespParser parser;

//     std::string msg{"*2\r\n$4\r\nECHO\r\n$3\r\nhey\r\n"};
//     RedisValue data = parser.decode(msg);

//     std::cout << data << '\n';

//     msg = "$10\r\nheyheyheyo\r\n";
//     data = parser.decode(msg);

//     std::cout << data << '\n';

//     msg = "+OK\r\n";
//     data = parser.decode(msg);

//     std::cout << data << '\n';
// }
