CC = clang-18
CFLAGS = -std=gnu17 -O2 -Iinclude # -Wall -Wextra -Werror -pedantic -Wno-unused-result -Wconversion -Wvla 
MUMSH_SRC = $(wildcard *.c) $(wildcard src/*.c)
MUMSH = mumsh
MUMSH_ASAN = mumsh_asan
MUMSHASAN_FLAGS = -DDEBUG # -g -fsanitize=address -fno-omit-frame-pointer -fno-sanitize-recover=all
MUMSH_UBSAN = mumsh_ubsan
MUMSHUBSAN_FLAGS = -DDEBUG # -g -fsanitize=undefined,integer,bounds,float-divide-by-zero,implicit-conversion,float-cast-overflow,nullability -fno-omit-frame-pointer -fno-sanitize-recover=all
MUMSH_MSAN = mumsh_msan
MUMSHMSAN_FLAGS = -DDEBUG # -g -fsanitize=memory -fno-omit-frame-pointer -fsanitize-memory-track-origins -fPIE -pie
.PHONY: clean

all: $(MUMSH) # $(MUMSH_ASAN) $(MUMSH_UBSAN) $(MUMSH_MSAN)
	@echo mumsh successfully constructed

$(MUMSH): $(MUMSH_SRC)
	$(CC) $(CFLAGS) -o $(MUMSH) $(MUMSH_SRC)

# $(MUMSH_ASAN) : $(MUMSH_SRC)
# 	$(CC) $(CFLAGS) $(MUMSH_ASAN_FLAGS) -o $(MUMSH_ASAN) $(MUMSH_SRC)

# $(MUMSH_UBSAN) : $(MUMSH_SRC)
# 	$(CC) $(CFLAGS) $(MUMSHUBSAN_FLAGS) -o $(MUMSH_UBSAN) $(MUMSH_SRC)

# $(MUMSH_MSAN) : $(MUMSH_SRC)
# 	$(CC) $(CFLAGS) $(MUMSHMSAN_FLAGS) -o $(MUMSH_MSAN) $(MUMSH_SRC)

.c.o:
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) *.o *.a *~ $(MUMSH) $(MUMSH_ASAN) $(MUMSH_UBSAN) $(MUMSH_MSAN)