#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <cmath>
#include <string>

// Holds all configuration parameters for a simulation run
struct SimConfig {
    int totalDays = 50;                    // Business days per trial
    int startingInventory = 40;            // Initial monitors on hand
    int reorderThreshold = 15;             // Trigger reorder when inventory drops below this
    int reorderAmount = 25;                // Fixed batch quantity ordered
    int leadTimeDays = 3;                  // Days until a placed order arrives
    int minDailyDemand = 2;                // Minimum daily monitor demand
    int maxDailyDemand = 10;               // Maximum daily monitor demand
    double holdingCostPerUnit = 1.50;      // Daily storage/holding cost per monitor
    double stockoutPenaltyPerUnit = 15.00; // Penalty cost per unfulfilled monitor
    double orderFixedCost = 50.00;         // Fixed shipping/processing cost per order
};

// Stores summary metrics from a single 50-day trial
struct TrialResult {
    int daysOutOfStock = 0;
    double avgDailyInventory = 0.0;
    int endingInventory = 0;
    double totalCost = 0.0;
};

// Stores aggregated mean and standard deviation across multiple trials for one policy
struct PolicySummary {
    int threshold = 0;
    int reorderAmount = 0;
    double meanOutOfStockDays = 0.0;
    double stdOutOfStockDays = 0.0;
    double meanAvgInventory = 0.0;
    double stdAvgInventory = 0.0;
    double meanEndingInventory = 0.0;
    double meanTotalCost = 0.0;
    double stdTotalCost = 0.0;
};

// Generates a random integer between minVal and maxVal (inclusive)
int getRandomDemand(std::mt19937& rng, int minVal, int maxVal) {
    std::uniform_int_distribution<int> dist(minVal, maxVal);
    return dist(rng);
}

// Helper function to compute the arithmetic mean of a vector of doubles
double calculateMean(const std::vector<double>& values) {
    if (values.empty()) return 0.0;
    double sum = 0.0;
    for (double v : values) {
        sum += v;
    }
    return sum / static_cast<double>(values.size());
}

// Helper function to compute the sample standard deviation of a vector of doubles
double calculateStdDev(const std::vector<double>& values, double mean) {
    if (values.size() < 2) return 0.0;
    double sqDiffSum = 0.0;
    for (double v : values) {
        double diff = v - mean;
        sqDiffSum += diff * diff;
    }
    return std::sqrt(sqDiffSum / static_cast<double>(values.size() - 1));
}

// Runs a single trial of totalDays and optionally prints daily debug lines
TrialResult runSingleTrial(const SimConfig& cfg, std::mt19937& rng, bool debugPrint) {
    int currentInventory = cfg.startingInventory;
    int pendingOrderQty = 0;
    int daysUntilDelivery = 0;

    std::vector<int> dailyEndingInventory;
    std::vector<int> dailyDemandHistory;

    int daysOutOfStock = 0;
    double totalHoldingCost = 0.0;
    double totalStockoutCost = 0.0;
    double totalOrderCost = 0.0;

    if (debugPrint) {
        std::cout << "=== SINGLE TRIAL DEBUG LOG (Threshold: " << cfg.reorderThreshold
                  << ", Order Qty: " << cfg.reorderAmount << ") ===\n";
        std::cout << "Day | Start | Demand | Thresh | Order Placed               | Days to Delivery\n";
        std::cout << "-----------------------------------------------------------------------------\n";
    }

    for (int day = 1; day <= cfg.totalDays; ++day) {
        // 1. Advance delivery timer and receive arriving shipment at start of day
        if (daysUntilDelivery > 0) {
            daysUntilDelivery--;
            if (daysUntilDelivery == 0) {
                currentInventory += pendingOrderQty;
                pendingOrderQty = 0;
            }
        }

        int startInv = currentInventory;

        // 2. Simulate random daily customer demand
        int demand = getRandomDemand(rng, cfg.minDailyDemand, cfg.maxDailyDemand);
        dailyDemandHistory.push_back(demand);

        // 3. Fulfill demand and record stockouts when demand exceeds available stock
        if (demand <= currentInventory) {
            currentInventory -= demand;
        } else {
            int unfulfilled = demand - currentInventory;
            currentInventory = 0;
            daysOutOfStock++;
            totalStockoutCost += unfulfilled * cfg.stockoutPenaltyPerUnit;
        }

        // 4. Trigger automatic batch reorder if stock drops below threshold (no duplicate pending orders)
        std::string orderStatus = "None";
        if (currentInventory < cfg.reorderThreshold && pendingOrderQty == 0) {
            pendingOrderQty = cfg.reorderAmount;
            daysUntilDelivery = cfg.leadTimeDays;
            totalOrderCost += cfg.orderFixedCost;
            orderStatus = "Ordered " + std::to_string(cfg.reorderAmount) + " (below thresh)";
        }

        // 5. Record end-of-day inventory and daily holding cost
        dailyEndingInventory.push_back(currentInventory);
        totalHoldingCost += currentInventory * cfg.holdingCostPerUnit;

        // 6. Print per-day debug output if enabled
        if (debugPrint) {
            std::string deliveryStr = (daysUntilDelivery > 0)
                ? std::to_string(daysUntilDelivery) + " day(s)"
                : "N/A";

            std::cout << std::setw(3) << day << " | "
                      << std::setw(5) << startInv << " | "
                      << std::setw(6) << demand << " | "
                      << std::setw(6) << cfg.reorderThreshold << " | "
                      << std::setw(26) << std::left << orderStatus << std::right << " | "
                      << deliveryStr << "\n";
        }
    }

    // Compute average daily inventory across all simulated days
    double sumInv = 0.0;
    for (int inv : dailyEndingInventory) {
        sumInv += inv;
    }

    TrialResult result;
    result.daysOutOfStock = daysOutOfStock;
    result.avgDailyInventory = sumInv / static_cast<double>(cfg.totalDays);
    result.endingInventory = currentInventory;
    result.totalCost = totalHoldingCost + totalStockoutCost + totalOrderCost;
    return result;
}

// Runs numTrials simulations for a given policy and computes means and standard deviations
PolicySummary evaluatePolicy(SimConfig cfg, int threshold, int reorderAmount, int numTrials, std::mt19937& rng) {
    cfg.reorderThreshold = threshold;
    cfg.reorderAmount = reorderAmount;

    std::vector<double> outOfStockList;
    std::vector<double> avgInvList;
    std::vector<double> endInvList;
    std::vector<double> totalCostList;

    for (int t = 0; t < numTrials; ++t) {
        TrialResult r = runSingleTrial(cfg, rng, false);
        outOfStockList.push_back(static_cast<double>(r.daysOutOfStock));
        avgInvList.push_back(r.avgDailyInventory);
        endInvList.push_back(static_cast<double>(r.endingInventory));
        totalCostList.push_back(r.totalCost);
    }

    PolicySummary summary;
    summary.threshold = threshold;
    summary.reorderAmount = reorderAmount;
    summary.meanOutOfStockDays = calculateMean(outOfStockList);
    summary.stdOutOfStockDays = calculateStdDev(outOfStockList, summary.meanOutOfStockDays);
    summary.meanAvgInventory = calculateMean(avgInvList);
    summary.stdAvgInventory = calculateStdDev(avgInvList, summary.meanAvgInventory);
    summary.meanEndingInventory = calculateMean(endInvList);
    summary.meanTotalCost = calculateMean(totalCostList);
    summary.stdTotalCost = calculateStdDev(totalCostList, summary.meanTotalCost);
    return summary;
}

int main() {
    std::random_device rd;
    std::mt19937 rng(rd());

    SimConfig baseConfig;

    // Part 1: Run a single trial with full day-by-day debug output
    TrialResult debugRun = runSingleTrial(baseConfig, rng, true);

    std::cout << "\n--- Single Debug Trial Summary ---\n";
    std::cout << "Days Out of Stock:   " << debugRun.daysOutOfStock << "\n";
    std::cout << "Avg Daily Inventory: " << std::fixed << std::setprecision(2)
              << debugRun.avgDailyInventory << "\n";
    std::cout << "Ending Inventory:    " << debugRun.endingInventory << "\n";
    std::cout << "Total Cost:         $" << debugRun.totalCost << "\n\n";

    // Part 2: Evaluate multiple combinations of Reorder Threshold and Reorder Amount
    const int NUM_TRIALS = 200;
    std::vector<int> thresholds = {10, 15, 20, 25, 30};
    std::vector<int> reorderAmounts = {20, 30, 40};
    std::vector<PolicySummary> allResults;

    for (int thresh : thresholds) {
        for (int qty : reorderAmounts) {
            allResults.push_back(evaluatePolicy(baseConfig, thresh, qty, NUM_TRIALS, rng));
        }
    }

    // Print comparative summary table across all policy combinations
    std::cout << "=== MULTI-TRIAL POLICY COMPARISON (" << NUM_TRIALS << " Trials Each) ===\n";
    std::cout << "Thresh | OrderQty | Out-of-Stock Days (Mean +/- SD) | Avg Inv (Mean +/- SD) | End Inv | Total Cost (Mean +/- SD)\n";
    std::cout << "-------------------------------------------------------------------------------------------------------------\n";

    PolicySummary bestPolicy = allResults[0];
    for (const auto& p : allResults) {
        if (p.meanTotalCost < bestPolicy.meanTotalCost) {
            bestPolicy = p;
        }

        std::cout << std::setw(6) << p.threshold << " | "
                  << std::setw(8) << p.reorderAmount << " | "
                  << std::setw(10) << std::fixed << std::setprecision(2) << p.meanOutOfStockDays
                  << " +/- " << std::setw(6) << p.stdOutOfStockDays << "          | "
                  << std::setw(8) << p.meanAvgInventory
                  << " +/- " << std::setw(6) << p.stdAvgInventory << "   | "
                  << std::setw(7) << p.meanEndingInventory << " | $"
                  << std::setw(8) << p.meanTotalCost
                  << " +/- $" << std::setw(7) << p.stdTotalCost << "\n";
    }

    // Part 3: Print management recommendation based on cost and stockout balance
    std::cout << "\n=== MANAGEMENT RECOMMENDATION ===\n";
    std::cout << "Recommended Policy: Reorder Threshold = " << bestPolicy.threshold
              << " monitors, Reorder Amount = " << bestPolicy.reorderAmount << " monitors.\n";
    std::cout << "Why: Across " << NUM_TRIALS << " simulated 50-day periods, this combination minimizes expected total cost ($"
              << std::fixed << std::setprecision(2) << bestPolicy.meanTotalCost
              << " +/- $" << bestPolicy.stdTotalCost << ") by keeping average stockouts low ("
              << bestPolicy.meanOutOfStockDays << " days) without inflating daily holding costs (avg inventory: "
              << bestPolicy.meanAvgInventory << " units).\n";

    return 0;
}
