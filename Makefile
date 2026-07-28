# =====================
# SFML location -- installed via MSYS2 UCRT64 (pacman -S mingw-w64-ucrt-x86_64-sfml)
# =====================
SFML_DIR ?= C:/msys64/ucrt64

# =====================
# Directories
# =====================
SRC_DIR := src
BUILD_DIR := build
MY_INCLUDE_DIR := include

DEBUG_DIR := bin/debug
RELEASE_DIR := bin/release

# =====================
# Compiler
# =====================
CXX := C:/msys64/ucrt64/bin/g++.exe
CXXFLAGS := -std=c++17 -Wall -MMD -MP
INCFLAGS := -I$(SFML_DIR)/include -I$(MY_INCLUDE_DIR)
LIBFLAGS := -L$(SFML_DIR)/lib -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

# =====================
# Platform-aware commands
# =====================
ifeq ($(OS),Windows_NT)
  MKDIR_P = if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))"
  COPY_DLLS = copy /Y "$(SFML_DIR)\bin\*.dll" "$(1)\" >nul 2>&1
  COPY_DIR = xcopy /E /I /Y "$(1)" "$(2)" >nul
  REMOVE_DIR = if exist "$(1)" rmdir /S /Q "$(1)"
else
  MKDIR_P = mkdir -p "$(1)"
  COPY_DLLS = cp $(SFML_DIR)/bin/*.dll "$(1)" 2>/dev/null || true
  COPY_DIR = cp -r "$(1)" "$(2)"
  REMOVE_DIR = rm -rf "$(1)"
endif

define mkdir_p
	@$(call MKDIR_P,$(1))
endef

# =====================
# File Names (portable across Windows/MSYS shells)
# =====================
SRC := $(wildcard $(SRC_DIR)/*.cpp) \
	$(wildcard $(SRC_DIR)/core/*.cpp) \
	$(wildcard $(SRC_DIR)/entities/*.cpp) \
	$(wildcard $(SRC_DIR)/entities/platforms/*.cpp) \
	$(wildcard $(SRC_DIR)/states/*.cpp) \
	$(wildcard $(SRC_DIR)/ui/*.cpp) \
	$(wildcard $(SRC_DIR)/utils/*.cpp)
OBJ := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRC))
DEP := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.d,$(SRC))
RELEASE := $(RELEASE_DIR)/game
DEBUG := $(DEBUG_DIR)/game_debug

# =====================
# Make rules
# =====================
all: release

release: $(RELEASE)

debug: $(DEBUG)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@$(call mkdir_p,$(dir $@))
	$(CXX) $(CXXFLAGS) $(INCFLAGS) -c $< -o $@

-include $(DEP)

$(RELEASE): $(OBJ)
	@$(call mkdir_p,$(RELEASE_DIR))
	$(CXX) $(CXXFLAGS) -O2 -DNDEBUG $^ -o $@ $(LIBFLAGS)
	@$(call COPY_DLLS,$(RELEASE_DIR))
	@$(call COPY_DIR,assets,$(RELEASE_DIR)/assets)
	@$(call COPY_DIR,fonts,$(RELEASE_DIR)/fonts)
	@$(call COPY_DIR,sounds,$(RELEASE_DIR)/sounds)

$(DEBUG): $(OBJ)
	@$(call mkdir_p,$(DEBUG_DIR))
	$(CXX) $(CXXFLAGS) -g $^ -o $@ $(LIBFLAGS)
	@$(call COPY_DLLS,$(DEBUG_DIR))
	@$(call COPY_DIR,assets,$(DEBUG_DIR)/assets)
	@$(call COPY_DIR,fonts,$(DEBUG_DIR)/fonts)
	@$(call COPY_DIR,sounds,$(DEBUG_DIR)/sounds)

run: release
	./$(RELEASE)

clean:
	@$(call REMOVE_DIR,$(BUILD_DIR))
	@$(call REMOVE_DIR,$(RELEASE_DIR))
	@$(call REMOVE_DIR,$(DEBUG_DIR))

.PHONY: all release debug run clean
