CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

TARGET  = university_system
SRCDIR  = src
SRCS    = $(SRCDIR)/Person.cpp \
          $(SRCDIR)/Student.cpp \
          $(SRCDIR)/Faculty.cpp \
          $(SRCDIR)/Staff.cpp \
          $(SRCDIR)/GraduateStudent.cpp \
          $(SRCDIR)/TeachingAssistant.cpp \
          $(SRCDIR)/Department.cpp \
          $(SRCDIR)/Course.cpp \
          $(SRCDIR)/University.cpp \
          $(SRCDIR)/main.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
