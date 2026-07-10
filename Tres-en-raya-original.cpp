#include <iostream>
#include <string>

using namespace std;

char tablero[3][3] = { {'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'} };
char jugadorActual = 'X';

// Función limpia para dibujar el tablero (sin comandos raros de sistema)
void dibujarTablero() {
    cout << "\n---------------------" << endl;
    cout << "=== TRES EN RAYA ===" << endl;
    cout << "---------------------" << endl;
    cout << " " << tablero[0][0] << " | " << tablero[0][1] << " | " << tablero[0][2] << endl;
    cout << "---|---|---" << endl;
    cout << " " << tablero[1][0] << " | " << tablero[1][1] << " | " << tablero[1][2] << endl;
    cout << "---|---|---" << endl;
    cout << " " << tablero[2][0] << " | " << tablero[2][1] << " | " << tablero[2][2] << endl;
    cout << "---------------------\n" << endl;
}

bool verificarGanador() {
    for (int i = 0; i < 3; i++) {
        if (tablero[i][0] == tablero[i][1] && tablero[i][1] == tablero[i][2]) return true;
        if (tablero[0][i] == tablero[1][i] && tablero[1][i] == tablero[2][i]) return true;
    }
    if (tablero[0][0] == tablero[1][1] && tablero[1][1] == tablero[2][2]) return true;
    if (tablero[0][2] == tablero[1][1] && tablero[1][1] == tablero[2][0]) return true;
    return false;
}

bool colocarMarca(int casilla) {
    int fila = (casilla - 1) / 3;
    int col = (casilla - 1) % 3;

    if (tablero[fila][col] != 'X' && tablero[fila][col] != 'O') {
        tablero[fila][col] = jugadorActual;
        return true;
    }
    return false;
}

void cambiarJugador() {
    jugadorActual = (jugadorActual == 'X') ? 'O' : 'X';
}

int main() {
    string entrada;
    int casilla;
    int turnos = 0;
    bool juegoTerminado = false;

    while (!juegoTerminado && turnos < 9) {
        dibujarTablero();
        cout << "Jugador " << jugadorActual << ", elige una casilla (1-9) o escribe 'salir': ";
        cin >> entrada;

        // 1. Control de salida voluntaria
        if (entrada == "salir" || entrada == "exit" || entrada == "SALIR" || entrada == "EXIT") {
            cout << "\n[INFO] Saliste del juego. ¡Gracias por jugar!\n" << endl;
            break; 
        }

        // 2. Validación estricta: ¿Es un solo carácter y está entre '1' y '9'?
        if (entrada.length() == 1 && entrada[0] >= '1' && entrada[0] <= '9') {
            casilla = entrada[0] - '0'; // Conversión de char a int
        } else {
            cout << "\n>>> [ERROR] Tecla no valida. Intente con un numero del 1 al 9. <<<\n" << endl;
            continue; // Regresa al inicio del bucle de inmediato
        }

        // 3. Verificar si la casilla está libre
        if (!colocarMarca(casilla)) {
            cout << "\n>>> [AVISO] Esa casilla ya esta ocupada. Intenta de nuevo. <<<\n" << endl;
            continue;
        }

        turnos++;
        
        if (verificarGanador()) {
            dibujarTablero();
            cout << "¡Felicidades! El jugador " << jugadorActual << " ha ganado.\n" << endl;
            juegoTerminado = true;
        } else if (turnos == 9) {
            dibujarTablero();
            cout << "¡Es un empate!\n" << endl;
        } else {
            cambiarJugador();
        }
    }

    return 0;
}