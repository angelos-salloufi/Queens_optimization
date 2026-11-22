CXX = g++
CXXFLAGS = -O2 -std=c++17
LDFLAGS = -ltbb
TARGET = queens_tbb
SRC = queens_tbb.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)