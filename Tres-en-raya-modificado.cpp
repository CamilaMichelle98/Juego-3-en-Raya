#include <iostream>
#include <string>
#include <cctype> 
using namespace std;
char tablero[3][3] = { {'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'} };
char jugadorActual; // Se definira dinamicamente con la inicial del jugador de turno
// Variables para guardar los nombres e iniciales de los jugadores
string nombre1, nombre2;
char inicial1, inicial2;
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
    // Ahora verifica que la casilla no este ocupada por ninguna de las dos iniciales personalizadas
    if (tablero[fila][col] != inicial1 && tablero[fila][col] != inicial2) {
        tablero[fila][col] = jugadorActual;
        return true;
    }
    return false;
}
// Cambia el turno alternando entre la inicial 1 y la inicial 2
void cambiarJugador() {
    jugadorActual = (jugadorActual == inicial1) ? inicial2 : inicial1;
}
// Devuelve el nombre del jugador que tiene el turno actual
string obtenerNombreActual() {
    return (jugadorActual == inicial1) ? nombre1 : nombre2;
}
int main() {
    // 1. Pedir los datos de los jugadores antes de empezar
    cout << "=== CONFIGURACION DE JUGADORES ===" << endl;
    cout << "Nombre del Jugador 1: ";
    cin >> nombre1;
    // Obtenemos la primera letra y la transformamos obligatoriamente a mayúscula
    inicial1 = toupper(nombre1[0]); 
    cout << "Nombre del Jugador 2: ";
    cin >> nombre2;
    inicial2 = toupper(nombre2[0]);
    // Validación extra: ¿Qué pasa si ambos nombres empiezan con la misma letra?
    if (inicial1 == inicial2) {
        cout << "\n[AVISO] Ambos nombres empiezan con '" << inicial1 << "'. " << endl;
        cout << "Para el Jugador 2 (" << nombre2 << ") se usara la 'X' para no confundirse." << endl;
        inicial2 = 'X';
    }
    // El jugador 1 siempre inicia el juego
    jugadorActual = inicial1; 
    string entrada;
    int casilla;
    int turnos = 0;
    bool juegoTerminado = false;
    // 2. Bucle principal del juego
    while (!juegoTerminado && turnos < 9) {
        dibujarTablero();
        cout << "Turno de " << obtenerNombreActual() << " (" << jugadorActual << "). ";
        cout << "Elige una casilla (1-9) o escribe 'salir': ";
        cin >> entrada;
        if (entrada == "salir" || entrada == "exit" || entrada == "SALIR" || entrada == "EXIT") {
            cout << "\n[INFO] Saliste del juego. ¡Gracias por jugar!\n" << endl;
            break; 
        }
        if (entrada.length() == 1 && entrada[0] >= '1' && entrada[0] <= '9') {
            casilla = entrada[0] - '0';
        } else {
            cout << "\n>>> [ERROR] Tecla no valida. Intente con un numero del 1 al 9. <<<\n" << endl;
            continue;
        }
        if (!colocarMarca(casilla)) {
            cout << "\n>>> [AVISO] Esa casilla ya esta ocupada. Intenta de nuevo. <<<\n" << endl;
            continue;
        }
        turnos++;   
        if (verificarGanador()) {
            dibujarTablero();
            cout << "¡Felicidades! " << obtenerNombreActual() << " ha ganado el juego.\n" << endl;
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