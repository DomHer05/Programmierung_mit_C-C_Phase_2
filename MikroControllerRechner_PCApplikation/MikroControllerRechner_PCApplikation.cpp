#include <iostream>     
#include <string>       
#include <fstream>     
#include <windows.h>    

int main()
{
    //Logdatei öffnen
    std::ofstream logFile("log.txt", std::ios::app);
    if (!logFile.is_open())
    {   //Logfile konnte nicht geöffnet werden --> Fehler
        std::cerr << "Fehler beim Oeffnen der Logdatei.\n";
        return 1;
    }

    //Verbindung zu µC aufbauen
    std::string sComPort;
    std::cout << "Bitte den COM-Port des Arduinos eingeben (z.B. COM3): ";
    std::cin >> sComPort;

    //Portname für die Windows API aufbereiten (z.B. "\\.\COM3")
    std::wstring wComPort = L"\\\\.\\" + std::wstring(sComPort.begin(), sComPort.end());

    //Serielle Schnittstelle öffnen
    HANDLE hSerial = CreateFile(
        wComPort.c_str(),
        GENERIC_READ | GENERIC_WRITE,
        0,
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        nullptr
    );

    if (hSerial == INVALID_HANDLE_VALUE)
    {   //Fehler beim Öffnen der Seriellen Schnittstelle
        std::cerr << "Fehler beim Oeffnen des Ports " << sComPort << ".\n";
        logFile << "Fehler: Port " << sComPort << " konnte nicht geoeffnet werden.\n";
        return 1;
    }

    //Aktuelle Einstellungen der seriellen Schnittstelle lesen
    DCB dcbSerialParams = { 0 };
    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);
    if (!GetCommState(hSerial, &dcbSerialParams)) 
    {
        //Fehler beim Lesen der Einstellungen der seriellen Schnitstelle
        std::cerr << "Fehler beim Lesen der seriellen Einstellungen.\n";
        CloseHandle(hSerial);
        return 1;
    }

    //Setzen der Einstellungen der seriellen Schnittstelle:
    //Baurdate auf 9600
    dcbSerialParams.BaudRate = CBR_9600;
    //Größe 8 Byte
    dcbSerialParams.ByteSize = 8;
    //1 Stopbit
    dcbSerialParams.StopBits = ONESTOPBIT;
    //Keine Parität
    dcbSerialParams.Parity = NOPARITY;
    //Parameter festsetzen
    SetCommState(hSerial, &dcbSerialParams);

    //Timeout-Einstellungen für das Lesen und Schreiben festlegen
    COMMTIMEOUTS timeouts = { 0 };
    timeouts.ReadIntervalTimeout = 50;
    timeouts.ReadTotalTimeoutConstant = 1000;
    timeouts.ReadTotalTimeoutMultiplier = 10;
    timeouts.WriteTotalTimeoutConstant = 50;
    timeouts.WriteTotalTimeoutMultiplier = 10;
    SetCommTimeouts(hSerial, &timeouts);

    std::cout << "Verbindung zu " << sComPort << " erfolgreich aufgebaut!\n";
    logFile << "=== Programm gestartet - Verbindung zu " << sComPort << " aufgebaut ===\n";

    int nChoice = 0;
    std::string sCalculation;

    //Benutzereingabe zur Berechnung
    do
    {
        std::cout << "\n-----------------------------------\n";
        std::cout << "Benutzereingabe:\n";
        std::cout << "1 - Berechnung eingeben\n";
        std::cout << "2 - Exit\n";
        std::cout << "Ihre Wahl: ";

        if (!(std::cin >> nChoice))
        {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        //Programm soll beendet werden
        if (nChoice == 2)
        {
            std::cout << "Programm wird beendet...\n";
            logFile << "Programm durch Benutzer beendet\n";
            break;
        }
        //Berechnung
        else if (nChoice == 1)
        {
            std::cout << "Berechnungs-String eingeben (z.B. 34*45): ";
            //Benutzereingabe in Variable speichern
            std::cin >> sCalculation;

            //Eingabe in Logdatei schreiben
            logFile << "Gesendet an MC: " << sCalculation << "\n";

            //Zeilenumbruch für den Arduino hinzufügen --> Es wird bis zum nächsten Zeilenumbruch gelesen
            std::string sSendBuffer = sCalculation + "\n";

            //String an den Arduino schicken
            DWORD bytesWritten;
            WriteFile(hSerial, sSendBuffer.c_str(), sSendBuffer.size(), &bytesWritten, nullptr);

            //Antwortstring vom Arduino lesen
            char buffer[128];
            DWORD bytesRead = 0;
            BOOL success = ReadFile(hSerial, buffer, sizeof(buffer) - 1, &bytesRead, nullptr);

            //Prüfen, ob es einen Fehler beim Lesen des Antwortstrings gibt
            if (!success || bytesRead == 0)
            {
                std::cerr << "Fehler beim Lesen vom Port oder Timeout!\n";
                logFile << "Fehler: Keine Antwort vom MC erhalten.\n";
                continue;
            }

            buffer[bytesRead] = '\0'; //String terminieren

            //Ausgabe des Ergebnisses
            std::cout << "Ergebnis vom MC: " << buffer;

            //Antwortstring in Logdatei schreiben
            logFile << "Empfangen vom MC: " << buffer;
        }
        else
        {   //Fehlerhafte Eingabe vom Benutzer
            std::cout << "Ungueltige Auswahl! Bitte 1 oder 2 waehlen.\n";
        }
    } while (nChoice != 2);

    // Ressourcen freigeben
    CloseHandle(hSerial);
    logFile.close();
    return 0;
}