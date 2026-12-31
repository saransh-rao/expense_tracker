CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
TARGET   = app
SRCS     = src/main.cpp src/Expense.cpp src/ExpenseTracker.cpp
HEADERS  = include/Expense.h include/ExpenseTracker.h

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o src/*.o