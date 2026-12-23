#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

// Reads a decimal number within the given range.
double readNumber(string prompt, double minimum, double maximum)
{
    double value;

    while (true)
    {
        cout << prompt;

        if (cin >> value)
        {
            if (value >= minimum && value <= maximum)
            {
                return value;
            }

            cout << "Value must be between "
                 << minimum << " and " << maximum << ". Please try again.\n";
        }
        else
        {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Reads an integer menu choice within the given range.
int readInteger(string prompt, int minimum, int maximum)
{
    int value;

    while (true)
    {
        cout << prompt;

        if (cin >> value)
        {
            if (value >= minimum && value <= maximum)
            {
                return value;
            }

            cout << "Please enter a choice from "
                 << minimum << " to " << maximum << ".\n";
        }
        else
        {
            cout << "Invalid input. Please enter a whole number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

void showMenu()
{
    cout << "\n========== INTERNET DATA ESTIMATOR ==========\n";
    cout << "1. Estimate download time\n";
    cout << "2. Add internet usage session\n";
    cout << "3. View monthly package status\n";
    cout << "4. Convert MB and GB\n";
    cout << "5. View recent usage sessions\n";
    cout << "0. Exit\n";
    cout << "==============================================\n";
}

void estimateDownloadTime()
{
    cout << "\n--- Download Time Estimator ---\n";

    double fileSizeMB = readNumber(
        "Enter file size in MB (1 to 1000000): ", 1, 1000000
    );

    double speedMbps = readNumber(
        "Enter internet speed in Mbps (0.1 to 100000): ", 0.1, 100000
    );

    // 1 megabyte = 8 megabits.
    double estimatedSeconds = (fileSizeMB * 8) / speedMbps;

    cout << fixed << setprecision(2);
    cout << "\nEstimated download time: "
         << estimatedSeconds << " seconds\n";

    // Convert the estimate into hours, minutes and seconds.
    int totalSeconds = static_cast<int>(estimatedSeconds + 0.5);

    int hours = totalSeconds / 3600;
    int minutes = (totalSeconds % 3600) / 60;
    int seconds = totalSeconds % 60;

    cout << "Approximate time: "
         << hours << " hour(s), "
         << minutes << " minute(s), and "
         << seconds << " second(s)\n";

    cout << "This is a theoretical estimate. Actual speed can vary.\n";
}

void addUsageSession(double &totalUsedGB,
                    double packageGB,
                    double sessionHistory[],
                    int &sessionCount)
{
    cout << "\n--- Add Usage Session ---\n";

    double sessionGB = readNumber(
        "Enter data used in this session in GB (0.001 to 1000000): ",
        0.001,
        1000000
    );

    totalUsedGB = totalUsedGB + sessionGB;

    // Keep the latest 10 sessions in the history array.
    if (sessionCount < 10)
    {
        sessionHistory[sessionCount] = sessionGB;
        sessionCount++;
    }
    else
    {
        for (int i = 1; i < 10; i++)
        {
            sessionHistory[i - 1] = sessionHistory[i];
        }

        sessionHistory[9] = sessionGB;
    }

    cout << fixed << setprecision(2);
    cout << "Usage session added: " << sessionGB << " GB\n";
    cout << "Total data used this month: " << totalUsedGB << " GB\n";

    if (totalUsedGB > packageGB)
    {
        cout << "Warning: You have used more than your package limit.\n";
    }
    else
    {
        cout << "Session recorded successfully.\n";
    }
}

void showPackageStatus(double packageGB, double totalUsedGB)
{
    cout << "\n--- Monthly Package Status ---\n";
    cout << fixed << setprecision(2);

    double remainingGB = packageGB - totalUsedGB;
    double percentageUsed = (totalUsedGB / packageGB) * 100;

    cout << "Monthly package: " << packageGB << " GB\n";
    cout << "Data used:       " << totalUsedGB << " GB\n";
    cout << "Percentage used: " << percentageUsed << "%\n";

    if (remainingGB > 0)
    {
        cout << "Data remaining:  " << remainingGB << " GB\n";
    }
    else
    {
        cout << "Data remaining:  0 GB\n";
        cout << "You have exceeded your package by "
             << -remainingGB << " GB.\n";
    }

    if (percentageUsed >= 90)
    {
        cout << "Alert: Your package is almost finished.\n";
    }
    else if (percentageUsed >= 75)
    {
        cout << "Notice: You have used most of your package.\n";
    }
    else
    {
        cout << "Status: Your data usage is within a normal range.\n";
    }
}

void convertDataUnits()
{
    cout << "\n--- MB and GB Converter ---\n";
    cout << "1. Convert MB to GB\n";
    cout << "2. Convert GB to MB\n";

    int choice = readInteger("Choose an option: ", 1, 2);

    if (choice == 1)
    {
        double megabytes = readNumber(
            "Enter data in MB (0.001 to 100000000): ",
            0.001,
            100000000
        );

        // This program uses decimal data units: 1000 MB = 1 GB.
        double gigabytes = megabytes / 1000;

        cout << fixed << setprecision(3);
        cout << megabytes << " MB = " << gigabytes << " GB\n";
    }
    else
    {
        double gigabytes = readNumber(
            "Enter data in GB (0.001 to 1000000): ",
            0.001,
            1000000
        );

        double megabytes = gigabytes * 1000;

        cout << fixed << setprecision(3);
        cout << gigabytes << " GB = " << megabytes << " MB\n";
    }
}

void showRecentSessions(const double sessionHistory[], int sessionCount)
{
    cout << "\n--- Recent Usage Sessions ---\n";

    if (sessionCount == 0)
    {
        cout << "No usage sessions have been recorded yet.\n";
        return;
    }

    cout << fixed << setprecision(2);

    for (int i = 0; i < sessionCount; i++)
    {
        cout << "Session " << i + 1 << ": "
             << sessionHistory[i] << " GB\n";
    }
}

int main()
{
    cout << "==============================================\n";
    cout << " Offline Internet Data Usage and Download\n";
    cout << " Time Estimator\n";
    cout << "==============================================\n";

    double packageGB = readNumber(
        "Enter your monthly internet package in GB (0.1 to 1000000): ",
        0.1,
        1000000
    );

    double totalUsedGB = 0;
    double sessionHistory[10];
    int sessionCount = 0;
    int choice;

    do
    {
        showMenu();
        choice = readInteger("Enter your choice: ", 0, 5);

        switch (choice)
        {
            case 1:
                estimateDownloadTime();
                break;

            case 2:
                addUsageSession(
                    totalUsedGB,
                    packageGB,
                    sessionHistory,
                    sessionCount
                );
                break;

            case 3:
                showPackageStatus(packageGB, totalUsedGB);
                break;

            case 4:
                convertDataUnits();
                break;

            case 5:
                showRecentSessions(sessionHistory, sessionCount);
                break;

            case 0:
                cout << "\nThank you for using the program. Goodbye!\n";
                break;
        }

    } while (choice != 0);

    return 0;
}