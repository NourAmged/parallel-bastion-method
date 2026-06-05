GXX = g++
GFLAGS = -fopenmp
TARGET = root_find
SRC = root_find.cpp

$(TARGET): $(SRC) 
	@$(GXX) $(GFLAGS) $(SRC) -o $(TARGET)

clean: $(TARGET)
	@rm $(TARGET)
