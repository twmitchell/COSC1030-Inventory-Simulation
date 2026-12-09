#include <iostream>
#include <vector>
#include <random>
#include <iomanip>

// Structure to store metrics for a simulation run
struct SimulationMetrics {
    int totalDays = 0;
    int outOfStockDays = 0;
    double averageDailyInventory = 0.0;
    int remainingInventory = 0;
    int totalOrdersPlaced = 0;
    double totalOrderCost = 0.0;
};

// Function prototypes
int generateDailyDemand(std::mt19937& rng, int minDemand, int maxDemand);
SimulationMetrics runSimulation(int totalDays, int initialStock, int reorderThreshold, 
                               int batchSize, int leadTimeDays, double costPerOrder, bool debugMode);

int main() {
    std::cout << "====================================================\n";
    std::cout << "   COSC 1030: Monitor Inventory Simulation Starter  \n";
    std::cout << "====================================================\n\n";

    // Simulation parameters
    int totalDays = 30;             // Number of days to simulate
    int startingStock = 50;         // Initial inventory on Day 1
    int reorderThreshold = 15;      // Order new batch when stock < 15
    int batchSize = 40;             // Units ordered per batch
    int leadTimeDays = 3;           // Days required for delivery
    double costPerOrder = 150.0;    // Flat cost per restocking order

    std::cout << "Running single simulation pass (Debug Log Mode Enabled)...\n\n";

    // Run a single pass in debug mode to display daily line-by-line metrics
    SimulationMetrics results = runSimulation(
        totalDays, 
        startingStock, 
        reorderThreshold, 
        batchSize, 
        leadTimeDays, 
        costPerOrder, 
        true // Enable daily output
    );

    // Summary output
    std::cout << "\n====================================================\n";
    std::cout << "               SIMULATION RESULTS SUMMARY           \n";
    std::cout << "====================================================\n";
    std::cout << "Total Days Simulated    : " << results.totalDays << "\n";
    std::cout << "Out-of-Stock Days       : " << results.outOfStockDays << "\n";
    std::cout << "Average Daily Inventory : " << std::fixed << std::setprecision(2) 
              << results.averageDailyInventory << " units\n";
    std::cout << "Remaining Stock (End)   : " << results.remainingInventory << " units\n";
    std::cout << "Total Orders Placed     : " << results.totalOrdersPlaced << "\n";
    std::cout << "Total Reorder Cost      : $" << results.totalOrderCost << "\n";
    std::cout << "====================================================\n";

    return 0;
}

/**
 * Generates daily demand using standard C++ <random> engine (std::mt19937).
 */
int generateDailyDemand(std::mt19937& rng, int minDemand, int maxDemand) {
    std::uniform_int_distribution<int> dist(minDemand, maxDemand);
    return dist(rng);
}

/**
 * Runs daily inventory simulation and returns aggregated performance metrics.
 */
SimulationMetrics runSimulation(int totalDays, int initialStock, int reorderThreshold, 
                               int batchSize, int leadTimeDays, double costPerOrder, bool debugMode) {
    // Setup Mersenne Twister RNG seeded with hardware entropy
    std::random_device rd;
    std::mt19937 rng(rd());

    // Tracking variables
    int currentStock = initialStock;
    int pendingDeliveryCountdown = -1; // -1 means no pending order
    int outOfStockDays = 0;
    long totalDailyStockAccumulator = 0;
    int totalOrdersPlaced = 0;

    // Vector to store daily inventory history
    std::vector<int> dailyInventoryHistory;
    dailyInventoryHistory.reserve(totalDays);

    if (debugMode) {
        std::cout << std::left 
                  << std::setw(6)  << "Day"
                  << std::setw(12) << "StartStock"
                  << std::setw(10) << "Demand"
                  << std::setw(12) << "EndStock"
                  << std::setw(18) << "Order Action"
                  << std::setw(15) << "Countdown" 
                  << "\n";
        std::cout << std::string(73, '-') << "\n";
    }

    // Core Daily Simulation Loop
    for (int day = 1; day <= totalDays; ++day) {
        int startStock = currentStock;

        // Process incoming shipments
        if (pendingDeliveryCountdown > 0) {
            --pendingDeliveryCountdown;
        }
        if (pendingDeliveryCountdown == 0) {
            currentStock += batchSize;
            pendingDeliveryCountdown = -1; // Reset order state
        }

        // Generate demand for the day (e.g., between 0 and 10 monitors)
        int demand = generateDailyDemand(rng, 0, 10);

        // Fulfill demand
        if (currentStock >= demand) {
            currentStock -= demand;
        } else {
            currentStock = 0;
            outOfStockDays++;
        }

        dailyInventoryHistory.push_back(currentStock);
        totalDailyStockAccumulator += currentStock;

        // Check restocking condition
        std::string orderAction = "None";
        if (currentStock < reorderThreshold && pendingDeliveryCountdown == -1) {
            pendingDeliveryCountdown = leadTimeDays;
            totalOrdersPlaced++;
            orderAction = "Ordered " + std::to_string(batchSize);
        }

        // Line-by-line debug output
        if (debugMode) {
            std::string countdownStr = (pendingDeliveryCountdown >= 0) 
                                       ? std::to_string(pendingDeliveryCountdown) + " days" 
                                       : "N/A";

            std::cout << std::left 
                      << std::setw(6)  << day
                      << std::setw(12) << startStock
                      << std::setw(10) << demand
                      << std::setw(12) << currentStock
                      << std::setw(18) << orderAction
                      << std::setw(15) << countdownStr 
                      << "\n";
        }
    }

    // Compute metrics package
    SimulationMetrics metrics;
    metrics.totalDays = totalDays;
    metrics.outOfStockDays = outOfStockDays;
    metrics.averageDailyInventory = static_cast<double>(totalDailyStockAccumulator) / totalDays;
    metrics.remainingInventory = currentStock;
    metrics.totalOrdersPlaced = totalOrdersPlaced;
    metrics.totalOrderCost = totalOrdersPlaced * costPerOrder;

    return metrics;
}
