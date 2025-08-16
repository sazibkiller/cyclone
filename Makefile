# Compiler and flags
CXX = g++

# আমাদের নিজেদের তৈরি করা secp256k1 লাইব্রেরির পাথ
SECP_DIR = ../secp256k1

CXXFLAGS = -std=c++17 -O3 -Wall -Iinclude -I$(SECP_DIR)/include -march=armv8-a+crypto+simd -g

# LDFLAGS এখন খালি থাকবে
LDFLAGS = 

# আমাদের তৈরি করা স্ট্যাটিক লাইব্রেরি ফাইলের সম্পূর্ণ পাথ
SECP_STATIC_LIB = $(SECP_DIR)/.libs/libsecp256k1.a

# সিস্টেমের অন্যান্য প্রয়োজনীয় লাইব্রেরি
LIBS = -lpthread

# Directories
SRCDIR = src
INCDIR = include

# Find all source files
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS = $(SOURCES:.cpp=.o)

# Executable name
EXECUTABLE = cyclone

# Default rule
all: $(EXECUTABLE)

# Linking rule চূড়ান্তভাবে আপডেট করা হয়েছে
$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(SECP_STATIC_LIB) $(LIBS)

# Compilation rule
$(SRCDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean rule
clean:
	rm -f $(SRCDIR)/*.o $(EXECUTABLE) checkpoint_p*.dat

.PHONY: all clean
