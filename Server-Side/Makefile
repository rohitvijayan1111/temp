CXX = g++
CXXFLAGS = -std=c++20 -Iinclude -I../SocketUtility/include -pthread
SRCS = src/main.cpp src/ChatServer.cpp src/EPollManager.cpp src/MessageService.cpp src/AuthService.cpp src/RequestDispatcher.cpp src/SessionManager.cpp ../SocketUtility/src/PacketSerializer.cpp ../SocketUtility/src/SocketUtils.cpp ../SocketUtility/src/ConsoleIO.cpp ../SocketUtility/src/ValidationFunctions.cpp src/ThreadPool.cpp
TARGET = bin/chatserver

all: $(TARGET)

$(TARGET): $(SRCS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -rf bin