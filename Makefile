CXX = g++
CXXFLAGS = -D_DEBUG -ggdb3 -std=c++17 -O0 -Wall -Wextra -I/usr/include/ \
           -Weffc++ -Wcast-align -Wcast-qual -Wchar-subscripts \
           -Wconversion -Wctor-dtor-privacy -Wempty-body -Wfloat-equal \
           -Wformat-nonliteral -Wformat-security -Wformat=2 -Winline \
           -Wlogical-op -Wnon-virtual-dtor -Woverloaded-virtual \
           -Wpointer-arith -Winit-self -Wredundant-decls -Wshadow \
           -Wsign-conversion -Wstrict-null-sentinel -Wstrict-overflow=2 \
           -Wsuggest-final-methods -Wsuggest-final-types -Wsuggest-override \
           -Wswitch-default -Wundef -Wunreachable-code \
           -Wunused -Wuseless-cast -Wvariadic-macros \
           -Wno-missing-field-initializers -Wno-narrowing \
           -Wno-old-style-cast -Wstack-protector -fcheck-new \
           -fsized-deallocation -fstack-protector -fstrict-overflow \
           -fno-omit-frame-pointer -pie -fPIE -Werror=vla \
           -fsanitize=address,undefined,leak,bounds \
           -fsanitize-address-use-after-scope \
           -fno-optimize-sibling-calls

INCLUDE_DIRS = -IHeaders -I/common -IHeaders/Stack

LDFLAGS = -pie -fPIE \
          -fsanitize=address,undefined,leak,bounds \
          -fsanitize-address-use-after-scope \
          -fno-optimize-sibling-calls

TARGET = lang
OBJS = $(PTO)file_read.o $(PTO)main.o $(PTO)tokenizator.o $(PTO)parser.o $(PTO)stack_protection.o $(PTO)stack_operations.o $(PTO)scope.o $(PTO)dump.o 
PTS = Source/
PTSS = Source/Stack/
PTO = Obj/
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) $(CXXFLAGS) $(LDFLAGS) -o $(TARGET)

$(PTO)file_read.o: $(PTS)file_read.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS) -c $(PTS)file_read.cpp -o $(PTO)file_read.o

$(PTO)main.o: $(PTS)main.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS) -c $(PTS)main.cpp -o $(PTO)main.o

$(PTO)tokenizator.o: $(PTS)tokenizator.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS) -c $(PTS)tokenizator.cpp -o $(PTO)tokenizator.o

$(PTO)parser.o: $(PTS)parser.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS) -c $(PTS)parser.cpp -o $(PTO)parser.o

$(PTO)stack_operations.o: $(PTSS)stack_operations.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS) -c $(PTSS)stack_operations.cpp -o $(PTO)stack_operations.o

$(PTO)stack_protection.o: $(PTSS)stack_protection.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS) -c $(PTSS)stack_protection.cpp -o $(PTO)stack_protection.o

$(PTO)scope.o: $(PTS)scope.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS) -c $(PTS)scope.cpp -o $(PTO)scope.o

$(PTO)dump.o: $(PTS)dump.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS) -c $(PTS)dump.cpp -o $(PTO)dump.o

clean:
	rm -rf $(PTO)*.o *.exe *.dmp *.log *.log.dmp *.exe.log.dmp $(TARGET)

png_clean:
	rm -rf  photo/*.png
# Дополнительная цель для запуска с переменными окружения ASAN
.PHONY: all clean run debug png_clean