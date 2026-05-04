#include "parser.hpp"

std::string RespParser::encodeToBulkString(std::string rawMsg){
    return '$' + std::to_string(rawMsg.size()) + "\r\n" + rawMsg + "\r\n"; // encode msg;
}

std::string RespParser::encodeToSimpleString(std::string rawMsg){
    return '+' + rawMsg + "\r\n"; // encode msg;
}


RedisValue RespParser::decodeBulkString(std::string_view rawMsg){
    // input : "$3\r\nhey\r\n"
    // return : "hey"
    RedisValue val;
    val.type = RespType::BulkString;

    size_t max{rawMsg.find('\r')}; // end of length 
    std::string_view lengthStr{rawMsg.substr(1, max - 1)};
    int length = std::stoi(std::string(lengthStr));
    val.string_value = rawMsg.substr(max + 2, length);

    return val;
}

RedisValue RespParser::decodeSimpleString(std::string_view rawMsg){
    // input : "+OK\r\n"
    // return : "OK"
    RedisValue val;
    val.type = RespType::SimpleString;

    size_t lastChar{rawMsg.find('\r')-1};
    val.string_value = rawMsg.substr(1, lastChar);
    
    return val;
}

RedisValue RespParser::decodeArray(std::string_view rawMsg){
    // input : "*3\r\n$4\r\nSET\r\n$3\r\nhey\r\n$3\r\nbar\r\n"
    // return : ["SET", "hey", "bar"]
    RedisValue val;
    val.type = RespType::Array;

    int elements{rawMsg[1] - '0'};
    int dollarIdx{4};

    while (elements > 0){
        dollarIdx = rawMsg.find('$', dollarIdx); // start of bulkString ($)
        int strLength = rawMsg[(dollarIdx) + 1] - '0'; // length of bulkString
        std::string_view unparsedString{rawMsg.substr(dollarIdx)}; // bulkString to be parsed
        RedisValue str{decodeBulkString(unparsedString)}; // parsed string
        val.array_value.push_back(str);
        dollarIdx = dollarIdx + 6 + strLength; // update to start of next bulkString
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
    case '+':
        return decodeSimpleString(rawMsg);
    default:
        return RedisValue{};
    }
}

