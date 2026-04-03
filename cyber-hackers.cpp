#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <mutex>

#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

// Mutex for safe threading
mutex coutMutex;
mutex dataMutex;

// Colors
#define RED "\033[31m"
#define GREEN "\033[32m"
#define CYAN "\033[36m"
#define YELLOW "\033[33m"
#define RESET "\033[0m"

// Clear screen
void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Spinner animation
void spinner(const string &text)
{
    string spin = "|/-\\";
    for (int i = 0; i < 25; i++)
    {
        cout << "\r" << text << " " << spin[i % 4] << flush;
        this_thread::sleep_for(chrono::milliseconds(80));
    }
    cout << "\r" << string(60, ' ') << "\r";
}

// 💀 Intro Animation
void intro()
{
    clearScreen();

    cout << RED;
    cout << "              _____\n";
    cout << "           .-''     ''-.\n";
    cout << "         .'             '.\n";
    cout << "        /   _       _     \\\n";
    cout << "       |   (o)     (o)     |\n";
    cout << "       |      \\_/          |\n";
    cout << "       |   \\  ___  /       |\n";
    cout << "        \\   '---'        /\n";
    cout << "         '.           .'\n";
    cout << "           '-._____.-'\n";
    cout << RESET;

    cout << GREEN;
    cout << "\n ███╗   ███╗ █████╗ ██████╗  ██████╗  ██████╗ ███████╗\n";
    cout << " ████╗ ████║██╔══██╗██╔══██╗██╔═══██╗██╔═══██╗██╔════╝\n";
    cout << " ██╔████╔██║███████║██████╔╝██║   ██║██║   ██║█████╗  \n";
    cout << " ██║╚██╔╝██║██╔══██║██╔═══╝ ██║   ██║██║   ██║██╔══╝  \n";
    cout << " ██║ ╚═╝ ██║██║  ██║██║     ╚██████╔╝╚██████╔╝██║     \n";
    cout << " ╚═╝     ╚═╝╚═╝  ╚═╝╚═╝      ╚═════╝  ╚═════╝ ╚═╝     \n";
    cout << RESET;

    vector<string> steps = {
        "[+] Initializing system...",
        "[+] Loading modules...",
        "[+] Starting scanner engine...",
        "[+] Toolkit Ready..."
    };

    for (auto &s : steps)
        spinner(s);

    clearScreen();
}

// ⚔️ Exit Animation
void exitAnimation()
{
    clearScreen();

    cout << RED;
    cout << "        />\n";
    cout << "       /<\n";
    cout << "  []==|==[]\n";
    cout << "       \\<\n";
    cout << "        \\>\n";
    cout << RESET;

    cout << "\nExiting Maroof Toolkit...\n";
}

// Port scanning
bool scanPort(const string &ip, int port)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return false;

    sockaddr_in target{};
    target.sin_family = AF_INET;
    target.sin_port = htons(port);

    if (inet_pton(AF_INET, ip.c_str(), &target.sin_addr) <= 0)
        return false;

    struct timeval timeout;
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;

    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));

    int result = connect(sock, (struct sockaddr*)&target, sizeof(target));

    close(sock);
    return result == 0;
}

// Port scanner (FIXED)
void portScanner(const string &target)
{
    vector<int> openPorts;
    vector<thread> threads;

    cout << CYAN << "\n[*] Scanning Ports (1-1024)...\n" << RESET;

    for (int port = 1; port <= 1024; port++)
    {
        threads.emplace_back([&, port]()
        {
            if (scanPort(target, port))
            {
                {
                    lock_guard<mutex> lock(coutMutex);
                    cout << GREEN << "[OPEN] Port " << port << RESET << endl;
                }

                {
                    lock_guard<mutex> lock(dataMutex);
                    openPorts.push_back(port);
                }
            }
        });

        if (threads.size() >= 100)
        {
            for (auto &t : threads) t.join();
            threads.clear();
        }
    }

    for (auto &t : threads) t.join();

    cout << "\n========== RESULT ==========\n";
    if (openPorts.empty())
        cout << RED << "No open ports found\n" << RESET;
    else
        for (int p : openPorts)
            cout << " - Port " << p << endl;
}

// Vulnerability scanner (FIXED + CVE + always output)
void vulnScanner(const string &target)
{
    cout << CYAN << "\n[*] Running Vulnerability Scan...\n" << RESET;

    spinner("Analyzing services...");

    bool found = false;

    cout << "\n========== VULNERABILITY REPORT ==========\n";

    if (scanPort(target, 21))
    {
        found = true;
        cout << RED << "[HIGH] FTP (21)\n" << RESET;
        cout << "  CVE: CVE-1999-0497\n";
        cout << "  Risk: Weak authentication\n\n";
    }

    if (scanPort(target, 23))
    {
        found = true;
        cout << RED << "[HIGH] Telnet (23)\n" << RESET;
        cout << "  CVE: CVE-2001-0554\n";
        cout << "  Risk: Unencrypted access\n\n";
    }

    if (scanPort(target, 22))
    {
        found = true;
        cout << GREEN << "[INFO] SSH (22)\n" << RESET;
        cout << "  CVE: CVE-2018-15473\n\n";
    }

    if (scanPort(target, 80))
    {
        found = true;
        cout << YELLOW << "[MEDIUM] HTTP (80)\n" << RESET;
        cout << "  CVE: CVE-2021-41773\n\n";
    }

    if (scanPort(target, 443))
    {
        found = true;
        cout << GREEN << "[INFO] HTTPS (443)\n" << RESET;
        cout << "  CVE: CVE-2014-0160\n\n";
    }

    if (!found)
    {
        cout << GREEN << "[+] No common vulnerabilities detected\n" << RESET;
    }

    cout << "==========================================\n";
}

// Menu
void menu()
{
    cout << "\n=====================================\n";
    cout << "     MAROOF CYBER TOOLKIT v4.0\n";
    cout << "=====================================\n";
    cout << "1. Port Scan\n";
    cout << "2. Vulnerability Scan\n";
    cout << "3. Exit\n";
    cout << "=====================================\n";
    cout << "Choose Option: ";
}

// Main
int main()
{
    intro();

    int choice;
    string target;

    while (true)
    {
        menu();
        cin >> choice;

        if (choice == 3)
        {
            exitAnimation();
            break;
        }

        cout << "Enter Target IP: ";
        cin >> target;

        switch (choice)
        {
            case 1:
                portScanner(target);
                break;

            case 2:
                vulnScanner(target);
                break;

            default:
                cout << RED << "Invalid option!\n" << RESET;
        }

        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();

        clearScreen();
    }

    return 0;
}
