CXX = g++
CXXFLAGS = -std=c++20 -I./include -I../Server-Side/include -I../SocketUtility/include -pthread
SRCS = src/main.cpp src/ClientApp.cpp src/MemberHandler.cpp src/RootAdminHandler.cpp ../SocketUtility/src/PacketSerializer.cpp ../SocketUtility/src/SocketUtils.cpp ../SocketUtility/src/ConsoleIO.cpp ../SocketUtility/src/ValidationFunctions.cpp
TARGET = bin/chatclient

all: $(TARGET)

$(TARGET): $(SRCS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -rf bin
