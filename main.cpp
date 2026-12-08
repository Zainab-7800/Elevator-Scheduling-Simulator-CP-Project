#include <iostream>
#include <iomanip>
#include "types.h"
#include "io.h"
#include "scheduler.h"
#include "report.h"

using namespace std;

static void showMenu() {
    cout << "\n===== ELEVATOR SCHEDULING SIMULATOR =====\n";
    cout << " 1. Enter requests manually\n";
    cout << " 2. Load requests from file\n";
    cout << " 3. Load demo data\n";
    cout << " 4. View current requests\n";
    cout << " 5. Run simulation (FCFS vs SCAN)\n";
    cout << " 6. Save last report to file\n";
    cout << " 0. Exit\n";
}

int main() {
    Request requests[MAX_REQUESTS];
    int count = 0;
    int numFloors = 10;
    Result fcfs = { "", 0, 0, 0.0, 0, 0.0, 0 };
    Result scan = { "", 0, 0, 0.0, 0, 0.0, 0 };
    bool hasResults = false;
    int choice;

    do {
        showMenu();
        choice = readInt("Enter choice: ", 0, 6);

        switch (choice) {
        case 1:
            numFloors = readInt("Number of floors (2-50): ", 2, MAX_FLOORS);
            count = inputManually(requests, MAX_REQUESTS, numFloors);
            hasResults = false;
            break;
        case 2: {
            char filename[100];
            cout << "File name: ";
            cin >> setw(100) >> filename;
            int loaded = loadFromFile(filename, requests, MAX_REQUESTS, &numFloors);
            if (loaded > 0) {
                count = loaded;
                hasResults = false;
            }
            break;
        }
        case 3:
            count = loadDemoData(requests, &numFloors);
            hasResults = false;
            break;
        case 4:
            printRequests(requests, count, numFloors);
            break;
        case 5: {
            if (count == 0) {
                cout << "Load or enter requests first (options 1-3).\n";
                break;
            }
            bool verbose = (readInt("Show step-by-step trace? (1=yes, 0=no): ", 0, 1) == 1);
            if (verbose) cout << "\n--- FCFS trace ---\n";
            fcfs = runFCFS(requests, count, verbose);
            if (verbose) cout << "\n--- SCAN trace ---\n";
            scan = runSCAN(requests, count, verbose);
            printComparison(&fcfs, &scan);
            hasResults = true;
            break;
        }
        case 6: {
            if (!hasResults) {
                cout << "Run a simulation first (option 5).\n";
                break;
            }
            char filename[100];
            cout << "Save report as (e.g. report.txt): ";
            cin >> setw(100) >> filename;
            if (saveReport(filename, requests, count, numFloors, &fcfs, &scan))
                cout << "Report saved to " << filename << "\n";
            else
                cout << "Could not write to " << filename << "\n";
            break;
        }
        case 0:
            cout << "Goodbye!\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
