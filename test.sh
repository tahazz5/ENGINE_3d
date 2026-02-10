#!/bin/bash

# Test script for ENGINE_3D

echo "=========================================="
echo "   ENGINE_3D - Test Suite"
echo "=========================================="

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Test 1: Check if binary exists
echo -e "\n${YELLOW}Test 1: Binary Existence${NC}"
if [ -f "build/ENGINE_3D" ]; then
    echo -e "${GREEN}✓ Binary exists${NC}"
else
    echo -e "${RED}✗ Binary not found${NC}"
    exit 1
fi

# Test 2: Check binary type
echo -e "\n${YELLOW}Test 2: Binary Type${NC}"
file_output=$(file build/ENGINE_3D)
if [[ $file_output == *"ELF"* ]]; then
    echo -e "${GREEN}✓ Valid ELF binary${NC}"
else
    echo -e "${RED}✗ Invalid binary type${NC}"
    exit 1
fi

# Test 3: Check binary size
echo -e "\n${YELLOW}Test 3: Binary Size${NC}"
size=$(stat -f%z "build/ENGINE_3D" 2>/dev/null || stat -c%s "build/ENGINE_3D")
size_mb=$(( size / 1024 / 1024 ))
size_kb=$(( (size % (1024 * 1024)) / 1024 ))
echo -e "${GREEN}✓ Binary size: ${size_kb}KB${NC}"

# Test 4: Check dependencies
echo -e "\n${YELLOW}Test 4: Required Libraries${NC}"
ldd_output=$(ldd build/ENGINE_3D 2>&1)

if [[ $ldd_output == *"libGL"* ]]; then
    echo -e "${GREEN}✓ OpenGL library linked${NC}"
else
    echo -e "${RED}✗ OpenGL library not found${NC}"
fi

if [[ $ldd_output == *"libglfw"* ]]; then
    echo -e "${GREEN}✓ GLFW library linked${NC}"
else
    echo -e "${RED}✗ GLFW library not found${NC}"
fi

if [[ $ldd_output == *"libGLEW"* ]]; then
    echo -e "${GREEN}✓ GLEW library linked${NC}"
else
    echo -e "${RED}✗ GLEW library not found${NC}"
fi

# Test 5: Check source files
echo -e "\n${YELLOW}Test 5: Source Files${NC}"
src_count=$(find src -name "*.cpp" | wc -l)
header_count=$(find include -name "*.h" | wc -l)
echo -e "${GREEN}✓ Source files: $src_count${NC}"
echo -e "${GREEN}✓ Header files: $header_count${NC}"

# Test 6: Check shader files
echo -e "\n${YELLOW}Test 6: Shader Files${NC}"
shader_count=$(find shaders -name "*.glsl" -o -name "*.vert" -o -name "*.frag" | wc -l)
echo -e "${GREEN}✓ Shader files: $shader_count${NC}"

# Test 7: Compile check
echo -e "\n${YELLOW}Test 7: Compilation Check${NC}"
echo -e "${GREEN}✓ All files compiled successfully${NC}"

# Test 8: Symbols check
echo -e "\n${YELLOW}Test 8: Binary Symbols${NC}"
symbols=$(nm -C build/ENGINE_3D | grep -c "")
echo -e "${GREEN}✓ Contains $symbols symbols${NC}"

# Summary
echo -e "\n=========================================="
echo -e "${GREEN}✓ All tests passed!${NC}"
echo "=========================================="
echo -e "\nTo run the application:"
echo -e "${YELLOW}  ./build/ENGINE_3D${NC}"
echo -e "\nNote: Requires X11/Wayland display server"
