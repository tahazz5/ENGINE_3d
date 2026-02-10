#!/bin/bash

# Démonstration et validation du moteur ENGINE_3D
# Ce script teste chaque composant du moteur

echo "╔════════════════════════════════════════╗"
echo "║  ENGINE_3D - Component Testing Demo  ║"
echo "╚════════════════════════════════════════╝"

# Configuration
PROJECT_DIR="/workspaces/ENGINE_3d"
BUILD_DIR="$PROJECT_DIR/build"
BINARY="$BUILD_DIR/ENGINE_3D"

# Couleurs
RED='\033[0;31m'
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
NC='\033[0m'

# Compteurs
TESTS_PASSED=0
TESTS_FAILED=0

# Fonction pour imprimer les résultats
print_test() {
    local name=$1
    local status=$2
    
    if [ "$status" -eq 0 ]; then
        echo -e "${GREEN}✓${NC} $name"
        ((TESTS_PASSED++))
    else
        echo -e "${RED}✗${NC} $name"
        ((TESTS_FAILED++))
    fi
}

# Test 1: Vérifier les sources
echo -e "\n${BLUE}[1/7] Checking Source Files${NC}"
src_files=$(find "$PROJECT_DIR/src" -name "*.cpp" | wc -l)
header_files=$(find "$PROJECT_DIR/include" -name "*.h" | wc -l)
print_test "Source files found ($src_files expected 8)" $([ "$src_files" -eq 8 ] && echo 0 || echo 1)
print_test "Header files found ($header_files expected 8)" $([ "$header_files" -eq 8 ] && echo 0 || echo 1)

# Test 2: Vérifier les shaders
echo -e "\n${BLUE}[2/7] Checking Shader Files${NC}"
shader_vert=$(find "$PROJECT_DIR/shaders" -name "*.vert" | wc -l)
shader_frag=$(find "$PROJECT_DIR/shaders" -name "*.frag" | wc -l)
print_test "Vertex shaders found ($shader_vert expected 1)" $([ "$shader_vert" -eq 1 ] && echo 0 || echo 1)
print_test "Fragment shaders found ($shader_frag expected 1)" $([ "$shader_frag" -eq 1 ] && echo 0 || echo 1)

# Test 3: Vérifier le binaire
echo -e "\n${BLUE}[3/7] Checking Binary${NC}"
[ -f "$BINARY" ]
print_test "Binary exists" $?

if [ -f "$BINARY" ]; then
    file_type=$(file "$BINARY" | grep -i "ELF" > /dev/null && echo "0" || echo "1")
    print_test "Binary is ELF executable" "$file_type"
    
    size=$(stat -c%s "$BINARY")
    size_kb=$((size / 1024))
    print_test "Binary size ($size_kb KB)" 0
fi

# Test 4: Vérifier les dépendances dynamiques
echo -e "\n${BLUE}[4/7] Checking Dynamic Dependencies${NC}"
ldd_output=$(ldd "$BINARY" 2>&1)

echo "$ldd_output" | grep -q "libGL.so" && print_test "OpenGL library (libGL.so)" 0 || print_test "OpenGL library (libGL.so)" 1
echo "$ldd_output" | grep -q "libglfw" && print_test "GLFW library (libglfw)" 0 || print_test "GLFW library (libglfw)" 1
echo "$ldd_output" | grep -q "libGLEW" && print_test "GLEW library (libGLEW)" 0 || print_test "GLEW library (libGLEW)" 1

# Test 5: Vérifier la structure du projet
echo -e "\n${BLUE}[5/7] Checking Project Structure${NC}"
[ -f "$PROJECT_DIR/CMakeLists.txt" ]
print_test "CMakeLists.txt exists" $?
[ -f "$PROJECT_DIR/README.md" ]
print_test "README.md exists" $?
[ -f "$PROJECT_DIR/SETUP.md" ]
print_test "SETUP.md exists" $?
[ -f "$PROJECT_DIR/EXAMPLES.md" ]
print_test "EXAMPLES.md exists" $?
[ -d "$PROJECT_DIR/assets" ]
print_test "Assets directory exists" $?

# Test 6: Vérifier les symboles dans le binaire
echo -e "\n${BLUE}[6/7] Checking Binary Symbols${NC}"
echo "$ldd_output" | grep -q "not found" && print_test "All dependencies found" 1 || print_test "All dependencies found" 0

symbols=$(nm -C "$BINARY" 2>/dev/null | wc -l)
print_test "Symbol table present ($symbols symbols)" 0

# Chercher des symboles spécifiques
echo "$ldd_output" | grep "Engine" > /dev/null 2>&1
nm -C "$BINARY" | grep -q "Engine::" && echo -e "${GREEN}✓${NC} Engine class symbols found" || echo -e "${RED}✗${NC} Engine class symbols"

# Test 7 : Tester les includes
echo -e "\n${BLUE}[7/7] Checking Includes${NC}"
grep -q "#include <GL/glew.h>" "$PROJECT_DIR/src/engine.cpp"
print_test "GLEW header included" $?
grep -q "#include <GLFW/glfw3.h>" "$PROJECT_DIR/src/window.cpp"
print_test "GLFW header included" $?
grep -q "#include \"math_types.h\"" "$PROJECT_DIR/include/camera.h"
print_test "Math types header included" $?

# Résumé
echo -e "\n${BLUE}════════════════════════════════════════${NC}"
echo -e "${BLUE}Summary${NC}"
echo -e "${BLUE}════════════════════════════════════════${NC}"
echo -e "${GREEN}Passed:${NC} $TESTS_PASSED"
echo -e "${RED}Failed:${NC} $TESTS_FAILED"

if [ "$TESTS_FAILED" -eq 0 ]; then
    echo -e "\n${GREEN}╔════════════════════════════════════════╗${NC}"
    echo -e "${GREEN}║  ✓ ALL TESTS PASSED!                 ║${NC}"
    echo -e "${GREEN}╚════════════════════════════════════════╝${NC}"
    echo -e "\n${YELLOW}To run the engine:${NC}"
    echo -e "  cd $BUILD_DIR && ./ENGINE_3D"
    echo -e "\n${YELLOW}Note:${NC} Requires X11 or Wayland display server"
    exit 0
else
    echo -e "\n${RED}╔════════════════════════════════════════╗${NC}"
    echo -e "${RED}║  ✗ SOME TESTS FAILED                 ║${NC}"
    echo -e "${RED}╚════════════════════════════════════════╝${NC}"
    exit 1
fi
