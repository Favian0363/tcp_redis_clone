#pragma once
#include <iostream>
#include <vector>
#include <string_view>
#include <string>
#include <variant>
#include <algorithm>

// if type(buf) == array { if buf[0] == echo { return buf[1] } }

enum class RespType{
  Null,
  BulkString,
  SimpleString,
  Array,
};

enum class Commands{
  Invalid,
  PING,
  ECHO,
  SET,
  GET,
};

struct RedisValue{
  RespType type{RespType::Null};

  std::string string_value;
  std::vector<RedisValue> array_value;
};

inline Commands parseCommand(std::string cmdString){
  std::transform(cmdString.begin(), cmdString.end(), cmdString.begin(), ::toupper);

  if (cmdString == "PING") { return Commands::PING; }
  if (cmdString == "ECHO") { return Commands::ECHO; }
  if (cmdString == "SET") { return Commands::SET; }
  if (cmdString == "GET") { return Commands::GET; }
  if (cmdString == "PING") { return Commands::PING; }
  else { return Commands::Invalid; }
}

inline std::ostream& operator<<(std::ostream& os, const RedisValue& val) {
    if (val.type == RespType::BulkString || val.type == RespType::SimpleString) {
        os << val.string_value;
    } 
    
    else if (val.type == RespType::Array) {
        os << "[ ";
        for (const auto& item : val.array_value) {
            os << '"' << item << '"' << ' ';
        }
        os << "]";
    } 
    else {
        os << "null";
    }
    return os;
}

class RespParser
{
  private:
    RedisValue decodeBulkString(std::string_view rawMsg);
    RedisValue decodeSimpleString(std::string_view rawMsg);
    RedisValue decodeArray(std::string_view rawMsg);
  public:
    RedisValue decode(std::string_view rawMsg);
    std::string encodeToBulkString(std::string rawMsg);
    std::string encodeToSimpleString(std::string rawMsg);
};

