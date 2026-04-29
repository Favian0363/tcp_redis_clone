#pragma once
#include <iostream>
#include <vector>
#include <string_view>
#include <string>
#include <variant>

// if type(buf) == array { if buf[0] == echo { return buf[1] } }

enum class RespType{
  Null,
  BulkString,
  Array,
};

struct RedisValue{
  RespType type{RespType::Null};

  std::string string_value;
  std::vector<RedisValue> array_value;
};

inline std::ostream& operator<<(std::ostream& os, const RedisValue& val) {
    if (val.type == RespType::BulkString) {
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
    RedisValue decodeArray(std::string_view rawMsg, int idx=7);
  public:
    RedisValue decode(std::string_view rawMsg);
};

