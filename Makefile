CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Iinclude

SRCS = src/main.c src/ui.c src/storage.c src/auth.c src/products.c src/suppliers.c src/transactions.c src/reports.c
TEST_SRCS = tests/test_ims.c src/ui.c src/storage.c src/auth.c src/products.c src/suppliers.c src/transactions.c src/reports.c

ifeq ($(OS),Windows_NT)
    EXE = ims.exe
    TEST_EXE = test_ims.exe
else
    EXE = ims
    TEST_EXE = test_ims
endif

all: $(EXE)

$(EXE): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(EXE)

test: $(TEST_SRCS)
	$(CC) $(CFLAGS) $(TEST_SRCS) -o $(TEST_EXE)
	./$(TEST_EXE)

clean:
	rm -f $(EXE) $(TEST_EXE)
