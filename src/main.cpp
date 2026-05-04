#include <iostream>
#include <cstdlib>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <thread>
#include "parser.hpp"
#include <unordered_map>

using enum Commands;

std::unordered_map<std::string, std::string> globalStorage;

void handle_client(int client_fd){
  RespParser parser;
  char buf[1024];
    while (true){
      if (recv(client_fd, buf, sizeof(buf), 0) <= 0){
        std::cerr << "Failed to receive bytes from client or client disconnected";
        break;
      };
      RedisValue data = parser.decode(buf);
      RespType dataType = data.type;
      switch (dataType)
      {
      case RespType::Array:
        if (data.array_value.size() >= 1){
          Commands cmd{parseCommand(data.array_value[0].string_value)};
          if (cmd == ECHO){
            std::string response{parser.encodeToBulkString(data.array_value[1].string_value)};
            send(client_fd, response.c_str(), response.length(), 0);
          }
          else if (cmd == SET){
            std::string key {data.array_value[1].string_value}; 
            std::string value {data.array_value[2].string_value}; 
            globalStorage[key] = value;

            std::string response{parser.encodeToSimpleString("OK")};
            send(client_fd, response.c_str(), response.length(), 0);
          }
          else if (cmd == GET){
            std::string key {data.array_value[1].string_value}; 
            auto it = globalStorage.find(key);
            if (it == globalStorage.end()){
              send(client_fd, "$-1\r\n", strlen("$-1\r\n"), 0);
              break;
            }
            std::string value {it->second};
            std::string parsedValue {parser.encodeToBulkString(value)};
            send(client_fd, parsedValue.c_str(), parsedValue.length(), 0);
          }
          if (cmd == PING){
            const char* defaultRes{"+PONG\r\n"}; // default response
            send(client_fd, defaultRes, strlen(defaultRes), 0);
          }
        }
        break;
      default:
        break;
      }
      std::cout << "Responded" << '\n';
    }
  close(client_fd);
}

int main(int argc, char **argv) {
  // Flush after every std::cout / std::cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;
  
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
   std::cerr << "Failed to create server socket\n";
   return 1;
  }
  
  int reuse = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
    std::cerr << "setsockopt failed\n";
    return 1;
  }
  
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(6379);
  
  if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) != 0) {
    std::cerr << "Failed to bind to port 6379\n";
    return 1;
  }
  
  int connection_backlog = 5;
  if (listen(server_fd, connection_backlog) != 0) {
    std::cerr << "listen failed\n";
    return 1;
  }
  
  struct sockaddr_in client_addr;
  int client_addr_len = sizeof(client_addr);
  std::cout << "Waiting for a client to connect...\n";

  while (true){
    int client_fd {accept(server_fd, (struct sockaddr *) &client_addr, (socklen_t *) &client_addr_len)};
    std::cout << "Client connected\n";
    std::thread t(handle_client, client_fd);
    t.detach();
  }
  close(server_fd);

  return 0;
}
