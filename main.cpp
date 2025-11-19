#include <iostream>      // Ermöglicht die Ein- und Ausgabe über die Konsole (z. B. cout und cin)
#include <string>        // Für den Umgang mit Text (z. B. std::string)
#include <winsock2.h>    // Bibliothek für Netzwerkfunktionen (TCP/IP) unter Windows
#pragma comment(lib, "ws2_32.lib") // Verknüpft das Programm automatisch mit der Windows-Netzwerkbibliothek

int main() {
    // Hier werden Variablen angelegt, die wir später für die Netzwerkverbindung brauchen
    WSADATA wsa;                 // Speichert Informationen über die Netzwerkschnittstelle
    SOCKET sock;                 // Der "Stecker" für die Verbindung (Socket)
    struct sockaddr_in server;   // Struktur mit den Daten des Servers (IP-Adresse, Port)
    char buffer[256];            // Speicherplatz für empfangene Nachrichten

    std::cout << "=== PC Programm (TCP Client) ===\n"; // Ausgabe zur Orientierung im Terminal

    // 1. Winsock starten (das Netzwerkmodul von Windows aktivieren)
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {  // Initialisiert die Windows-Netzwerkbibliothek
        std::cerr << "Fehler: Winsock konnte nicht initialisiert werden!\n";
        return 1;  // Beendet das Programm mit Fehlercode 1, falls etwas schiefgeht
    }

    // 2. Einen Socket (also eine Netzwerkverbindung) erstellen
    sock = socket(AF_INET, SOCK_STREAM, 0);  // AF_INET = IPv4, SOCK_STREAM = TCP-Verbindung
    if (sock == INVALID_SOCKET) {            // Wenn das Erstellen nicht klappt …
        std::cerr << "Fehler: Socket konnte nicht erstellt werden!\n";
        WSACleanup();                        // Netzwerkmodul wieder freigeben
        return 1;
    }

    // 3. Server-Adresse einstellen
    // Der Mikrocontroller läuft auf demselben Rechner (127.0.0.1 = "localhost")
    // Port 4444 ist der "Kanal", über den kommuniziert wird
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_family = AF_INET;  // Verwendet IPv4
    server.sin_port = htons(4444); // Der Port muss mit dem des Mikrocontrollers übereinstimmen

    // 4. Verbindung zum Server (Mikrocontroller) aufbauen
    std::cout << "Verbinde mit Mikrocontroller...\n";
    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) { // Versucht die Verbindung
        std::cerr << "Fehler: Verbindung fehlgeschlagen!\n";
        closesocket(sock); // Verbindung schließen
        WSACleanup();      // Netzwerkmodul freigeben
        return 1;
    }

    std::cout << "Verbindung hergestellt! Du kannst jetzt rechnen.\n";
    std::cout << "Beispiel: 12 * 4 oder 8 + 7\n";

    // 5. Hauptschleife: Benutzer kann wiederholt Rechenaufgaben eingeben
    while (true) {
        std::cout << "\nEingabe: "; // Benutzer wird zur Eingabe aufgefordert
        std::string input;
        std::getline(std::cin, input); // Liest die Eingabe (z. B. "5 * 9")

        // Wenn der Benutzer "exit" oder "quit" schreibt, wird die Schleife beendet
        if (input == "exit" || input == "quit") break;

        // Nachricht an den Mikrocontroller schicken
        send(sock, input.c_str(), input.size(), 0);

        // Antwort vom Mikrocontroller empfangen
        memset(buffer, 0, sizeof(buffer));  // Puffer leeren, um alte Daten zu löschen
        int recv_size = recv(sock, buffer, sizeof(buffer) - 1, 0); // Warten auf Antwort

        if (recv_size > 0) { // Wenn etwas empfangen wurde
            std::cout << "Antwort vom Mikrocontroller: " << buffer << "\n";
        } else { // Wenn nichts empfangen wurde, ist die Verbindung beendet
            std::cout << "Verbindung wurde beendet.\n";
            break;
        }
    }

    // 6. Verbindung und Netzwerkmodul sauber schließen
    closesocket(sock); // Verbindung trennen
    WSACleanup();      // Netzwerkmodul beenden

    std::cout << "Programm beendet.\n";
    return 0; // Programmende
}
