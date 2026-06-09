# Makefile — Đề tài 17: Tái tạo đường cong B-spline từ ảnh đường giao thông
#   make            -> biên dịch chương trình chính (bin/bspline_lst)
#   make test       -> biên dịch + chạy unit test các module lõi
#   make run        -> chạy trên ảnh mẫu, xuất bsplinecurve.dat (DUTMod/DISCO)
#   make clean      -> xoá sản phẩm biên dịch

CC      := gcc
CSTD    := -std=c99
CFLAGS  := $(CSTD) -Wall -Wextra -O2 -Iinclude
LDLIBS  := -lm

SRC_DIR := src
OBJ_DIR := build
BIN_DIR := bin
TEST_DIR:= test

# Module lõi (toán học + I/O, không gồm main).
CORE_SRC := \
	$(SRC_DIR)/geometry.c \
	$(SRC_DIR)/image_processing.c \
	$(SRC_DIR)/pixel_extractor.c \
	$(SRC_DIR)/parameterization.c \
	$(SRC_DIR)/knot_vector.c \
	$(SRC_DIR)/basis_function.c \
	$(SRC_DIR)/least_square.c \
	$(SRC_DIR)/ordering.c \
	$(SRC_DIR)/segments.c \
	$(SRC_DIR)/bspline_lst.c \
	$(SRC_DIR)/disco_io.c

APP_SRC := $(CORE_SRC) $(SRC_DIR)/main_lst.c

# ---- Chương trình chính --------------------------------------------------
all: $(BIN_DIR)/bspline_lst

$(BIN_DIR)/bspline_lst: $(APP_SRC) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(APP_SRC) -o $@ $(LDLIBS)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# ---- Unit test (module lõi tái sử dụng) ----------------------------------
TESTS := test_geometry test_parameterization test_knot_vector \
         test_basis_function test_least_square test_segments test_bspline_lst

test: $(addprefix $(OBJ_DIR)/,$(TESTS))
	@echo "==== Chay unit test ===="
	@fail=0; for t in $(TESTS); do \
		echo "-> $$t"; ./$(OBJ_DIR)/$$t || fail=1; \
	done; \
	if [ $$fail -eq 0 ]; then echo "==== TAT CA TEST DAT ===="; \
	else echo "==== CO TEST HONG ===="; exit 1; fi

$(OBJ_DIR)/test_%: $(TEST_DIR)/test_%.c $(CORE_SRC) | $(OBJ_DIR)
	$(CC) $(CFLAGS) -I$(TEST_DIR) $< $(CORE_SRC) -o $@ $(LDLIBS)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# ---- Chạy ----------------------------------------------------------------
run: all
	./$(BIN_DIR)/bspline_lst data/input/road.png -n 20 -d 3

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: all test run clean
