#include "parser.hpp"

RedisValue RespParser::decodeBulkString(std::string_view rawMsg){
    // input : "$3\r\nhey\r\n"
    // return : "hey"
    RedisValue val;
    val.type = RespType::BulkString;

    int length{rawMsg[1] - '0'};
    val.string_value = rawMsg.substr(4, length);

    return val;
}

RedisValue RespParser::decodeArray(std::string_view rawMsg, int idx){
    // input : "*2\r\n$4\r\nECHO\r\n$3\r\nhey\r\n"
    // return : ["ECHO", "hey"]
    RedisValue val;
    val.type = RespType::Array;

    int elements{rawMsg[1] - '0'};
    int findStartIdx{4};

    while (elements > 0){
        int dollarIdx = rawMsg.find('$', findStartIdx); // start of bulkString ($)
        int strLength = rawMsg[(dollarIdx) + 1] - '0'; // length of bulkString
        std::string_view unparsedString{rawMsg.substr(dollarIdx)}; // bulkString to be parsed
        RedisValue str{decodeBulkString(unparsedString)}; // parsed string
        val.array_value.push_back(str);
        findStartIdx = dollarIdx + 6 + strLength; // update to start of next bulkString
        --elements;
    }

    return val;
}

RedisValue RespParser::decode(std::string_view rawMsg){
    char firstByte{(rawMsg)[0]};
    switch (firstByte)
    {
    case '$':
        return decodeBulkString(rawMsg);
    case '*':
        return decodeArray(rawMsg);
    default:
        return RedisValue{};
    }
}

