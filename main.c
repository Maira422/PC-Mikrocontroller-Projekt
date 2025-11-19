#include <stdio.h>        // Standardbibliothek für Ein- und Ausgabe (z. B. printf)
#include <string.h>       // Für Funktionen wie memset() oder strcmp()
#include <stdlib.h>       // Allgemeine Hilfsfunktionen (z. B. für Umwandlungen)
#include <winsock2.h>     // Bibliothek für Netzwerk-Kommunikation unter Windows
#pragma comment(lib, "ws2_32.lib") // Verknüpft das Programm mit der Windows Socket Bibliothek

int main() {
    WSADATA wsa;                    // Struktur, die Informationen über die Socket-Version speichert
    SOCKET server, client;          // „Server“ wartet auf Verbindung, „Client“ ist der PC
    struct sockaddr_in server_addr, client_addr;  // Strukturen für IP-Adressen und Ports
    int client_size, recv_size;     // Variablen für die Größe und empfangene Datenmenge
    char buffer[256];               // Speicherplatz (Puffer) für empfangene Nachrichten

    printf("=== Mikrocontroller (TCP Simulation) ===\n");

    // 1️⃣ Winsock initialisieren (notwendig, bevor Sockets verwendet werden können)
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("Fehler bei WSAStartup\n");   // Fehlermeldung, wenn Winsock nicht startet
        return 1;                            // Programm mit Fehlercode beenden
    }

    // 2️⃣ Socket erstellen (wie eine virtuelle „Steckdose“ fürs Netzwerk)
    server = socket(AF_INET, SOCK_STREAM, 0); // AF_INET = IPv4, SOCK_STREAM = TCP
    if (server == INVALID_SOCKET) {
        printf("Fehler: Konnte Socket nicht erstellen\n");
        return 1;
    }

    // 3️⃣ Server konfigurieren: IP-Adresse und Portnummer festlegen
    server_addr.sin_family = AF_INET;        // IPv4-Protokollfamilie
    server_addr.sin_addr.s_addr = INADDR_ANY; // Akzeptiere Verbindungen von jeder IP-Adresse
    server_addr.sin_port = htons(4444);      // Portnummer (hier 4444) in Netzwerkformat umwandeln

    // 4️⃣ Socket an Port binden (also sagen: „Ich bin erreichbar unter Port 4444“)
    if (bind(server, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        printf("Fehler: Bind fehlgeschlagen\n"); // z. B. wenn Port schon belegt ist
        closesocket(server);                     // Socket schließen, um Speicher freizugeben
        WSACleanup();                            // Winsock wieder beenden
        return 1;
    }

    // 5️⃣ Auf Verbindung vom PC warten
    listen(server, 1);                          // Maximal 1 Verbindung gleichzeitig zulassen
    printf("Warte auf Verbindung vom PC...\n");

    // Wenn sich der PC verbindet, akzeptieren wir ihn
    client_size = sizeof(client_addr);
    client = accept(server, (struct sockaddr*)&client_addr, &client_size);
    if (client == INVALID_SOCKET) {
        printf("Fehler: Verbindung fehlgeschlagen\n");
        closesocket(server);
        WSACleanup();
        return 1;
    }

    printf("PC verbunden!\n");

    // 6️⃣ Hauptschleife für Kommunikation
    while (1) {
        // Puffer leeren, bevor neue Daten empfangen werden
        memset(buffer, 0, sizeof(buffer));

        // Daten vom PC empfangen (z. B. „8 + 4“)
        recv_size = recv(client, buffer, sizeof(buffer) - 1, 0);

        // Wenn keine Daten mehr ankommen, Verbindung schließen
        if (recv_size <= 0) break;

        // Zeigt an, was vom PC empfangen wurde
        printf("Empfangen vom PC: %s\n", buffer);

        // Variablen für Rechenoperation vorbereiten
        int a, b;        // Zahlenwerte
        char op;         // Operator (+, -, *, /)
        int result = 0;  // Ergebnisvariable

        // Versuch, den Text zu lesen und zu trennen: z. B. "8 + 4"
        if (sscanf(buffer, "%d %c %d", &a, &op, &b) == 3) {
            // Berechnung je nach Operator
            switch (op) {
                case '+': result = a + b; break;               // Addition
                case '-': result = a - b; break;               // Subtraktion
                case '*': result = a * b; break;               // Multiplikation
                case '/': result = (b != 0) ? a / b : 0; break;// Division (mit Null-Schutz)
                default:
                    // Wenn ein unbekannter Operator eingegeben wird
                    sprintf(buffer, "Fehler: Unbekannter Operator\n");
                    send(client, buffer, strlen(buffer), 0);
                    continue; // Zurück zum Anfang der Schleife
            }

            // Das Ergebnis wieder als Text in buffer schreiben
            sprintf(buffer, "%d", result);
        } else {
            // Wenn die Eingabe nicht im richtigen Format war (z. B. "8+4" ohne Leerzeichen)
            sprintf(buffer, "Fehlerhafte Eingabe");
        }

        // Ergebnis oder Fehlermeldung zurück an den PC senden
        send(client, buffer, strlen(buffer), 0);
    }

    // 7️⃣ Aufräumen nach dem Ende der Verbindung
    closesocket(client);  // Client-Socket schließen
    closesocket(server);  // Server-Socket schließen
    WSACleanup();         // Winsock-Bibliothek wieder freigeben

    printf("Verbindung beendet.\n");
    return 0; // Programm sauber beenden
}
