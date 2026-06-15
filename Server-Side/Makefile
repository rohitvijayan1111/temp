CXX = g++
CXXFLAGS = -std=c++17 -Iinclude -I../SocketUtility/include -pthread
SRCS = $(wildcard src/*.cpp) \
       $(wildcard ../SocketUtility/src/*.cpp)
TARGET = bin/chatserver

all: $(TARGET)

$(TARGET): $(SRCS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -rf bin