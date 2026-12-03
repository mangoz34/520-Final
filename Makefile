CXX ?= g++
ENVIRO_INCLUDE ?= /usr/local/src/enviro/server/include
CHIPMUNK_INCLUDE ?= /usr/local/src/Chipmunk2D/include/chipmunk
CPPFLAGS += -I$(ENVIRO_INCLUDE) -I$(CHIPMUNK_INCLUDE)
CXXFLAGS ?= -O2 -g
CXXFLAGS += -std=c++17 -fPIC -Wno-psabi

sources := $(wildcard src/*.cc)
plugins := $(patsubst src/%.cc,lib/%.so,$(sources))

.PHONY: all clean
all: $(plugins)

lib:
	mkdir -p $@

lib/%.so: src/%.cc | lib
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -MF $(@:.so=.d) -shared $(LDFLAGS) $< -o $@

clean:
	$(RM) lib/*.so lib/*.d

-include $(plugins:.so=.d)
