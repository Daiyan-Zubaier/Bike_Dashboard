BUILD_DIR := build

PROJECT := bike_dashboard

TOOLCHAIN := cmake/arm-none-eabi-gcc.cmake

.PHONY: all
all: $(BUILD_DIR)
	@cmake --build $(BUILD_DIR)

$(BUILD_DIR):
	@echo "Creating build directory and configuring..."
	@mkdir -p $(BUILD_DIR)
	@cd $(BUILD_DIR) && cmake ..

# Build the project
.PHONY: build
build: $(BUILD_DIR)
	@cmake --build $(BUILD_DIR)

# Clean build artifacts (keeps CMake configuration)
.PHONY: clean
clean:
	@if [ -d "$(BUILD_DIR)" ]; then \
		cmake --build $(BUILD_DIR) --target clean; \
	fi

# Flash to STM32 (!Not Tested)
.PHONY: flash
flash: build
	@if command -v st-flash >/dev/null 2>&1; then \
		st-flash write $(BUILD_DIR)/$(PROJECT).bin 0x8000000; \
	else \
		echo "st-flash not found. Install stlink tools or use STM32CubeProgrammer"; \
	fi
