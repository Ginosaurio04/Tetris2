#include <iostream>
#include <vector>
#include <windows.h>
#include <ctime>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <conio.h>  // Esta versión de conio.h sí funciona en 64-bit

using namespace std;

// Dimensiones del tablero
const int WIDTH = 30;
const int HEIGHT = 40;

// Piezas del Tetris
const vector<vector<vector<int>>> PIEZAS = {
    // I
    {
        {0,0,0,0},
        {1,1,1,1},
        {0,0,0,0},
        {0,0,0,0}
    },
    // O
    {
        {1,1},
        {1,1}
    },
    // T
    {
        {0,1,0},
        {1,1,1},
        {0,0,0}
    },
    // S
    {
        {0,1,1},
        {1,1,0},
        {0,0,0}
    },
    // Z
    {
        {1,1,0},
        {0,1,1},
        {0,0,0}
    },
    // J
    {
        {1,0,0},
        {1,1,1},
        {0,0,0}
    },
    // L
    {
        {0,0,1},
        {1,1,1},
        {0,0,0}
    }
};

class Tetris {
private:
    vector<vector<int>> tablero;
    vector<vector<int>> piezaActual;
    int piezaX, piezaY;
    int tipoPiezaActual;
    int puntuacion;
    bool juegoActivo;

    void inicializarTablero() {
        tablero.resize(HEIGHT, vector<int>(WIDTH, 0));
    }

    void nuevaPieza() {
        tipoPiezaActual = rand() % PIEZAS.size();
        piezaActual = PIEZAS[tipoPiezaActual];
        piezaX = WIDTH / 2 - piezaActual[0].size() / 2;
        piezaY = 0;

        // Verificar game over
        if (!esMovimientoValido()) {
            juegoActivo = false;
        }
    }

    bool esMovimientoValido(int offsetX = 0, int offsetY = 0, const vector<vector<int>>& pieza = {}) {
        const vector<vector<int>>& piezaAUsar = pieza.empty() ? piezaActual : pieza;

        for (int y = 0; y < piezaAUsar.size(); y++) {
            for (int x = 0; x < piezaAUsar[y].size(); x++) {
                if (piezaAUsar[y][x]) {
                    int nuevoX = piezaX + x + offsetX;
                    int nuevoY = piezaY + y + offsetY;

                    if (nuevoX < 0 || nuevoX >= WIDTH || nuevoY >= HEIGHT) {
                        return false;
                    }
                    if (nuevoY >= 0 && tablero[nuevoY][nuevoX]) {
                        return false;
                    }
                }
            }
        }
        return true;
    }

    void fijarPieza() {
        for (int y = 0; y < piezaActual.size(); y++) {
            for (int x = 0; x < piezaActual[y].size(); x++) {
                if (piezaActual[y][x]) {
                    if (piezaY + y >= 0) {
                        tablero[piezaY + y][piezaX + x] = tipoPiezaActual + 1;
                    }
                }
            }
        }
        limpiarLineas();
        nuevaPieza();
    }

    void limpiarLineas() {
        int lineasCompletadas = 0;

        for (int y = HEIGHT - 1; y >= 0; y--) {
            bool lineaCompleta = true;
            for (int x = 0; x < WIDTH; x++) {
                if (tablero[y][x] == 0) {
                    lineaCompleta = false;
                    break;
                }
            }

            if (lineaCompleta) {
                lineasCompletadas++;
                // Mover todas las líneas hacia abajo
                for (int y2 = y; y2 > 0; y2--) {
                    for (int x = 0; x < WIDTH; x++) {
                        tablero[y2][x] = tablero[y2 - 1][x];
                    }
                }
                // Limpiar la línea superior
                for (int x = 0; x < WIDTH; x++) {
                    tablero[0][x] = 0;
                }
                y++; // Revisar la misma posición otra vez
            }
        }

        // Actualizar puntuación
        switch (lineasCompletadas) {
        case 1: puntuacion += 100; break;
        case 2: puntuacion += 300; break;
        case 3: puntuacion += 500; break;
        case 4: puntuacion += 800; break;
        }
    }

    vector<vector<int>> rotarPieza(const vector<vector<int>>& pieza) {
        int size = pieza.size();
        vector<vector<int>> rotada(size, vector<int>(size, 0));

        for (int y = 0; y < size; y++) {
            for (int x = 0; x < size; x++) {
                rotada[x][size - 1 - y] = pieza[y][x];
            }
        }
        return rotada;
    }

public:
    Tetris() : puntuacion(0), juegoActivo(true) {
        srand(static_cast<unsigned int>(time(nullptr)));
        inicializarTablero();
        nuevaPieza();
    }

    void dibujar() {
        system("cls");

        cout << "TETRIS - Puntuacion: " << puntuacion << endl;
        cout << "Controles: A(izq), D(der), S(bajar), W(rotar), Q(salir)" << endl;
        cout << "+";
        for (int x = 0; x < WIDTH; x++) cout << "-";
        cout << "+" << endl;

        for (int y = 0; y < HEIGHT; y++) {
            cout << "|";
            for (int x = 0; x < WIDTH; x++) {
                bool esPiezaActual = false;

                // Dibujar pieza actual
                for (int py = 0; py < piezaActual.size(); py++) {
                    for (int px = 0; px < piezaActual[py].size(); px++) {
                        if (piezaActual[py][px] &&
                            piezaY + py == y &&
                            piezaX + px == x) {
                            esPiezaActual = true;
                            break;
                        }
                    }
                    if (esPiezaActual) break;
                }

                if (esPiezaActual) {
                    cout << "#";
                }
                else if (tablero[y][x]) {
                    cout << "#";
                }
                else {
                    cout << " ";
                }
            }
            cout << "|" << endl;
        }

        cout << "+";
        for (int x = 0; x < WIDTH; x++) cout << "-";
        cout << "+" << endl;

        if (!juegoActivo) {
            cout << "GAME OVER!" << endl;
            cout << "Puntuacion final: " << puntuacion << endl;
        }
    }

    void actualizar() {
        if (!juegoActivo) return;

        // Movimiento automático hacia abajo
        if (esMovimientoValido(0, 1)) {
            piezaY++;
        }
        else {
            fijarPieza();
        }
    }

    void moverIzquierda() {
        if (esMovimientoValido(-1, 0)) {
            piezaX--;
        }
    }

    void moverDerecha() {
        if (esMovimientoValido(1, 0)) {
            piezaX++;
        }
    }

    void moverAbajo() {
        if (esMovimientoValido(0, 1)) {
            piezaY++;
        }
        else {
            fijarPieza();
        }
    }

    void rotar() {
        vector<vector<int>> piezaRotada = rotarPieza(piezaActual);
        if (esMovimientoValido(0, 0, piezaRotada)) {
            piezaActual = piezaRotada;
        }
    }

    bool estaActivo() const {
        return juegoActivo;
    }
};

// Función para leer input sin bloquear
bool isKeyPressed(int key) {
    return GetAsyncKeyState(key) & 0x8000;
}

int main() {
    Tetris juego;

    // Configurar la velocidad del juego
    int velocidad = 500; // milisegundos
    auto ultimoMovimiento = chrono::steady_clock::now();
    auto ultimoInput = chrono::steady_clock::now();
    int inputDelay = 100; // delay entre inputs para evitar movimientos demasiado rápidos

    cout << "Bienvenido a Tetris!" << endl;
    cout << "Presiona cualquier tecla para comenzar..." << endl;
    _getch();

    while (juego.estaActivo()) {
        auto ahora = chrono::steady_clock::now();
        auto tiempoTranscurrido = chrono::duration_cast<chrono::milliseconds>(ahora - ultimoMovimiento).count();
        auto tiempoInput = chrono::duration_cast<chrono::milliseconds>(ahora - ultimoInput).count();

        // Control de velocidad del juego
        if (tiempoTranscurrido > velocidad) {
            juego.actualizar();
            ultimoMovimiento = ahora;
        }

        // Controles del teclado con GetAsyncKeyState (más confiable en 64-bit)
        if (tiempoInput > inputDelay) {
            if (isKeyPressed('A') || isKeyPressed(VK_LEFT)) {
                juego.moverIzquierda();
                ultimoInput = ahora;
            }
            else if (isKeyPressed('D') || isKeyPressed(VK_RIGHT)) {
                juego.moverDerecha();
                ultimoInput = ahora;
            }
            else if (isKeyPressed('S') || isKeyPressed(VK_DOWN)) {
                juego.moverAbajo();
                ultimoInput = ahora;
            }
            else if (isKeyPressed('W') || isKeyPressed(VK_UP)) {
                juego.rotar();
                ultimoInput = ahora;
            }
            else if (isKeyPressed('Q')) {
                return 0;
            }
        }

        // También verificar _kbhit para inputs inmediatos
        if (_kbhit()) {
            char tecla = _getch();
            switch (tolower(tecla)) {
            case 'a': juego.moverIzquierda(); break;
            case 'd': juego.moverDerecha(); break;
            case 's': juego.moverAbajo(); break;
            case 'w': juego.rotar(); break;
            case 'q': return 0;
            }
        }

        juego.dibujar();
        this_thread::sleep_for(chrono::milliseconds(16)); // ~60 FPS
    }

    // Mostrar pantalla final
    juego.dibujar();
    cout << "Presiona cualquier tecla para salir..." << endl;
    _getch();

    return 0;
}