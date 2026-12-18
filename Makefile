# =========================================================================== #
# Configuration                                                               #
# =========================================================================== #

CC = gcc
TARGET = paper-folder
EXE = $(if $(COMSPEC),.exe,)

CFLAGS = -std=c11
CFLAGS += -DREAL_TYPE=double
CFLAGS += -Wall -Wextra

RELEASE ?= 0
ifeq ($(RELEASE), 1)
	CFLAGS += -O3 -DNDEBUG -s
else
	CFLAGS += -O2
endif

# =========================================================================== #
# Dependencies                                                                #
# =========================================================================== #

SOURCES_DIRECTORY = sources
CFLAGS += -I$(SOURCES_DIRECTORY)

THIRDPARTY_DIRECTORY = thirdparty
CFLAGS += -I$(THIRDPARTY_DIRECTORY) \
	-I$(THIRDPARTY_DIRECTORY)/xoshiro \
	-I$(THIRDPARTY_DIRECTORY)/yyjson \
	-I$(THIRDPARTY_DIRECTORY)/nanosvg \
	-I$(THIRDPARTY_DIRECTORY)/triangle \
	-I$(THIRDPARTY_DIRECTORY)/tiny_obj

LDFLAGS =
LDLIBS = -lm

# WARNING: Triangle library is designed for double precision
$(THIRDPARTY_DIRECTORY)/triangle/triangle.o: \
	CFLAGS += -DTRILIBRARY -DREAL=double -DANSI_DECLARATORS -DNO_TIMER -w

$(THIRDPARTY_DIRECTORY)/tiny_obj/%.o: \
	CFLAGS += -std=c11 -w

# =========================================================================== #
# Sources                                                                     #
# =========================================================================== #

C_SOURCES_ALL = $(wildcard \
	$(SOURCES_DIRECTORY)/*.c \
	$(SOURCES_DIRECTORY)/*/*.c \
	$(SOURCES_DIRECTORY)/*/*/*.c \
	$(SOURCES_DIRECTORY)/*/*/*/*.c)

C_SOURCES_ALL += $(wildcard \
	$(THIRDPARTY_DIRECTORY)/*.c \
	$(THIRDPARTY_DIRECTORY)/*/*.c \
	$(THIRDPARTY_DIRECTORY)/*/*/*.c \
	$(THIRDPARTY_DIRECTORY)/*/*/*/*.c)

C_SOURCES_ALL_WITHOUT_XOSHIRO = $(filter-out \
	$(THIRDPARTY_DIRECTORY)/xoshiro/%, \
	$(C_SOURCES_ALL))

C_SOURCES = $(C_SOURCES_ALL_WITHOUT_XOSHIRO)
C_OBJECTS = $(C_SOURCES:.c=.o)

# =========================================================================== #
# Compiling                                                                   #
# =========================================================================== #

.PHONY: all clean

all: $(TARGET)$(EXE)

$(TARGET)$(EXE): $(C_OBJECTS)
	@$(CC) $(CFLAGS) $(LDFLAGS) $(C_OBJECTS) \
		-o $@ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -f $(C_OBJECTS) $(TARGET)$(EXE)
	@rm -rf "test-output"
