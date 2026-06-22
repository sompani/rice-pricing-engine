#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

struct RiceBatch
{
    string varietyName;
    double landedCostPerKg;
    double packagingCost;
    double timeCost;
};

void calculatePricing(RiceBatch batch, double anchorPrice)
{
    double pMin = batch.landedCostPerKg + batch.packagingCost + batch.timeCost;

    double gatewayPrice = (pMin / 2) * 1.15;

    double premiumPrice = pMin * 1.40;
    if (premiumPrice < anchorPrice * 1.5)
    {
        premiumPrice = anchorPrice * 1.5;
    }

    double bulkPricePerKg = premiumPrice * 0.90;

    cout << "\n=========================================\n";
    cout << " PRICING STRATEGY: " << batch.varietyName << "\n";
    cout << "=========================================\n";
    cout << fixed << setprecision(2);
    cout << "Break-even Cost per kg       : Rs " << pMin << "\n\n";
    cout << "1. Gateway Price (0.5 kg)    : Rs " << gatewayPrice << " per 0.5kg\n";
    cout << "2. Premium Price (1.0 kg)    : Rs " << premiumPrice << " per kg\n";
    cout << "3. Bulk Price (5kg+ orders)  : Rs " << bulkPricePerKg << " per kg\n";
    cout << "=========================================\n\n";
}

int main()
{
    int choice = 0;

    while (choice != 3)
    {
        cout << "--- DESI RICE PRICING ENGINE ---\n";
        cout << "1. Calculate pricing for a new batch\n";
        cout << "2. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            RiceBatch currentBatch;
            double genericAnchor;

            cout << "\nEnter Rice Variety (e.g., Kalabati): ";
            // This clears the buffer and allows you to type names with spaces
            cin >> ws;
            getline(cin, currentBatch.varietyName);

            cout << "Enter Landed Cost per kg (Rs): ";
            cin >> currentBatch.landedCostPerKg;

            cout << "Enter Packaging Cost per kg (Rs): ";
            cin >> currentBatch.packagingCost;

            cout << "Enter Time/Labor Cost per kg (Rs): ";
            cin >> currentBatch.timeCost;

            cout << "Enter current generic market price for 1kg (Rs): ";
            cin >> genericAnchor;

            // Failsafe: If you accidentally type a letter instead of a number, this resets the engine
            if (cin.fail())
            {
                cin.clear();             // clears the error state
                cin.ignore(10000, '\n'); // flushes the bad input out of the buffer
                cout << "\n[!] Error: Please enter numbers only for costs.\n\n";
                continue; // Restarts the loop safely
            }

            calculatePricing(currentBatch, genericAnchor);
        }

        else if (choice != 3)
        {
            cout << "Invalid choice. Please enter 1, 2, or 3.\n\n";
        }
    }

    cout << "\nEngine shut down. Good luck with the sales!\n";
    return 0;
}