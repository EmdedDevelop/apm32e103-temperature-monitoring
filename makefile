
# Инструменты сборки
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

# Имя и структура проекта
TARGET     = apm32_temp_monitor
SRC_DIR    = src
INC_DIR    = include
LINKER_DIR = linker
OBJ_DIR    = obj
BIN_DIR    = bin

LINKER_SCRIPT = $(LINKER_DIR)/linker.ld

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# Флаги компиляции
CFLAGS  = -mcpu=cortex-m3 -mthumb -Wall -O0 -g 
CFLAGS += -fdata-sections -ffunction-sections
CFLAGS += -I$(INC_DIR) -I$(SRC_DIR) 
CFLAGS += -ffreestanding -nostdlib -fno-builtin

# Флаги линковки
LDFLAGS = -mcpu=cortex-m3 -mthumb -specs=nano.specs -specs=nosys.specs
LDFLAGS += -Wl,--gc-sections -T$(LINKER_SCRIPT) -nostartfiles -Wl,-Map=$(BIN_DIR)/$(TARGET).map

# Правило сборки
all: directories $(BIN_DIR)/$(TARGET).elf $(BIN_DIR)/$(TARGET).bin $(BIN_DIR)/$(TARGET).hex

$(BIN_DIR)/$(TARGET).elf: $(OBJS)
	@echo "Linking..."
	$(CC) $(LDFLAGS) $(OBJS) -o $@
	$(SIZE) $@

$(BIN_DIR)/$(TARGET).bin: $(BIN_DIR)/$(TARGET).elf
	@echo "Creating binary..."
	$(OBJCOPY) -O binary $< $@

$(BIN_DIR)/$(TARGET).hex: $(BIN_DIR)/$(TARGET).elf
	@echo "Creating hex..."
	$(OBJCOPY) -O ihex $< $@

# Универсальное правило для компиляции ЛЮБОГО .c файла в объектный
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

directories:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR)

clean:
	@echo "Cleaning project..."
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Прошивка через утилиту st-flash
flash: all
	@which st-flash >/dev/null 2>&1 || (echo "st-flash не найден. Установите: sudo apt-get install stlink-tools" && false)
	st-flash write $(BIN_DIR)/$(TARGET).bin 0x08000000

# Вывод размера секций памяти
size: $(BIN_DIR)/$(TARGET).elf
	$(SIZE) $<

# Информация о конфигурации сборки
info:
	@echo "=== Информация о сборке ==="
	@echo "Компилятор: $(CC)"
	@echo "Файл линкера: $(LINKER_SCRIPT)"
	@echo "Обнаруженные исходники:"
	@echo "  $(SRCS)"

.PHONY: all clean flash size info directories
