#include "raylib.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <string>

struct Node {
    int value;
    Node* left;
    Node* right;
    Vector2 pos;
    Node(int v) : value(v), left(nullptr), right(nullptr), pos({0, 0}) {}
};

// Construye el árbol desde las hojas hacia la raíz
Node* buildTree(std::vector<int>& leaves) {
    std::vector<Node*> currentLevel;

    // Crear nodos hoja
    for (int v : leaves)
        currentLevel.push_back(new Node(v));

    // Mientras haya más de un nodo, seguir creando niveles superiores
    while (currentLevel.size() > 1) {
        std::vector<Node*> nextLevel;
        for (size_t i = 0; i < currentLevel.size(); i += 2) {
            int sum = currentLevel[i]->value + currentLevel[i + 1]->value;
            Node* parent = new Node(sum);
            parent->left = currentLevel[i];
            parent->right = currentLevel[i + 1];
            nextLevel.push_back(parent);
        }
        currentLevel = nextLevel;
    }

    return currentLevel[0]; // Raíz
}

// Asigna posiciones para dibujar el árbol
void assignPositions(Node* root, float x, float y, float offsetX) {
    if (!root) return;
    root->pos = {x, y};
    if (root->left) assignPositions(root->left, x - offsetX, y + 100, offsetX / 1.8f);
    if (root->right) assignPositions(root->right, x + offsetX, y + 100, offsetX / 1.8f);
}

// Dibuja las líneas (ramas)
void drawEdges(Node* root) {
    if (!root) return;
    if (root->left) {
        DrawLineV(root->pos, root->left->pos, BLACK);
        drawEdges(root->left);
    }
    if (root->right) {
        DrawLineV(root->pos, root->right->pos, BLACK);
        drawEdges(root->right);
    }
}

// Dibuja los nodos
void drawNodes(Node* root, Font font) {
    if (!root) return;
    DrawCircleV(root->pos, 25, RAYWHITE);
    DrawCircleLines(root->pos.x, root->pos.y, 25, BLACK);

    std::string val = std::to_string(root->value);
    Vector2 size = MeasureTextEx(font, val.c_str(), 20, 2);
    DrawTextEx(font, val.c_str(), {root->pos.x - size.x/2, root->pos.y - size.y/2}, 20, 2, BLACK);

    drawNodes(root->left, font);
    drawNodes(root->right, font);
}

int main() {
    InitWindow(1000, 700, "Árbol Binario desde Array");
    SetTargetFPS(60);
    Font font = GetFontDefault();

    int n;
    std::cout << "Ingresa n (el árbol tendrá 2^n hojas): ";
    std::cin >> n;

    int totalLeaves = pow(2, n);
    std::vector<int> leaves(totalLeaves);
    std::cout << "Ingresa " << totalLeaves << " valores:\n";
    for (int i = 0; i < totalLeaves; ++i) {
        std::cout << "Hoja[" << i << "]: ";
        std::cin >> leaves[i];
    }

    Node* root = buildTree(leaves);
    assignPositions(root, 500, 100, 200);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        drawEdges(root);
        drawNodes(root, font);

        DrawText("Presiona ESC para salir", 20, 20, 20, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
