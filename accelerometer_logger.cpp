// Run with :cl /EHsc accelerometer_logger.cpp 
// then: .\accelerometer_logger.exe
#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include <csignal>
#include <cctype>

using namespace std;

// Recording control
volatile sig_atomic_t running = 1;

// Handle Ctrl+C
BOOL WINAPI consoleHandler(DWORD signal)
{
    if (signal == CTRL_C_EVENT)
    {
        running = 0;
        return TRUE;
    }
    return FALSE;
}

int main()
{
    // Serial port configuration
    const char* port = "\\\\.\\COM3";
    const int baudRate = 115200;

    // Find an unused filename
    int fileNumber = 0;
    string filename;

    do
    {
        filename =
            "imu_data_" +
            to_string(fileNumber) +
            ".csv";

        fileNumber++;

    } while (ifstream(filename).good());

    // Create output file
    ofstream outputFile(filename);

    if (!outputFile.is_open())
    {
        cout << "ERROR: Could not create output file." << endl;
        return 1;
    }

    // CSV header for BOTH IMUs
    outputFile
        << "Time_us,"

        << "AccX1_g,"
        << "AccY1_g,"
        << "AccZ1_g,"
        << "GyroX1_dps,"
        << "GyroY1_dps,"
        << "GyroZ1_dps,"

        << "AccX2_g,"
        << "AccY2_g,"
        << "AccZ2_g,"
        << "GyroX2_dps,"
        << "GyroY2_dps,"
        << "GyroZ2_dps\n";

    // Open serial port
    HANDLE serial = CreateFileA(
        port,
        GENERIC_READ,
        0,
        NULL,
        OPEN_EXISTING,
        0,
        NULL
    );

    if (serial == INVALID_HANDLE_VALUE)
    {
        cout << "ERROR: Could not open serial port." << endl;
        outputFile.close();
        return 1;
    }

    // Configure serial communication
    DCB settings = {0};
    settings.DCBlength = sizeof(settings);

    if (!GetCommState(serial, &settings))
    {
        cout << "ERROR: Could not get serial settings." << endl;
        CloseHandle(serial);
        outputFile.close();
        return 1;
    }

    settings.BaudRate = baudRate;
    settings.ByteSize = 8;
    settings.StopBits = ONESTOPBIT;
    settings.Parity = NOPARITY;

    if (!SetCommState(serial, &settings))
    {
        cout << "ERROR: Could not configure serial port." << endl;
        CloseHandle(serial);
        outputFile.close();
        return 1;
    }

    // Configure read timeout
    COMMTIMEOUTS timeouts = {0};

    timeouts.ReadIntervalTimeout = 50;
    timeouts.ReadTotalTimeoutConstant = 50;
    timeouts.ReadTotalTimeoutMultiplier = 10;

    SetCommTimeouts(serial, &timeouts);

    // Clear serial buffer
    PurgeComm(serial, PURGE_RXCLEAR);

    cout << "Waiting for ESP32 startup..." << endl;

    Sleep(10000);

    PurgeComm(serial, PURGE_RXCLEAR);

    // Register Ctrl+C handler
    SetConsoleCtrlHandler(consoleHandler, TRUE);

    cout << "Recording to: " << filename << endl;
    cout << "Press Ctrl+C to stop recording." << endl;

    string line;
    char buffer[1];
    DWORD bytesRead;

    while (running)
    {
        if (ReadFile(
                serial,
                buffer,
                1,
                &bytesRead,
                NULL) &&
            bytesRead > 0)
        {
            char c = buffer[0];

            if (c == '\n')
            {
                // Ignore empty lines
                if (!line.empty())
                {
                    // Keep only lines beginning with a timestamp
                    if (isdigit(
                        static_cast<unsigned char>(line[0])))
                    {
                        outputFile << line << '\n';
                        outputFile.flush();

                        cout << line << endl;
                    }
                }

                line.clear();
            }
            else if (c != '\r')
            {
                line += c;
            }
        }
    }

    CloseHandle(serial);
    outputFile.close();

    cout << "\nRecording stopped." << endl;
    cout << "Saved to: " << filename << endl;

    return 0;
}
